/*
 * gates.c - moniteur des portes (voir gates.h).
 *
 * Comptabilite du semaphore 'libres' (S), des portes libres (L) et des threads qui ont
 * passe P sans avoir encore pris le mutex (E). Invariant :
 *
 *        S + E = L + dette
 *
 *   reserver  : P (S-1, E+1), puis sous le mutex E-1 et
 *                 - une porte libre existe : elle est prise (L-1) ;
 *                 - aucune (une porte vient de passer HS) : dette-1, echec.
 *   liberer   : L+1, puis V (S+1), ou dette-1 si une dette existe.
 *   HS libre  : L-1, puis sem_trywait (S-1) ; s'il echoue, les jetons sont tous chez des
 *               threads en transit : dette+1, le dernier d'entre eux la paiera.
 *
 * Au repos (E = 0) : S = L et dette = 0. gates_verifier() le controle.
 * Ordre des verrous : le mutex des portes n'est jamais pris en meme temps que celui
 * de la table des vols (T4 appelle gates_reserver puis vols_maj_porte, l'un apres
 * l'autre) : aucun interblocage possible.
 */
#include "gates.h"

#include "config.h"
#include "rt.h"

#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define GATES_MAX 16

typedef enum { PORTE_LIBRE, PORTE_RESERVEE, PORTE_HS } etat_t;

typedef struct {
    char   nom[8];
    etat_t etat;
    char   vol[8];
} porte_t;

static porte_t         portes[GATES_MAX];
static int             nb;
static pthread_mutex_t moniteur;
static sem_t           libres;
static int             dette;
static gates_mode_t    mode = GATES_MONITEUR;
static int             pause_us = 0;
static int             initialise = 0;

void gates_mode(gates_mode_t m, int pause)
{
    mode = m;
    pause_us = pause;
}

static void verrouiller(void)
{
    if (mode == GATES_MONITEUR)
        pthread_mutex_lock(&moniteur);
}

static void deverrouiller(void)
{
    if (mode == GATES_MONITEUR)
        pthread_mutex_unlock(&moniteur);
}

static void preparer(void)
{
    if (!initialise) {
        rt_mutex_init(&moniteur);
        sem_init(&libres, 0, 0);
        initialise = 1;
    }
}

/* Recale le semaphore sur le nombre de portes libres (hors concurrence). */
static void recaler_semaphore(void)
{
    while (sem_trywait(&libres) == 0)
        ;
    for (int i = 0; i < nb; i++)
        if (portes[i].etat == PORTE_LIBRE)
            sem_post(&libres);
    dette = 0;
}

static int ajouter(const char *nom, const char *etat, const char *vol)
{
    if (nb >= GATES_MAX || strlen(nom) >= 8 || strlen(vol) >= 8 ||
        graphe_indice(&g_config.graphe, nom) < 0)
        return -1;
    porte_t *p = &portes[nb++];
    snprintf(p->nom, sizeof p->nom, "%s", nom);
    p->vol[0] = '\0';
    if (strcmp(etat, "libre") == 0) {
        p->etat = PORTE_LIBRE;
    } else if (strcmp(etat, "hs") == 0) {
        p->etat = PORTE_HS;
    } else {
        p->etat = PORTE_RESERVEE;
        snprintf(p->vol, sizeof p->vol, "%s", vol[0] ? vol : etat);
    }
    return 0;
}

int gates_init(void)
{
    preparer();
    char chemin[256], ligne[128];
    config_fichier("portes.csv", chemin, sizeof chemin);
    FILE *f = fopen(chemin, "r");
    if (!f) {
        fprintf(stderr, "gates : %s introuvable\n", chemin);
        return -1;
    }
    int numero = 0, rc = 0;
    nb = 0;
    while (fgets(ligne, sizeof ligne, f)) {
        if (++numero == 1)
            continue;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (ligne[0] == '\0' || ligne[0] == '#')
            continue;
        char nom[16] = "", etat[16] = "", vol[16] = "";
        if (sscanf(ligne, "%15[^,],%15[^,],%15s", nom, etat, vol) < 2 || ajouter(nom, etat, vol) != 0) {
            fprintf(stderr, "gates : %s ligne %d invalide\n", chemin, numero);
            rc = -1;
            break;
        }
    }
    fclose(f);
    recaler_semaphore();
    return rc;
}

int gates_definir(const char *spec)
{
    preparer();
    char copie[256];
    snprintf(copie, sizeof copie, "%s", spec);
    nb = 0;
    for (char *tok = strtok(copie, ","); tok; tok = strtok(NULL, ",")) {
        char *deux = strchr(tok, ':');
        if (!deux)
            return -1;
        *deux = '\0';
        if (ajouter(tok, deux + 1, "") != 0)
            return -1;
    }
    recaler_semaphore();
    return 0;
}

static porte_t *trouver(const char *nom)
{
    for (int i = 0; i < nb; i++)
        if (strcmp(portes[i].nom, nom) == 0)
            return &portes[i];
    return NULL;
}

/* Porte libre la plus proche de porte_depart ; NULL si aucune. Appele sous le mutex. */
static porte_t *meilleure_libre(const char *porte_depart)
{
    porte_t *choix = NULL;
    int meilleure = GRAPHE_INF;
    for (int i = 0; i < nb; i++) {
        if (portes[i].etat != PORTE_LIBRE)
            continue;
        int d = graphe_distance(&g_config.graphe, portes[i].nom, porte_depart);
        if (d < meilleure) {
            meilleure = d;
            choix = &portes[i];
        }
    }
    return choix;
}

/* Une porte redevient libre : V, ou paiement de la dette. Appele sous le mutex. */
static void rendre_jeton(void)
{
    if (dette > 0)
        dette--;
    else
        sem_post(&libres);
}

/* P sur le semaphore des portes libres, avec attente bornee (date absolue). */
static int prendre_jeton(int prioritaire, int delai_ms)
{
    if (!prioritaire || delai_ms <= 0)
        return sem_trywait(&libres);
    struct timespec limite = rt_timespec(mono_ns() + (int64_t)delai_ms * 1000000LL);
    int rc;
    while ((rc = sem_clockwait(&libres, CLOCK_MONOTONIC, &limite)) != 0 && errno == EINTR)
        ;                                       /* interrompu par un signal : on reprend */
    return rc;
}

static int reserver_sans_verrou(const char *vol, const char *porte_depart, char *porte, size_t taille)
{
    porte_t *choix = meilleure_libre(porte_depart);    /* lecture de l'etat... */
    if (!choix)
        return -1;
    if (pause_us > 0) {                                /* ...fenetre de la course... */
        struct timespec p = { 0, (long)pause_us * 1000L };
        nanosleep(&p, NULL);
    }
    choix->etat = PORTE_RESERVEE;                      /* ...ecriture */
    snprintf(choix->vol, sizeof choix->vol, "%s", vol);
    snprintf(porte, taille, "%s", choix->nom);
    return 0;
}

int gates_reserver(const char *vol, int prioritaire, int delai_ms, const char *porte_depart,
                   char *porte, size_t taille)
{
    if (mode == GATES_SANS_VERROU)
        return reserver_sans_verrou(vol, porte_depart, porte, taille);

    if (prendre_jeton(prioritaire, delai_ms) != 0)
        return -1;                                     /* aucune porte dans le delai */

    pthread_mutex_lock(&moniteur);
    porte_t *choix = meilleure_libre(porte_depart);
    if (!choix) {                                      /* une porte est passee HS entre-temps */
        if (dette > 0)
            dette--;                                   /* notre jeton etait celui de cette porte */
        pthread_mutex_unlock(&moniteur);
        return -1;
    }
    for (int i = 0; i < nb; i++)                       /* le vol rend son ancienne porte */
        if (portes[i].etat == PORTE_RESERVEE && strcmp(portes[i].vol, vol) == 0) {
            portes[i].etat = PORTE_LIBRE;
            portes[i].vol[0] = '\0';
            rendre_jeton();
        }
    choix->etat = PORTE_RESERVEE;
    snprintf(choix->vol, sizeof choix->vol, "%s", vol);
    snprintf(porte, taille, "%s", choix->nom);
    pthread_mutex_unlock(&moniteur);
    return 0;
}

int gates_hors_service(const char *nom, char *vol, size_t taille)
{
    verrouiller();
    porte_t *p = trouver(nom);
    int rc = -1;
    if (p) {
        rc = p->etat == PORTE_RESERVEE ? 1 : p->etat == PORTE_HS ? 2 : 0;
        snprintf(vol, taille, "%s", rc ? p->vol : "");
        if (p->etat == PORTE_LIBRE && mode == GATES_MONITEUR && sem_trywait(&libres) != 0)
            dette++;                                   /* jeton deja pris par un thread en transit */
        p->etat = PORTE_HS;
        p->vol[0] = '\0';
    }
    deverrouiller();
    return rc;
}

int gates_liberer(const char *nom)
{
    verrouiller();
    porte_t *p = trouver(nom);
    if (p && p->etat != PORTE_LIBRE) {
        p->etat = PORTE_LIBRE;
        p->vol[0] = '\0';
        if (mode == GATES_MONITEUR)
            rendre_jeton();
    }
    deverrouiller();
    return p ? 0 : -1;
}

void gates_etat(char *sortie, size_t taille)
{
    size_t pos = 0;
    sortie[0] = '\0';
    verrouiller();
    for (int i = 0; i < nb && pos < taille; i++) {
        const char *e = portes[i].etat == PORTE_LIBRE ? "libre"
                      : portes[i].etat == PORTE_HS    ? "HS"
                                                      : portes[i].vol;
        int w = snprintf(sortie + pos, taille - pos, "%s%s:%s", i ? " " : "", portes[i].nom, e);
        if (w < 0)
            break;
        pos += (size_t)w;
    }
    deverrouiller();
}

int gates_verifier(char *explication, size_t taille)
{
    pthread_mutex_lock(&moniteur);
    int l = 0, s = 0, rc = 0;
    for (int i = 0; i < nb; i++)
        if (portes[i].etat == PORTE_LIBRE)
            l++;
    sem_getvalue(&libres, &s);
    snprintf(explication, taille, "ok");
    if (s != l || dette != 0) {
        snprintf(explication, taille, "semaphore %d, portes libres %d, dette %d", s, l, dette);
        rc = -1;
    }
    for (int i = 0; i < nb && rc == 0; i++)
        for (int j = i + 1; j < nb; j++)
            if (portes[i].etat == PORTE_RESERVEE && portes[j].etat == PORTE_RESERVEE &&
                strcmp(portes[i].vol, portes[j].vol) == 0) {
                snprintf(explication, taille, "%s tient %s et %s", portes[i].vol, portes[i].nom,
                         portes[j].nom);
                rc = -1;
                break;
            }
    pthread_mutex_unlock(&moniteur);
    return rc;
}

/*
 * passagers.c - noeud D : T2 files de securite, T6 groupes (bande IA), T7 notification, bus.
 */
#include "noeud_d.h"

#include "bandes.h"
#include "config.h"
#include "file.h"
#include "horloge.h"
#include "journal.h"
#include "routage.h"
#include "rt.h"

#include <errno.h>
#include <math.h>
#include <semaphore.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#define GROUPES_MAX 16

tache_t T2, T6, T7;

static file_t       file_t7;
static pthread_t    th_t2, th_t6[GROUPES_POOL], th_t7;
static periodique_t per_t2;
static atomic_int   arret_bus = 0;

/* ---------- zones de securite (T0 via routage ecrit, T2 lit) ---------- */

typedef struct {
    programme_zone_t prog;
    int              personnes;
    double           publiee;       /* derniere attente envoyee a C, -1 : jamais */
    double           t_recu_ns;     /* reception du dernier QUEUE_LEVEL */
} zone_t;

static zone_t          zones[CONFIG_ZONES_MAX];
static int             nb_zones;
static pthread_mutex_t verrou_zones;

/* ---------- bus ---------- */

typedef struct {
    int    libre;
    char   vol[8];
    double fin_scenario;            /* fin du transfert, horloge du scenario */
} bus_t;

static sem_t           bus_libres;  /* semaphore compteur : bus disponibles */
static bus_t           bus[NB_BUS];
static pthread_mutex_t verrou_bus;
static int             rang_bus;    /* ordre dans lequel les groupes obtiennent un bus */

/* ---------- file de la bande IA : la plus haute priorite d'abord, puis l'ordre d'arrivee ---------- */

typedef struct {
    evt_t evt;
    int   prio;
    long  ordre;
} travail_t;

static struct {
    pthread_mutex_t m;
    sem_t           pleins;
    travail_t       t[FILE_CAPACITE];
    int             n, fermee;
    long            ordre, pertes;
} bande;

static int bande_deposer(const msg_t *m, int prio, int64_t t_depot)
{
    pthread_mutex_lock(&bande.m);
    if (bande.fermee || bande.n >= FILE_CAPACITE) {
        bande.pertes++;
        pthread_mutex_unlock(&bande.m);
        return -1;
    }
    travail_t *w = &bande.t[bande.n++];
    w->evt.msg = *m;
    w->evt.t_depot = t_depot;
    w->prio = prio;
    w->ordre = bande.ordre++;
    pthread_mutex_unlock(&bande.m);
    sem_post(&bande.pleins);
    return 0;
}

static int bande_retirer(travail_t *sortie)
{
    while (sem_wait(&bande.pleins) != 0)
        if (errno != EINTR)
            return -1;
    pthread_mutex_lock(&bande.m);
    if (bande.n == 0) {                            /* jeton de fermeture */
        pthread_mutex_unlock(&bande.m);
        sem_post(&bande.pleins);
        return -1;
    }
    int k = 0;
    for (int i = 1; i < bande.n; i++)
        if (bande.t[i].prio > bande.t[k].prio ||
            (bande.t[i].prio == bande.t[k].prio && bande.t[i].ordre < bande.t[k].ordre))
            k = i;
    *sortie = bande.t[k];
    bande.t[k] = bande.t[--bande.n];
    pthread_mutex_unlock(&bande.m);
    return 0;
}

/* ---------- groupes en correspondance (pool T6, T7, bilan) ---------- */

typedef struct {
    char   vol[8];
    int    en_cours;                /* un thread de la bande le traite (calcul ou attente) */
    int    bus;                     /* -1 : a pied */
    int    nombre, bande, prioritaire, rang;
    double risque, t_recu_ns;
    double heure_demande;           /* debut de l'attente d'un bus, horloge du scenario */
    double heure_bus;               /* bus obtenu, -1 : aucun */
    double pret, arrivee_porte, fermeture;   /* groupe debarque ; arrivee a la porte de depart */
    int    sauvee, notifie;
    double heure_notif, r_notif_ms;
} groupe_t;

static groupe_t        groupes[GROUPES_MAX];
static int             nb_groupes;
static pthread_mutex_t verrou_groupes;

static double attente_zone(const char *nom)
{
    double a = 0;
    pthread_mutex_lock(&verrou_zones);
    for (int i = 0; i < nb_zones; i++)
        if (strcmp(zones[i].prog.zone, nom) == 0)
            a = zones[i].personnes / zones[i].prog.debit_par_min;
    pthread_mutex_unlock(&verrou_zones);
    return a;
}

static void hms(double sec, char *sortie, size_t taille)
{
    if (sec < 0)
        snprintf(sortie, taille, "—");
    else
        scenario_format((int)lround(sec), sortie, taille);
}

/* ---------- T2 : files de securite et fin des transferts ---------- */

static void t2_files(void *ctx)
{
    (void)ctx;
    for (int i = 0; i < nb_zones; i++) {
        pthread_mutex_lock(&verrou_zones);
        zone_t *z = &zones[i];
        double attente = z->personnes / z->prog.debit_par_min;
        int publier = z->publiee < 0 || fabs(attente - z->publiee) >= 1.0;
        double t_recu = z->t_recu_ns;
        if (publier)
            z->publiee = attente;
        pthread_mutex_unlock(&verrou_zones);

        if (publier) {
            msg_t e;
            routage_init_msg(&e, MSG_EVENT, 'D', "C");
            msg_ajouter_texte(&e, "sous_type", "file");
            msg_ajouter_texte(&e, "zone", z->prog.zone);
            msg_ajouter_nombre(&e, "attente_min", round(attente * 10) / 10);
            msg_ajouter_nombre(&e, "t_recu_ns", t_recu);
            routage_envoyer(&e);
            journal_ecrire("T2", "zone %s : %d personnes, attente %.1f min publiee", z->prog.zone,
                           z->personnes, attente);
        }
    }

    double maintenant = horloge_scenario_sec();
    if (maintenant < 0)
        return;
    for (int i = 0; i < NB_BUS; i++) {
        pthread_mutex_lock(&verrou_bus);
        int fini = !bus[i].libre && bus[i].fin_scenario <= maintenant;
        char vol[8];
        if (fini) {
            snprintf(vol, sizeof vol, "%s", bus[i].vol);
            bus[i].libre = 1;
            bus[i].vol[0] = '\0';
        }
        pthread_mutex_unlock(&verrou_bus);
        if (fini) {
            journal_ecrire("T2", "bus B%d libere (service de %s termine)", i + 1, vol);
            sem_post(&bus_libres);                     /* V : reveille l'attente la plus prioritaire */
        }
    }
}

/* ---------- T6 : chemin du groupe, puis attente bornee d'un bus ---------- */

/* Attend un bus jusqu'a l'heure limite (scenario). Renvoie le numero du bus, ou -1.
 * L'attente porte sur CLOCK_MONOTONIC : la limite est convertie une fois en date absolue. */
static int attendre_bus(const char *vol, double limite_sc, double pret_sc, double trajet_min,
                        double *heure_bus)
{
    int64_t limite = horloge_scenario_vers_mono(limite_sc);
    int rc;
    if (limite < 0 || limite <= mono_ns()) {
        rc = sem_trywait(&bus_libres);                 /* plus le temps d'attendre */
    } else {
        struct timespec ts = rt_timespec(limite);
        while ((rc = sem_clockwait(&bus_libres, CLOCK_MONOTONIC, &ts)) != 0 && errno == EINTR)
            ;
    }
    if (rc != 0 || atomic_load(&arret_bus))
        return -1;

    int n = -1;
    double maintenant = horloge_scenario_sec();
    pthread_mutex_lock(&verrou_bus);
    for (int i = 0; i < NB_BUS && n < 0; i++)
        if (bus[i].libre) {
            n = i;
            bus[i].libre = 0;
            snprintf(bus[i].vol, sizeof bus[i].vol, "%s", vol);
            double depart = maintenant > pret_sc ? maintenant : pret_sc;
            bus[i].fin_scenario = depart + (trajet_min + BUS_RETOUR_MIN) * 60;
        }
    pthread_mutex_unlock(&verrou_bus);
    if (n < 0)
        sem_post(&bus_libres);                         /* incoherence : rendre le jeton */
    *heure_bus = maintenant;
    return n;
}

static groupe_t *groupe(const char *vol)
{
    for (int i = 0; i < nb_groupes; i++)
        if (strcmp(groupes[i].vol, vol) == 0)
            return &groupes[i];
    if (nb_groupes >= GROUPES_MAX)
        return NULL;
    groupe_t *g = &groupes[nb_groupes++];
    memset(g, 0, sizeof *g);
    snprintf(g->vol, sizeof g->vol, "%s", vol);
    g->bus = -1;
    g->heure_demande = g->heure_bus = g->heure_notif = -1;
    return g;
}

static void traiter_groupe(const travail_t *w)
{
    const msg_t *m = &w->evt.msg;
    int64_t cpu = rt_cpu_thread_ns();
    const char *vol = msg_texte(m, "vol"), *porte = msg_texte(m, "porte");
    const char *depart = msg_texte(m, "porte_depart");
    double nombre = 0, prio = 0, t_recu = 0, risque = -1, arrivee = -1;
    msg_nombre(m, "nombre", &nombre);
    msg_nombre(m, "prioritaire", &prio);
    msg_nombre(m, "t_recu_ns", &t_recu);
    msg_nombre(m, "risque", &risque);
    msg_nombre(m, "arrivee_estimee", &arrivee);
    const programme_vol_t *p = vol ? config_vol(vol) : NULL;

    int distance;
    char chemin[96];
    pthread_mutex_lock(&verrou_groupes);
    groupe_t *g = vol ? groupe(vol) : NULL;
    int occupe = g && g->en_cours;
    if (g && !occupe) {
        g->en_cours = 1;
        g->nombre = (int)nombre;
        g->risque = risque;
        g->bande = w->prio;
        g->prioritaire = prio != 0;
        if (g->t_recu_ns == 0)
            g->t_recu_ns = t_recu;
    }
    pthread_mutex_unlock(&verrou_groupes);
    if (occupe) {
        journal_ecrire("T6", "%s : groupe deja en cours de traitement, demande %s ignoree", vol, m->id);
        tache_job_fin(&T6, w->evt.t_depot, cpu);
        return;
    }
    if (!g || !p || !porte || !depart ||
        graphe_chemin(&g_config.graphe, porte, depart, &distance, chemin, sizeof chemin) != 0) {
        journal_ecrire("T6", "GROUP_REQ %s : chemin impossible", m->id);
        if (g) {
            pthread_mutex_lock(&verrou_groupes);
            g->en_cours = 0;
            pthread_mutex_unlock(&verrou_groupes);
        }
        tache_job_fin(&T6, w->evt.t_depot, cpu);
        return;
    }

    /* Modele de transfert, en heure de l'aeroport (secondes depuis minuit). */
    double marche = distance / VITESSE_MARCHE;
    double securite = strstr(chemin, "S1") ? attente_zone("S1") : 0;
    double trajet_bus = distance / VITESSE_BUS + COUPE_FILE_MIN;
    double pret = (arrivee > 0 ? arrivee : p->arrivee_prevue) + (6 + 0.05 * nombre) * 60;
    double fermeture = p->depart_suivant - FERMETURE_MIN * 60;
    double limite_bus = fermeture - trajet_bus * 60;   /* dernier bus encore utile */
    int besoin_bus = g->bus < 0 && prio != 0 && distance >= BUS_DISTANCE_MIN_M;
    journal_ecrire("T6", "%s : %s, %d m, %.1f min de marche + %.1f min de securite, bande IA %d%s",
                   vol, chemin, distance, marche, securite, w->prio,
                   besoin_bus ? ", demande un bus" : "");
    tache_job_fin(&T6, w->evt.t_depot, cpu);         /* le job de T6 s'arrete au calcul */

    /* Attente bornee d'un bus : hors du job de T6, toujours a la priorite de la bande. */
    double heure_bus = -1, demande = horloge_scenario_sec();
    int b = g->bus;
    if (besoin_bus) {
        char lim[16];
        hms(limite_bus, lim, sizeof lim);
        journal_ecrire("T6", "%s attend un bus (bande %d), dernier bus utile a %s", vol, w->prio, lim);
        b = attendre_bus(vol, limite_bus, pret, trajet_bus, &heure_bus);
        if (b >= 0) {
            char h[16];
            hms(heure_bus, h, sizeof h);
            journal_ecrire("T6", "%s : bus B%d obtenu a %s apres %.1f min d'attente", vol, b + 1, h,
                           (heure_bus - demande) / 60);
        } else if (!atomic_load(&arret_bus)) {
            journal_ecrire("T6", "%s : aucun bus avant %s, le groupe marchera", vol, lim);
        }
    }

    /* Le groupe part quand il est debarque ET qu'il connait son transport : un groupe qui a
     * attendu un bus en vain a perdu ce temps a la porte. */
    double arrivee_porte;
    if (b >= 0) {
        double h = heure_bus >= 0 ? heure_bus : pret;
        arrivee_porte = (h > pret ? h : pret) + trajet_bus * 60;
    } else {
        double connu = horloge_scenario_sec();
        arrivee_porte = (connu > pret ? connu : pret) + (marche + securite) * 60;
    }

    pthread_mutex_lock(&verrou_groupes);
    if (b >= 0 && g->bus < 0) {
        g->bus = b;
        g->heure_bus = heure_bus;
        g->rang = ++rang_bus;
    }
    if (besoin_bus)
        g->heure_demande = demande;
    g->pret = pret;
    g->arrivee_porte = arrivee_porte;
    g->fermeture = fermeture;
    g->sauvee = arrivee_porte <= fermeture;
    g->en_cours = 0;
    pthread_mutex_unlock(&verrou_groupes);

    msg_t n;                                           /* message interne a D, vers T7 */
    routage_init_msg(&n, MSG_GROUP_REQ, 'D', "D");
    msg_ajouter_texte(&n, "vol", vol);
    msg_ajouter_nombre(&n, "nombre", nombre);
    msg_ajouter_texte(&n, "porte", porte);
    msg_ajouter_texte(&n, "porte_depart", depart);
    msg_ajouter_texte(&n, "chemin", chemin);
    msg_ajouter_nombre(&n, "marche_min", round(marche * 10) / 10);
    msg_ajouter_nombre(&n, "securite_min", round((b >= 0 ? COUPE_FILE_MIN : securite) * 10) / 10);
    msg_ajouter_nombre(&n, "bus", b + 1);              /* 0 : a pied */
    msg_ajouter_booleen(&n, "prioritaire", prio != 0);
    msg_ajouter_nombre(&n, "bande", w->prio);
    msg_ajouter_booleen(&n, "sauvee", arrivee_porte <= fermeture);
    msg_ajouter_nombre(&n, "arrivee_porte", arrivee_porte);
    msg_ajouter_nombre(&n, "t_recu_ns", t_recu);
    n.t_mono_ns = mono_ns();
    if (file_deposer(&file_t7, &n, mono_ns()) != 0)
        journal_ecrire("T6", "file de T7 pleine");
}

static void *t6_groupe(void *arg)
{
    (void)arg;
    travail_t w;
    while (bande_retirer(&w) == 0) {
        rt_changer_priorite(w.prio);                   /* priorite du groupe, fixee par C */
        traiter_groupe(&w);
        rt_changer_priorite(BANDE_IA_MAX);             /* au repos : prendre vite le suivant */
    }
    return NULL;
}

/* ---------- T7 : notification du groupe, a la priorite du groupe ---------- */

static void *t7_notification(void *arg)
{
    (void)arg;
    evt_t e;
    while (file_retirer(&file_t7, &e) == 0) {
        const msg_t *m = &e.msg;
        double nombre = 0, marche = 0, securite = 0, b = 0, prio = 0, t_recu = 0, bande_p = 0;
        double sauvee = 0, arrivee_porte = -1;
        msg_nombre(m, "bande", &bande_p);
        rt_changer_priorite(bande_ia_borner(bande_p));
        int64_t cpu = rt_cpu_thread_ns();
        msg_nombre(m, "nombre", &nombre);
        msg_nombre(m, "marche_min", &marche);
        msg_nombre(m, "securite_min", &securite);
        msg_nombre(m, "bus", &b);
        msg_nombre(m, "prioritaire", &prio);
        msg_nombre(m, "t_recu_ns", &t_recu);
        msg_nombre(m, "sauvee", &sauvee);
        msg_nombre(m, "arrivee_porte", &arrivee_porte);
        const char *vol = msg_texte(m, "vol");
        char transport[24], arr[16];
        if (b > 0)
            snprintf(transport, sizeof transport, "bus B%d", (int)b);
        else
            snprintf(transport, sizeof transport, "a pied");
        hms(arrivee_porte, arr, sizeof arr);
        journal_ecrire("T7", "NOTIFICATION %s%s : %d passagers en correspondance, debarquement porte %s, "
                       "%s vers %s par %s (%.1f min de marche, %.1f min de securite), "
                       "porte de depart vers %s : correspondance %s",
                       vol, prio != 0 ? " [PRIORITAIRE]" : "", (int)nombre, msg_texte(m, "porte"),
                       transport, msg_texte(m, "porte_depart"), msg_texte(m, "chemin"), marche,
                       securite, arr, sauvee != 0 ? "tenue" : "MANQUEE");
        double r_ms = t_recu > 0 ? ((double)mono_ns() - t_recu) / 1e6 : -1;
        if (r_ms >= 0)
            journal_ecrire("T7", "%s : notification %.3f ms apres l'evenement d'origine", vol, r_ms);
        pthread_mutex_lock(&verrou_groupes);
        for (int i = 0; vol && i < nb_groupes; i++)
            if (strcmp(groupes[i].vol, vol) == 0 && !groupes[i].notifie) {
                groupes[i].notifie = 1;
                groupes[i].heure_notif = horloge_scenario_sec();
                groupes[i].r_notif_ms = r_ms;
            }
        pthread_mutex_unlock(&verrou_groupes);
        tache_job_fin(&T7, e.t_depot, cpu);
        rt_changer_priorite(BANDE_IA_MAX);
    }
    return NULL;
}

/* ---------- cycle de vie ---------- */

int noeud_d_init(void)
{
    rt_mutex_init(&verrou_zones);
    rt_mutex_init(&verrou_bus);
    rt_mutex_init(&verrou_groupes);
    rt_mutex_init(&bande.m);
    nb_zones = g_config.nb_zones;
    for (int i = 0; i < nb_zones; i++) {
        zones[i].prog = g_config.zones[i];
        zones[i].personnes = zones[i].prog.personnes;
        zones[i].publiee = -1;
        zones[i].t_recu_ns = 0;
    }
    for (int i = 0; i < NB_BUS; i++)
        bus[i].libre = 1;
    if (sem_init(&bus_libres, 0, NB_BUS) != 0 || sem_init(&bande.pleins, 0, 0) != 0)
        return -1;
    tache_init(&T2, "T2", "Files de sécurité", 'D', TACHE_PERIODIQUE, 55, 20, 500, 500, 1);
    tache_init(&T6, "T6", "Chemin du groupe (bande IA)", 'D', TACHE_SPORADIQUE, BANDE_IA_FIXE,
               10, 100, 300, GROUPES_POOL);
    tache_init(&T7, "T7", "Notification (bande IA)", 'D', TACHE_SPORADIQUE, BANDE_IA_FIXE,
               2, 100, 500, 1);
    return file_init(&file_t7, "T7");
}

int noeud_d_bus_occupes(const char *liste)
{
    char copie[128];
    snprintf(copie, sizeof copie, "%s", liste);
    int n = 0;
    for (char *sauve = NULL, *h = strtok_r(copie, ",", &sauve); h; h = strtok_r(NULL, ",", &sauve)) {
        int sec = scenario_secondes(h);
        if (sec < 0 || n >= NB_BUS || sem_trywait(&bus_libres) != 0)
            return -1;
        bus[n].libre = 0;
        snprintf(bus[n].vol, sizeof bus[n].vol, "autre");
        bus[n].fin_scenario = sec;
        n++;
    }
    return n;
}

int noeud_d_demarrer(int64_t depart)
{
    per_t2 = (periodique_t){ &T2, t2_files, NULL, depart };
    int rc = 0;
    for (int i = 0; i < GROUPES_POOL; i++) {
        char nom[16];
        snprintf(nom, sizeof nom, "D-T6-groupe%d", i);
        rc |= rt_creer_thread(&th_t6[i], nom, BANDE_IA_MAX, t6_groupe, NULL);
    }
    rc |= rt_creer_thread(&th_t7, "D-T7-notif", BANDE_IA_MAX, t7_notification, NULL);
    rc |= rt_creer_thread(&th_t2, "D-T2-files", T2.prio, tache_boucle_periodique, &per_t2);
    return rc ? -1 : 0;
}

void noeud_d_recevoir(const msg_t *m)
{
    if (m->type == MSG_QUEUE_LEVEL) {
        const char *nom = msg_texte(m, "zone");
        double personnes = -1, t_recu = 0;
        msg_nombre(m, "personnes", &personnes);
        msg_nombre(m, "t_recu_ns", &t_recu);
        int trouvee = 0;
        pthread_mutex_lock(&verrou_zones);
        for (int i = 0; nom && i < nb_zones; i++)
            if (strcmp(zones[i].prog.zone, nom) == 0 && personnes >= 0) {
                zones[i].personnes = (int)personnes;
                zones[i].t_recu_ns = t_recu;
                trouvee = 1;
            }
        pthread_mutex_unlock(&verrou_zones);
        if (!trouvee)
            journal_ecrire("D", "QUEUE_LEVEL %s : zone inconnue ou personnes invalide", m->id);
    } else if (m->type == MSG_GROUP_REQ) {
        double p = BANDE_IA_FIXE;
        msg_nombre(m, "bande", &p);                    /* bornee : jamais hors de la bande IA */
        if (bande_deposer(m, bande_ia_borner(p), mono_ns()) != 0)
            journal_ecrire("D", "file de la bande IA pleine : %s perdu", m->id);
    }
}

int noeud_d_bus_libres(void)
{
    int v = 0;                                     /* la table, pas le semaphore : a l'arret, */
    pthread_mutex_lock(&verrou_bus);               /* des jetons reveillent les attentes */
    for (int i = 0; i < NB_BUS; i++)
        v += bus[i].libre;
    pthread_mutex_unlock(&verrou_bus);
    return v;
}

void noeud_d_arreter(void)
{
    atomic_store(&arret_bus, 1);
    for (int i = 0; i < GROUPES_POOL; i++)
        sem_post(&bus_libres);                         /* reveille les attentes de bus */
    pthread_mutex_lock(&bande.m);
    bande.fermee = 1;
    pthread_mutex_unlock(&bande.m);
    sem_post(&bande.pleins);
    file_fermer(&file_t7);
}

void noeud_d_attendre(void)
{
    pthread_join(th_t2, NULL);
    for (int i = 0; i < GROUPES_POOL; i++)
        pthread_join(th_t6[i], NULL);
    pthread_join(th_t7, NULL);
}

void noeud_d_bilan(FILE *f)
{
    fprintf(f, "| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | "
               "Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | "
               "Notification | Événement → notification (ms) |\n");
    fprintf(f, "|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n");
    int sauves = 0, total = 0;
    pthread_mutex_lock(&verrou_groupes);
    for (int i = 0; i < nb_groupes; i++) {
        const groupe_t *g = &groupes[i];
        char r[16], dem[16], hb[16], pr[16], arr[16], ferm[16], notif[16], rang[16], transport[16], rn[16];
        if (g->risque >= 0)
            snprintf(r, sizeof r, "%.3f", g->risque);
        else
            snprintf(r, sizeof r, "—");
        hms(g->heure_demande, dem, sizeof dem);
        hms(g->heure_bus, hb, sizeof hb);
        hms(g->pret, pr, sizeof pr);
        hms(g->arrivee_porte, arr, sizeof arr);
        hms(g->fermeture, ferm, sizeof ferm);
        hms(g->heure_notif, notif, sizeof notif);
        if (g->rang > 0)
            snprintf(rang, sizeof rang, "%d", g->rang);
        else
            snprintf(rang, sizeof rang, "—");
        if (g->bus >= 0)
            snprintf(transport, sizeof transport, "bus B%d", g->bus + 1);
        else
            snprintf(transport, sizeof transport, "à pied");
        if (g->notifie && g->r_notif_ms >= 0)
            snprintf(rn, sizeof rn, "%.1f", g->r_notif_ms);
        else
            snprintf(rn, sizeof rn, "—");
        fprintf(f, "| %s | %d | %s | %d | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s |\n",
                g->vol, g->nombre, r, g->bande, transport, rang, dem, hb, pr, arr, ferm,
                g->sauvee ? "tenue" : "manquée", notif, rn);
        total += g->nombre;
        if (g->sauvee)
            sauves += g->nombre;
    }
    pthread_mutex_unlock(&verrou_groupes);
    fprintf(f, "\nCorrespondances tenues : %d / %d passagers.\n", sauves, total);
}

/*
 * config.c - lecture des donnees statiques de l'aeroport (voir config.h).
 */
#include "config.h"

#include "horloge.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

config_t g_config;

void config_fichier(const char *nom, char *chemin, size_t taille)
{
    snprintf(chemin, taille, "%s/%s", g_config.dossier, nom);
}

/* Decoupe une ligne CSV en champs (les champs vides sont conserves). */
static int champs_csv(char *ligne, char **champs, int max)
{
    int n = 0;
    char *p = ligne;
    while (n < max) {
        champs[n++] = p;
        char *virgule = strchr(p, ',');
        if (!virgule)
            break;
        *virgule = '\0';
        p = virgule + 1;
    }
    return n;
}

typedef int (*ligne_fn)(char **champs, int n, int numero, const char *fichier);

static int lire_csv(const char *nom, ligne_fn traiter)
{
    char chemin[256], ligne[256];
    config_fichier(nom, chemin, sizeof chemin);
    FILE *f = fopen(chemin, "r");
    if (!f) {
        fprintf(stderr, "config : %s introuvable\n", chemin);
        return -1;
    }
    int numero = 0, rc = 0;
    while (rc == 0 && fgets(ligne, sizeof ligne, f)) {
        numero++;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (numero == 1 || ligne[0] == '\0' || ligne[0] == '#')
            continue;
        char *champs[12];
        int n = champs_csv(ligne, champs, 12);
        rc = traiter(champs, n, numero, chemin);
    }
    fclose(f);
    return rc;
}

static int copier(char *dst, size_t taille, const char *src)
{
    if (strlen(src) >= taille)
        return -1;
    strcpy(dst, src);
    return 0;
}

static int ligne_vol(char **c, int n, int numero, const char *fichier)
{
    if (n != 8 || g_config.nb_vols >= CONFIG_VOLS_MAX)
        goto erreur;
    programme_vol_t *v = &g_config.vols[g_config.nb_vols];
    v->arrivee_prevue = scenario_secondes(c[1]);
    v->depart_suivant = scenario_secondes(c[6]);
    v->passagers = atoi(c[3]);
    v->correspondances = atoi(c[4]);
    if (copier(v->vol, sizeof v->vol, c[0]) || copier(v->porte, sizeof v->porte, c[2]) ||
        copier(v->vol_suivant, sizeof v->vol_suivant, c[5]) ||
        copier(v->porte_depart, sizeof v->porte_depart, c[7]) ||
        v->arrivee_prevue < 0 || v->depart_suivant < 0)
        goto erreur;
    g_config.nb_vols++;
    return 0;
erreur:
    fprintf(stderr, "config : %s ligne %d invalide\n", fichier, numero);
    return -1;
}

static int ligne_zone(char **c, int n, int numero, const char *fichier)
{
    if (n != 3 || g_config.nb_zones >= CONFIG_ZONES_MAX)
        goto erreur;
    programme_zone_t *z = &g_config.zones[g_config.nb_zones];
    if (copier(z->zone, sizeof z->zone, c[0]))
        goto erreur;
    z->personnes = atoi(c[1]);
    z->debit_par_min = atof(c[2]);
    if (z->debit_par_min <= 0)
        goto erreur;
    g_config.nb_zones++;
    return 0;
erreur:
    fprintf(stderr, "config : %s ligne %d invalide\n", fichier, numero);
    return -1;
}

int config_charger(const char *dossier)
{
    memset(&g_config, 0, sizeof g_config);
    snprintf(g_config.dossier, sizeof g_config.dossier, "%s", dossier);
    char chemin[256];
    config_fichier("graphe.csv", chemin, sizeof chemin);
    if (graphe_charger(&g_config.graphe, chemin) != 0) {
        fprintf(stderr, "config : graphe %s illisible\n", chemin);
        return -1;
    }
    if (lire_csv("vols.csv", ligne_vol) != 0 || lire_csv("zones.csv", ligne_zone) != 0)
        return -1;
    for (int i = 0; i < g_config.nb_vols; i++) {
        const programme_vol_t *v = &g_config.vols[i];
        if (graphe_indice(&g_config.graphe, v->porte) < 0 ||
            graphe_indice(&g_config.graphe, v->porte_depart) < 0) {
            fprintf(stderr, "config : porte de %s absente du graphe\n", v->vol);
            return -1;
        }
    }
    return 0;
}

const programme_vol_t *config_vol(const char *vol)
{
    for (int i = 0; i < g_config.nb_vols; i++)
        if (strcmp(g_config.vols[i].vol, vol) == 0)
            return &g_config.vols[i];
    return NULL;
}

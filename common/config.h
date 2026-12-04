/*
 * config.h - donnees statiques de l'aeroport, lues une fois au demarrage.
 *
 *   vols.csv    programme du jour : vol, arrivee prevue, porte, passagers, correspondances,
 *               vol suivant, depart suivant, porte de depart
 *   portes.csv  portes d'arrivee attribuables et leur etat initial (lu par A)
 *   zones.csv   zones de securite : personnes en file au depart, debit par minute (lu par D)
 *   graphe.csv  aretes du graphe des portes, en metres
 *
 * Ces donnees ne changent pas pendant l'execution : les noeuds les lisent sans verrou.
 * Ce qui change (retards, portes, files) arrive par messages et a un seul proprietaire.
 */
#ifndef CONFIG_H
#define CONFIG_H

#include "graphe.h"

#define CONFIG_VOLS_MAX  32
#define CONFIG_ZONES_MAX 4

typedef struct {
    char vol[8];
    int  arrivee_prevue;      /* secondes depuis minuit (horloge du scenario) */
    char porte[8];
    int  passagers;
    int  correspondances;
    char vol_suivant[8];
    int  depart_suivant;
    char porte_depart[8];
} programme_vol_t;

typedef struct {
    char zone[8];
    int  personnes;
    double debit_par_min;
} programme_zone_t;

typedef struct {
    char             dossier[200];
    programme_vol_t  vols[CONFIG_VOLS_MAX];
    int              nb_vols;
    programme_zone_t zones[CONFIG_ZONES_MAX];
    int              nb_zones;
    graphe_t         graphe;
} config_t;

extern config_t g_config;

int config_charger(const char *dossier);
const programme_vol_t *config_vol(const char *vol);

/* Chemin d'un fichier du dossier de donnees. */
void config_fichier(const char *nom, char *chemin, size_t taille);

#endif

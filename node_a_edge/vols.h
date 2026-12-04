/*
 * vols.h - table des vols du noeud A (seul proprietaire).
 *
 * Partagee par T0 (retards), T1 (surveillance), T4 (porte attribuee) et T5 (porte perdue) :
 * protegee par un mutex a heritage de priorite. Sans heritage, T1 (prio 75) pourrait
 * attendre un thread T4 (prio 74) preempte par une tache de priorite intermediaire.
 */
#ifndef VOLS_H
#define VOLS_H

#include "config.h"

#include <stddef.h>

typedef enum { VOL_EN_VOL, VOL_AU_SOL } vol_statut_t;

typedef struct {
    programme_vol_t prog;
    int             retard_min;
    int             arrivee_estimee;   /* secondes depuis minuit */
    char            porte[8];          /* "" : aucune porte */
    vol_statut_t    statut;
} vol_t;

int  vols_init(void);

/* Mises a jour ; renvoient -1 si le vol est inconnu. copie peut etre NULL. */
int  vols_maj_retard(const char *vol, int retard_min, vol_t *copie);
int  vols_maj_porte(const char *vol, const char *porte, vol_t *copie);
int  vols_copie(const char *vol, vol_t *copie);

/* Job de T1 : statut des vols selon l'horloge du scenario, alerte si un vol au sol n'a pas de porte. */
void vols_surveiller(void *ctx);

#endif

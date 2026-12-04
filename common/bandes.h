/*
 * bandes.h - les trois bandes de priorites SCHED_FIFO (M6, chapitre 7).
 *
 *   Bande haute (50..99) : C-ia-recep, T0, T5, T1, T4, T8, T2. Priorites fixes calculees
 *                          par Deadline Monotonic. L'IA n'y touche jamais : l'analyse du M5
 *                          reste valable quoi que l'IA reponde.
 *   Bande IA    (30..49) : traitement des groupes en correspondance (T6, T7, attente d'un bus).
 *                          Ordre fixe : tous a 40, servis dans l'ordre d'arrivee.
 *                          Ordre guide : 30 + 19 x risque, le groupe le plus a risque d'abord.
 *   Bande basse (1..29)  : T9 (journal), taches de fond.
 *
 * Une tache de la bande IA ne peut retarder une tache de la bande haute que par les sections
 * critiques courtes qu'elles partagent (mutex a heritage de priorite) : c'est le terme B de
 * l'analyse. Toute priorite recue est bornee a la bande IA, meme une valeur aberrante.
 */
#ifndef BANDES_H
#define BANDES_H

#include <math.h>

#define BANDE_HAUTE_MIN 50
#define BANDE_IA_MIN    30
#define BANDE_IA_MAX    49
#define BANDE_IA_FIXE   40      /* ordre fixe, et repli quand le risque est inconnu */
#define BANDE_BASSE_MAX 29

typedef enum { BANDE_FIXE = 0, BANDE_GUIDEE = 1 } bande_mode_t;

/* Ramene une priorite quelconque dans la bande IA. */
static inline int bande_ia_borner(double p)
{
    if (!(p >= BANDE_IA_MIN))           /* NaN compris */
        return BANDE_IA_MIN;
    if (p > BANDE_IA_MAX)
        return BANDE_IA_MAX;
    return (int)p;
}

/* Priorite d'un groupe : risque dans [0, 1], ou < 0 s'il est inconnu (IA coupee, lente). */
static inline int bande_ia_priorite(double risque, bande_mode_t mode)
{
    if (mode != BANDE_GUIDEE || risque < 0 || risque > 1)
        return BANDE_IA_FIXE;
    return bande_ia_borner(BANDE_IA_MIN + lround(risque * (BANDE_IA_MAX - BANDE_IA_MIN)));
}

#endif

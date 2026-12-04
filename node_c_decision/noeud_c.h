/*
 * noeud_c.h - noeud C : decision (T8, sporadique, Tmin 100 ms, D 250 ms).
 *
 * Pour chaque evenement sur un vol : reserver une porte si besoin (GATE_REQ -> A),
 * demander le risque a l'IA (PREDICT_REQ -> B) en l'attendant au plus 200 ms,
 * sinon appliquer la regle de repli, puis confier le groupe a D (GROUP_REQ) et
 * journaliser la DECISION avec ses temps de reponse.
 *
 * M6 : C fixe aussi la priorite du groupe dans la bande IA (bandes.h). En ordre guide, elle
 * vient du risque ; en ordre fixe, ou si le risque est inconnu (repli), elle vaut 40 pour
 * tous les groupes, servis alors dans l'ordre d'arrivee. T8 lui-meme reste en bande haute.
 */
#ifndef NOEUD_C_H
#define NOEUD_C_H

#include "bandes.h"
#include "protocole.h"
#include "tache.h"

#include <stdio.h>

#define IA_DELAI_MS     200   /* attente maximale de la reponse de B */
#define PORTE_DELAI_MS  100   /* attente maximale de GATE_ACK */
#define REPLI_CORRESPONDANCES 20
#define REPLI_MARGE_MIN       40

extern tache_t T8;

/* ia_hote NULL : pas d'IA, repli systematique. */
int  noeud_c_init(const char *ia_hote, int ia_port);
int  noeud_c_demarrer(void);
void noeud_c_arreter(void);
void noeud_c_attendre(void);

/* Ordre de la bande IA : BANDE_GUIDEE (par defaut) ou BANDE_FIXE. Avant noeud_c_demarrer. */
void noeud_c_bande(bande_mode_t mode);

/* Message pour C : EVENT, RISK, GATE_ACK. */
void noeud_c_recevoir(const msg_t *m);

/* Tableau Markdown des decisions prises. */
void noeud_c_bilan(FILE *f);

#endif

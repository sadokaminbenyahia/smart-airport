/*
 * noeud_d.h - noeud D : passagers.
 *
 *   T2 files        (periodique, P = D = 500 ms, bande haute) : attente a la securite,
 *                   liberation des bus
 *   T6 groupe       (sporadique, D 300 ms, bande IA, pool de GROUPES_POOL threads) :
 *                   plus court chemin du groupe, puis attente bornee d'un bus si besoin
 *   T7 notification (sporadique, D 500 ms, bande IA)  : message au groupe
 *
 * Bande IA (M6, common/bandes.h) : chaque groupe arrive avec sa priorite, fixee par C.
 * Le thread qui le traite prend cette priorite SCHED_FIFO. Deux effets :
 *   - processeur : le groupe le plus prioritaire calcule le premier ;
 *   - bus : les groupes qui attendent un bus dorment sur le meme semaphore ; quand T2 rend
 *     un bus (sem_post), le noyau reveille le thread en attente le plus prioritaire, et a
 *     priorite egale le premier arrive. Ordre fixe (tous a 40) : premier arrive, premier
 *     servi. Ordre guide : le groupe le plus a risque d'abord.
 * L'attente d'un bus n'est pas dans le job de T6 (sa deadline porte sur le calcul) : elle
 * est bornee par la derniere heure ou un bus sert encore a quelque chose.
 *
 * Bus : semaphore compteur initialise a 5 (chapitres 4 et 5), jamais plus de 5 groupes
 * transportes a la fois.
 */
#ifndef NOEUD_D_H
#define NOEUD_D_H

#include "protocole.h"
#include "tache.h"

#include <stdint.h>
#include <stdio.h>

#define NB_BUS 5
#define BUS_DISTANCE_MIN_M 400     /* en dessous, le groupe marche */
#define GROUPES_POOL 4             /* threads de la bande IA pour T6 */

/* Modele de transfert : valeurs moyennes du monde simule (cloud/generate_data.py). */
#define VITESSE_MARCHE   70.0      /* m/min */
#define VITESSE_BUS     300.0      /* m/min, cote piste */
#define COUPE_FILE_MIN    2.0      /* securite en file prioritaire pour un groupe en bus */
#define FERMETURE_MIN    13.0      /* embarquement ferme 13 min avant le depart */
#define BUS_RETOUR_MIN   10.0      /* le bus redevient libre 10 min apres le depot */

extern tache_t T2, T6, T7;

int  noeud_d_init(void);

/* Bus deja en service au debut : "10:50,11:00,12:00" (heure ou chacun se libere).
 * Avant noeud_d_demarrer ; -1 si la liste est invalide ou trop longue. */
int  noeud_d_bus_occupes(const char *liste);

int  noeud_d_demarrer(int64_t depart);
void noeud_d_arreter(void);
void noeud_d_attendre(void);

/* Message pour D : QUEUE_LEVEL, GROUP_REQ. */
void noeud_d_recevoir(const msg_t *m);

/* Nombre de bus libres (valeur du semaphore). */
int  noeud_d_bus_libres(void);

/* Tableau Markdown des groupes : transport, correspondance sauvee ou non, temps de reponse. */
void noeud_d_bilan(FILE *f);

#endif

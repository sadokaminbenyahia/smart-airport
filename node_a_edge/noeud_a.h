/*
 * noeud_a.h - noeud A : vols et portes.
 *
 *   T0 acquisition (sporadique, Tmin 20 ms, D 20 ms) : recoit les evenements du simulateur
 *   T5 alerte      (sporadique, Tmin 200 ms, D 50 ms) : retire une porte hors service
 *   T1 vols        (periodique, P = D = 100 ms)       : surveille l'etat des vols
 *   T4 allocation  (sporadique, pool de 3 threads, D 100 ms) : reserve une porte
 *
 * A est le seul proprietaire de la table des vols et de l'etat des portes.
 */
#ifndef NOEUD_A_H
#define NOEUD_A_H

#include "protocole.h"
#include "tache.h"

#include <stdint.h>

#define T4_POOL 3
#define T4_DELAI_PORTE_MS 60     /* attente maximale d'une porte libre (prioritaire) */

extern tache_t T0, T1, T4, T5;

int  noeud_a_init(int port, int sessions);
int  noeud_a_demarrer(int64_t depart);
void noeud_a_arreter(void);
void noeud_a_attendre(void);

/* Message pour A (GATE_REQ). */
void noeud_a_recevoir(const msg_t *m);

/* 1 quand le simulateur a fini (nombre de sessions atteint) ; -1 si l'ecoute a echoue. */
int  noeud_a_injection_terminee(void);

/* Etat des portes, pour le bilan. */
void noeud_a_etat_portes(char *sortie, size_t taille);

/* Tri a l'entree de T0 : mesures de file jetees (remplacees par une plus recente) et
 * evenements traites avant un plus ancien, depuis le debut. */
void noeud_a_tri_entree(long *nb_fusionnes, long *nb_reordonnes);

/* 1 : tri a l'entree de T0 (par defaut) ; 0 : ordre d'arrivee, sans fusion (M8, comparaison). */
void noeud_a_entree_triee(int actif);

#endif

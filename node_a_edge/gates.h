/*
 * gates.h - moniteur des portes d'arrivee, propriete exclusive du noeud A (M4).
 *
 * Deux mecanismes, comme le propose l'enonce :
 *   - un semaphore compteur des portes libres : un thread qui le passe (P) est sur
 *     qu'une porte l'attend ; s'il n'y en a aucune, il attend au plus 'delai_ms' ;
 *   - un mutex a heritage de priorite sur l'etat : choisir une porte libre et la marquer
 *     reservee forment UNE seule section critique.
 *
 * Mode GATES_SANS_VERROU (option --unsafe) : ni mutex ni semaphore, et une pause entre la
 * lecture de l'etat et son ecriture. Il sert a montrer la double reservation.
 *
 * Hypothese : une porte = un seul creneau a la fois, sans chevauchement partiel.
 */
#ifndef GATES_H
#define GATES_H

#include <stddef.h>

typedef enum { GATES_MONITEUR, GATES_SANS_VERROU } gates_mode_t;

/* A appeler avant toute utilisation concurrente. pause_us : pause entre lecture et
 * ecriture en mode sans verrou (0 : aucune). */
void gates_mode(gates_mode_t mode, int pause_us);

int  gates_init(void);                     /* lit portes.csv (dossier de donnees) */

/* Remet l'etat a zero depuis "G12:hs,G15:libre,G18:TU703" (bancs d'essai, hors concurrence). */
int  gates_definir(const char *spec);

/* Reserve pour vol la porte libre la plus proche de porte_depart.
 * Prioritaire : attend au plus delai_ms qu'une porte se libere. Sinon : n'attend pas.
 * Si le vol tenait deja une porte, il la rend. Renvoie 0, ou -1 si aucune porte. */
int  gates_reserver(const char *vol, int prioritaire, int delai_ms, const char *porte_depart,
                    char *porte, size_t taille);

/* Met la porte hors service. Renvoie 1 et le vol qui l'occupait (il doit etre reaffecte),
 * 0 si elle etait libre, 2 si elle etait deja HS, -1 si la porte est inconnue. */
int  gates_hors_service(const char *porte, char *vol, size_t taille);

/* Rend la porte libre (vol parti, ou porte reparee) ; -1 si inconnue. */
int  gates_liberer(const char *porte);

/* "G12:HS G15:TU701 G18:libre" */
void gates_etat(char *sortie, size_t taille);

/* Verifie l'invariant au repos : valeur du semaphore = portes libres, aucune dette,
 * aucun vol sur deux portes. Renvoie 0, ou -1 avec une explication. */
int  gates_verifier(char *explication, size_t taille);

#endif

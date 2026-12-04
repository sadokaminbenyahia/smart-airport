/*
 * graphe.h - graphe des portes (donnee statique, lue au demarrage) et plus court chemin.
 *
 * Sommets : portes, carrefour H, controle de securite S1. Aretes : distances en metres.
 * Le graphe ne change jamais pendant l'execution : chaque noeud peut en lire sa copie
 * sans synchronisation. Seul D en fait un usage dynamique (chemin des groupes, T6).
 */
#ifndef GRAPHE_H
#define GRAPHE_H

#include <stddef.h>

#define GRAPHE_MAX  32
#define GRAPHE_INF  1000000000

typedef struct {
    int  n;
    char noms[GRAPHE_MAX][8];
    int  dist[GRAPHE_MAX][GRAPHE_MAX];   /* arete directe, GRAPHE_INF si absente */
} graphe_t;

/* CSV "a,b,distance_m" ; renvoie 0 ou -1. */
int graphe_charger(graphe_t *g, const char *chemin_csv);

int graphe_indice(const graphe_t *g, const char *nom);

/* Plus court chemin (Dijkstra) ; distance en metres et chemin "G15>H>S1>G22".
 * Renvoie 0, ou -1 si un sommet est inconnu ou inaccessible. */
int graphe_chemin(const graphe_t *g, const char *depart, const char *arrivee,
                  int *distance, char *chemin, size_t taille);

/* Distance seule ; GRAPHE_INF si inaccessible. */
int graphe_distance(const graphe_t *g, const char *depart, const char *arrivee);

#endif

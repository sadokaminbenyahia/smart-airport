/*
 * graphe.c - chargement du graphe des portes et Dijkstra en O(n^2) (voir graphe.h).
 * n <= 32 : quelques microsecondes, temps borne et previsible.
 */
#include "graphe.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int graphe_indice(const graphe_t *g, const char *nom)
{
    for (int i = 0; i < g->n; i++)
        if (strcmp(g->noms[i], nom) == 0)
            return i;
    return -1;
}

static int sommet(graphe_t *g, const char *nom)
{
    int i = graphe_indice(g, nom);
    if (i >= 0)
        return i;
    if (g->n >= GRAPHE_MAX || strlen(nom) >= sizeof g->noms[0])
        return -1;
    i = g->n++;
    snprintf(g->noms[i], sizeof g->noms[i], "%s", nom);
    for (int j = 0; j < GRAPHE_MAX; j++)
        g->dist[i][j] = g->dist[j][i] = (i == j) ? 0 : GRAPHE_INF;
    return i;
}

int graphe_charger(graphe_t *g, const char *chemin_csv)
{
    FILE *f = fopen(chemin_csv, "r");
    if (!f)
        return -1;
    memset(g, 0, sizeof *g);
    char ligne[128];
    int rc = 0, numero = 0;
    while (fgets(ligne, sizeof ligne, f)) {
        numero++;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (ligne[0] == '\0' || ligne[0] == '#' || numero == 1)   /* ligne 1 : en-tete */
            continue;
        char a[16], b[16];
        int d;
        if (sscanf(ligne, "%15[^,],%15[^,],%d", a, b, &d) != 3 || d <= 0) {
            fprintf(stderr, "graphe : %s ligne %d invalide : %s\n", chemin_csv, numero, ligne);
            rc = -1;
            break;
        }
        int i = sommet(g, a), j = sommet(g, b);
        if (i < 0 || j < 0) {
            rc = -1;
            break;
        }
        g->dist[i][j] = g->dist[j][i] = d;
    }
    fclose(f);
    return rc;
}

int graphe_chemin(const graphe_t *g, const char *depart, const char *arrivee,
                  int *distance, char *chemin, size_t taille)
{
    int s = graphe_indice(g, depart), t = graphe_indice(g, arrivee);
    if (s < 0 || t < 0)
        return -1;

    int d[GRAPHE_MAX], pred[GRAPHE_MAX], fait[GRAPHE_MAX] = { 0 };
    for (int i = 0; i < g->n; i++) {
        d[i] = GRAPHE_INF;
        pred[i] = -1;
    }
    d[s] = 0;
    for (int k = 0; k < g->n; k++) {
        int u = -1;
        for (int i = 0; i < g->n; i++)
            if (!fait[i] && (u < 0 || d[i] < d[u]))
                u = i;
        if (u < 0 || d[u] == GRAPHE_INF)
            break;
        fait[u] = 1;
        for (int v = 0; v < g->n; v++)
            if (g->dist[u][v] < GRAPHE_INF && d[u] + g->dist[u][v] < d[v]) {
                d[v] = d[u] + g->dist[u][v];
                pred[v] = u;
            }
    }
    if (d[t] == GRAPHE_INF)
        return -1;
    if (distance)
        *distance = d[t];

    if (chemin && taille) {
        int pile[GRAPHE_MAX], n = 0;
        for (int v = t; v >= 0 && n < GRAPHE_MAX; v = pred[v])
            pile[n++] = v;
        size_t pos = 0;
        chemin[0] = '\0';
        for (int i = n - 1; i >= 0 && pos < taille; i--) {
            int w = snprintf(chemin + pos, taille - pos, "%s%s", i == n - 1 ? "" : ">", g->noms[pile[i]]);
            if (w < 0)
                break;
            pos += (size_t)w;
        }
    }
    return 0;
}

int graphe_distance(const graphe_t *g, const char *depart, const char *arrivee)
{
    int d;
    return graphe_chemin(g, depart, arrivee, &d, NULL, 0) == 0 ? d : GRAPHE_INF;
}

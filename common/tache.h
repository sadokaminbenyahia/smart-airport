/*
 * tache.h - gabarits de taches temps reel et mesure de leurs temps.
 *
 * Chaque tache a un descripteur : role, type, priorite, C estime, periode (ou intervalle
 * minimal pour une tache sporadique), deadline relative. A chaque job on mesure :
 *   C = temps CPU consomme par le job (CLOCK_THREAD_CPUTIME_ID, preemptions exclues) ;
 *   R = fin du job - date de liberation (CLOCK_MONOTONIC, preemptions et attentes comprises).
 * R > D compte un depassement d'echeance, ecrit au journal.
 *
 * Periodique : liberation k+1 = liberation k + P, attendue en date absolue (pas de derive).
 * Sporadique : attend un evenement dans une file (semaphore) ; tache_liberation() impose
 *              l'intervalle minimal : un evenement arrive trop tot est libere a
 *              derniere liberation + Tmin (la tache respecte ainsi son modele d'analyse).
 */
#ifndef TACHE_H
#define TACHE_H

#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>

typedef enum { TACHE_PERIODIQUE, TACHE_SPORADIQUE } tache_type_t;

typedef struct {
    /* descripteur */
    const char   *nom;
    const char   *role;
    char          noeud;
    tache_type_t  type;
    int           prio;
    int64_t       c_estime_ns;
    int64_t       periode_ns;        /* P, ou intervalle minimal Tmin */
    int64_t       deadline_ns;       /* D relative */
    int           nb_threads;        /* 1, ou taille du pool */

    /* mesures (protegees par mutex : un pool partage le meme descripteur) */
    pthread_mutex_t mutex;
    long          activations;
    long          depassements;
    long          retardees;         /* evenements arrives avant Tmin */
    int64_t       c_max_ns, c_somme_ns;
    int64_t       r_max_ns, r_somme_ns;
    int64_t       retard_tmin_max_ns;
    int64_t       derniere_liberation;
} tache_t;

/* Drapeau global d'arret : les boucles le testent a chaque activation. */
extern atomic_int taches_arret;

void tache_init(tache_t *t, const char *nom, const char *role, char noeud, tache_type_t type,
                int prio, double c_ms, double p_ms, double d_ms, int nb_threads);

/* Sporadique : renvoie la date de liberation max(arrivee, derniere + Tmin) et dort jusqu'a elle. */
int64_t tache_liberation(tache_t *t, int64_t arrivee);

/* Fin d'un job libere a 'liberation', dont le temps CPU au debut valait 'cpu_debut'. */
void tache_job_fin(tache_t *t, int64_t liberation, int64_t cpu_debut);

/* Boucle d'une tache periodique : appelle job(ctx) a depart, depart + P, depart + 2P... */
typedef struct {
    tache_t *t;
    void   (*job)(void *ctx);
    void    *ctx;
    int64_t  depart;
} periodique_t;

void *tache_boucle_periodique(void *arg);

/* Tableau Markdown des taches et de leurs mesures. */
void taches_tableau(FILE *f, tache_t *const *taches, int n);

#endif

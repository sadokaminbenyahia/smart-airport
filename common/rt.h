/*
 * rt.h - outils temps reel POSIX (chapitre 4).
 *
 *   - attente d'une date ABSOLUE sur CLOCK_MONOTONIC (clock_nanosleep + TIMER_ABSTIME) :
 *     une periode ne derive pas, meme si le reveil est en retard ;
 *   - creation de threads SCHED_FIFO a priorite fixe, epingles sur un coeur ;
 *   - mutex a heritage de priorite (PTHREAD_PRIO_INHERIT) contre l'inversion de priorite ;
 *   - temps CPU consomme par le thread (CLOCK_THREAD_CPUTIME_ID) pour mesurer les C.
 */
#ifndef RT_H
#define RT_H

#include "horloge.h"

#include <pthread.h>
#include <stdint.h>
#include <time.h>

#define NS_PAR_MS 1000000LL
#define MS(x) ((int64_t)((x) * NS_PAR_MS))

/* temps_reel : demander SCHED_FIFO ; cpu : coeur d'epinglage, -1 pour aucun. */
void rt_configurer(int temps_reel, int cpu);

/* 1 si les threads tournent vraiment en SCHED_FIFO (root), 0 sinon. */
int rt_actif(void);
int rt_cpu(void);

/* Cree un thread SCHED_FIFO de priorite prio (1..99), epingle sur le coeur choisi.
 * Sans les droits, bascule une fois pour toutes en SCHED_OTHER et le signale. */
int rt_creer_thread(pthread_t *th, const char *nom, int prio, void *(*fn)(void *), void *arg);

/* Change la priorite SCHED_FIFO du thread appelant (bande IA, M6) ; sans effet hors SCHED_FIFO.
 * Renvoie 0, ou le code d'erreur de pthread_setschedprio. */
int rt_changer_priorite(int prio);

/* Attend la date absolue t_ns (CLOCK_MONOTONIC) ; reprend apres une interruption. */
void rt_attendre_jusqu_a(int64_t t_ns);

/* Temps CPU consomme par le thread appelant, en ns. */
int64_t rt_cpu_thread_ns(void);

/* Mutex a heritage de priorite. */
int rt_mutex_init(pthread_mutex_t *m);

struct timespec rt_timespec(int64_t ns);

#endif

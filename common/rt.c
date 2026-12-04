/*
 * rt.c - outils temps reel POSIX (voir rt.h).
 */
#include "rt.h"

#include <errno.h>
#include <sched.h>
#include <stdio.h>
#include <string.h>

#define PILE_THREAD (256 * 1024)   /* petite pile : tout est verrouille en memoire par mlockall */

static int g_temps_reel = 0;
static int g_cpu = -1;
static pthread_mutex_t g_verrou_config = PTHREAD_MUTEX_INITIALIZER;

void rt_configurer(int temps_reel, int cpu)
{
    g_temps_reel = temps_reel;
    g_cpu = cpu;
}

int rt_actif(void) { return g_temps_reel; }
int rt_cpu(void)   { return g_cpu; }

struct timespec rt_timespec(int64_t ns)
{
    struct timespec t = { .tv_sec = ns / 1000000000LL, .tv_nsec = ns % 1000000000LL };
    return t;
}

void rt_attendre_jusqu_a(int64_t t_ns)
{
    struct timespec t = rt_timespec(t_ns);
    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &t, NULL) == EINTR)
        ;   /* date absolue : reprendre l'attente ne decale pas l'echeance */
}

int rt_changer_priorite(int prio)
{
    if (!rt_actif())
        return 0;
    return pthread_setschedprio(pthread_self(), prio);
}

int64_t rt_cpu_thread_ns(void)
{
    struct timespec t;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
    return (int64_t)t.tv_sec * 1000000000LL + t.tv_nsec;
}

int rt_mutex_init(pthread_mutex_t *m)
{
    pthread_mutexattr_t a;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_setprotocol(&a, PTHREAD_PRIO_INHERIT);
    int rc = pthread_mutex_init(m, &a);
    pthread_mutexattr_destroy(&a);
    return rc;
}

static int creer(pthread_t *th, int prio, int fifo, void *(*fn)(void *), void *arg)
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, PILE_THREAD);
    if (fifo) {
        struct sched_param sp = { .sched_priority = prio };
        pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
        pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
        pthread_attr_setschedparam(&attr, &sp);
    }
    if (g_cpu >= 0) {
        cpu_set_t set;
        CPU_ZERO(&set);
        CPU_SET(g_cpu, &set);
        pthread_attr_setaffinity_np(&attr, sizeof set, &set);
    }
    int rc = pthread_create(th, &attr, fn, arg);
    pthread_attr_destroy(&attr);
    return rc;
}

int rt_creer_thread(pthread_t *th, const char *nom, int prio, void *(*fn)(void *), void *arg)
{
    pthread_mutex_lock(&g_verrou_config);
    int fifo = g_temps_reel;
    pthread_mutex_unlock(&g_verrou_config);

    int rc = creer(th, prio, fifo, fn, arg);
    if (rc == EPERM && fifo) {
        pthread_mutex_lock(&g_verrou_config);
        if (g_temps_reel) {
            g_temps_reel = 0;
            fprintf(stderr, "airport : SCHED_FIFO refuse (lancer en root) : "
                            "les threads tournent en SCHED_OTHER, mesures indicatives\n");
        }
        pthread_mutex_unlock(&g_verrou_config);
        rc = creer(th, prio, 0, fn, arg);
    }
    if (rc == 0 && nom)
        pthread_setname_np(*th, nom);
    return rc;
}

/*
 * rt_check.c - Etape E0 : verifie que la machine permet le temps reel POSIX.
 *
 * Tests effectues :
 *   1. Nombre de coeurs et limite RT du noyau (sched_rt_runtime_us)
 *   2. Verrouillage de la memoire (mlockall)
 *   3. Gigue d'une tache periodique de 1 ms, attente sur date absolue :
 *        a) ordonnancement normal (SCHED_OTHER)
 *        b) SCHED_FIFO priorite 80, epinglee sur un coeur (CPU 0 par defaut)
 *   4. Acceptation d'une tache SCHED_DEADLINE (runtime 2 ms, periode 10 ms)
 *
 * Compilation : make            Execution : sudo ./build/rt_check [-c CPU]
 */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#ifndef SCHED_DEADLINE
#define SCHED_DEADLINE 6
#endif

#define NSEC_PER_SEC 1000000000L
#define PERIOD_NS    1000000L   /* 1 ms */
#define ITERATIONS   2000       /* 2 s de mesure */

/* glibc 2.35 ne fournit pas sched_setattr : structure du noyau Linux. */
struct rt_sched_attr {
    uint32_t size;
    uint32_t sched_policy;
    uint64_t sched_flags;
    int32_t  sched_nice;
    uint32_t sched_priority;
    uint64_t sched_runtime;
    uint64_t sched_deadline;
    uint64_t sched_period;
};

static void ts_add_ns(struct timespec *t, long ns)
{
    t->tv_nsec += ns;
    while (t->tv_nsec >= NSEC_PER_SEC) {
        t->tv_nsec -= NSEC_PER_SEC;
        t->tv_sec++;
    }
}

static long ts_diff_ns(const struct timespec *a, const struct timespec *b)
{
    return (a->tv_sec - b->tv_sec) * NSEC_PER_SEC + (a->tv_nsec - b->tv_nsec);
}

/* ---------- Test 3 : gigue d'une tache periodique ---------- */

static int g_cpu = 0;   /* coeur choisi avec -c */

typedef struct {
    int    pin_cpu0;   /* 1 : epingler sur le coeur g_cpu */
    int    err;        /* code d'erreur eventuel */
    long   max_late_ns;
    double avg_late_ns;
    int    over_100us; /* reveils en retard de plus de 100 us */
} jitter_t;

static void *jitter_task(void *arg)
{
    jitter_t *j = arg;

    if (j->pin_cpu0) {
        cpu_set_t set;
        CPU_ZERO(&set);
        CPU_SET(g_cpu, &set);
        j->err = pthread_setaffinity_np(pthread_self(), sizeof set, &set);
        if (j->err)
            return NULL;
    }

    struct timespec next, now;
    clock_gettime(CLOCK_MONOTONIC, &next);
    long max_late = 0;
    double sum = 0.0;
    int over = 0;

    for (int i = 0; i < ITERATIONS; i++) {
        ts_add_ns(&next, PERIOD_NS);                 /* date absolue : pas de derive */
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);
        clock_gettime(CLOCK_MONOTONIC, &now);
        long late = ts_diff_ns(&now, &next);
        if (late > max_late) max_late = late;
        if (late > 100000) over++;
        sum += (double)late;
    }
    j->max_late_ns = max_late;
    j->avg_late_ns = sum / ITERATIONS;
    j->over_100us = over;
    return NULL;
}

/* Cree le thread avec la politique demandee ; renvoie le code de pthread_create. */
static int run_jitter(int policy, int prio, jitter_t *j)
{
    pthread_attr_t attr;
    pthread_t th;
    pthread_attr_init(&attr);
    if (policy != SCHED_OTHER) {
        struct sched_param sp = { .sched_priority = prio };
        pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
        pthread_attr_setschedpolicy(&attr, policy);
        pthread_attr_setschedparam(&attr, &sp);
    }
    int rc = pthread_create(&th, &attr, jitter_task, j);
    pthread_attr_destroy(&attr);
    if (rc == 0)
        pthread_join(th, NULL);
    return rc;
}

/* ---------- Test 4 : SCHED_DEADLINE ---------- */

typedef struct { int err; int periods; } dl_t;

static void *deadline_task(void *arg)
{
    dl_t *d = arg;
    struct rt_sched_attr a;
    memset(&a, 0, sizeof a);
    a.size           = sizeof a;
    a.sched_policy   = SCHED_DEADLINE;
    a.sched_runtime  = 2  * 1000 * 1000;   /* 2 ms de budget   */
    a.sched_deadline = 10 * 1000 * 1000;   /* echeance 10 ms   */
    a.sched_period   = 10 * 1000 * 1000;   /* periode 10 ms    */

    if (syscall(SYS_sched_setattr, 0, &a, 0) != 0) {
        d->err = errno;
        return NULL;
    }
    for (int i = 0; i < 20; i++) {     /* 20 periodes : sched_yield rend la main jusqu'a la suivante */
        sched_yield();
        d->periods++;
    }
    return NULL;
}

/* ---------- Programme principal ---------- */

static void print_jitter(const char *label, int rc, const jitter_t *j)
{
    if (rc != 0) {
        printf("  %-34s ECHEC : %s\n", label, strerror(rc));
        return;
    }
    if (j->err != 0) {
        printf("  %-34s ECHEC epinglage : %s\n", label, strerror(j->err));
        return;
    }
    printf("  %-34s retard moyen %7.1f us | max %8.1f us | > 100 us : %d / %d\n",
           label, j->avg_late_ns / 1000.0, j->max_late_ns / 1000.0, j->over_100us, ITERATIONS);
}

int main(int argc, char **argv)
{
    int fifo_ok = 0;
    int opt;
    while ((opt = getopt(argc, argv, "c:")) != -1) {
        if (opt == 'c') {
            g_cpu = atoi(optarg);
        } else {
            fprintf(stderr, "usage : %s [-c CPU]\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    printf("=== rt_check : environnement temps reel (etape E0) ===\n\n");

    printf("[1] Machine\n");
    printf("  Coeurs en ligne                    %ld\n", sysconf(_SC_NPROCESSORS_ONLN));
    FILE *f = fopen("/proc/sys/kernel/sched_rt_runtime_us", "r");
    if (f) {
        long v = 0;
        if (fscanf(f, "%ld", &v) == 1)
            printf("  sched_rt_runtime_us                %ld (limite des taches RT par seconde)\n", v);
        fclose(f);
    }
    printf("  Utilisateur effectif               uid %d%s\n\n", (int)geteuid(),
           geteuid() == 0 ? " (root)" : " (non root : SCHED_FIFO sera refuse)");

    printf("[2] Memoire\n");
    if (mlockall(MCL_CURRENT | MCL_FUTURE) == 0)
        printf("  mlockall                           OK (pas de defaut de page pendant les mesures)\n\n");
    else
        printf("  mlockall                           ECHEC : %s\n\n", strerror(errno));

    printf("[3] Gigue d'une tache periodique de 1 ms sur %d periodes\n", ITERATIONS);
    jitter_t j1 = { .pin_cpu0 = 0 };
    int rc1 = run_jitter(SCHED_OTHER, 0, &j1);
    print_jitter("SCHED_OTHER (normal)", rc1, &j1);

    jitter_t j2 = { .pin_cpu0 = 1 };
    int rc2 = run_jitter(SCHED_FIFO, 80, &j2);
    char label[64];
    snprintf(label, sizeof label, "SCHED_FIFO prio 80, CPU %d", g_cpu);
    print_jitter(label, rc2, &j2);
    fifo_ok = (rc2 == 0 && j2.err == 0);
    printf("\n");

    printf("[4] SCHED_DEADLINE (runtime 2 ms, echeance 10 ms, periode 10 ms)\n");
    dl_t d = { 0, 0 };
    pthread_t th;
    if (pthread_create(&th, NULL, deadline_task, &d) == 0)
        pthread_join(th, NULL);
    if (d.err)
        printf("  Acceptee                           NON : %s\n\n", strerror(d.err));
    else
        printf("  Acceptee                           OUI (%d periodes executees) : EDF reel possible au M5\n\n", d.periods);

    printf("=== Bilan ===\n");
    printf("  SCHED_FIFO + epinglage   %s\n", fifo_ok ? "OK" : "NON DISPONIBLE");
    printf("  SCHED_DEADLINE           %s\n", d.err ? "NON DISPONIBLE (EDF en simulation au M5)" : "OK");
    return fifo_ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

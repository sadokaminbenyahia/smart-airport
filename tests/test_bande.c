/*
 * test_bande.c - M6 : la bande IA reordonne-t-elle vraiment l'acces a une ressource ?
 *
 * Trois threads SCHED_FIFO epingles sur un coeur s'endorment, dans cet ordre, sur le meme
 * semaphore (sem_clockwait, comme l'attente d'un bus dans le noeud D) :
 *     TU702 (risque 0,17), TU703 (0,74), TU701 (0,84).
 * Le thread principal, plus prioritaire, rend ensuite trois jetons un par un (sem_post),
 * comme T2 quand un bus se libere. On note l'ordre de reveil.
 *
 *   ordre fixe  : les trois a la priorite 40 -> attendu TU702, TU703, TU701 (premier arrive)
 *   ordre guide : priorites 33, 44, 46       -> attendu TU701, TU703, TU702 (risque decroissant)
 *
 * Le noyau range les attentes d'un futex par priorite (puis dans l'ordre d'arrivee a
 * priorite egale) : c'est ce que le test verifie, sur ESSAIS repetitions.
 * Usage : sudo build/test_bande [--cpu 0] [--essais 200]
 */
#include "bandes.h"
#include "horloge.h"
#include "rt.h"

#include <errno.h>
#include <getopt.h>
#include <math.h>
#include <sched.h>
#include <semaphore.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 3

typedef struct {
    const char *vol;
    double      risque;
    int         prio;
    int         rang;
} attente_t;

static sem_t      jetons;
static atomic_int compteur;

static void *attendre(void *arg)
{
    attente_t *a = arg;
    struct timespec ts = rt_timespec(mono_ns() + MS(5000));
    int rc;
    while ((rc = sem_clockwait(&jetons, CLOCK_MONOTONIC, &ts)) != 0 && errno == EINTR)
        ;
    a->rang = rc == 0 ? atomic_fetch_add(&compteur, 1) + 1 : -1;
    return NULL;
}

static void dormir_ms(double ms)
{
    rt_attendre_jusqu_a(mono_ns() + MS(ms));
}

/* Un essai ; ordre[i] recoit l'indice du i-eme thread reveille. 0 si tout s'est bien passe. */
static int essai(attente_t *a, int ordre[N])
{
    pthread_t th[N];
    atomic_store(&compteur, 0);
    sem_init(&jetons, 0, 0);
    for (int i = 0; i < N; i++) {
        a[i].rang = 0;
        if (rt_creer_thread(&th[i], a[i].vol, a[i].prio, attendre, &a[i]) != 0)
            return -1;
        dormir_ms(1);                       /* le thread s'endort avant le suivant */
    }
    for (int i = 0; i < N; i++) {
        sem_post(&jetons);
        dormir_ms(1);                       /* le thread reveille note son rang */
    }
    for (int i = 0; i < N; i++)
        pthread_join(th[i], NULL);
    sem_destroy(&jetons);
    for (int i = 0; i < N; i++) {
        if (a[i].rang < 1 || a[i].rang > N)
            return -1;
        ordre[a[i].rang - 1] = i;
    }
    return 0;
}

static int serie(const char *titre, attente_t *a, const int attendu[N], int essais)
{
    int conformes = 0, erreurs = 0, ordre[N];
    char vu[64] = "";
    for (int k = 0; k < essais; k++) {
        if (essai(a, ordre) != 0) {
            erreurs++;
            continue;
        }
        int ok = memcmp(ordre, attendu, sizeof ordre) == 0;
        conformes += ok;
        if (!ok && !vu[0])
            snprintf(vu, sizeof vu, "%s, %s, %s", a[ordre[0]].vol, a[ordre[1]].vol, a[ordre[2]].vol);
    }
    printf("| %s | %d, %d, %d | %s, %s, %s | %d / %d | %s |\n", titre, a[0].prio, a[1].prio,
           a[2].prio, a[attendu[0]].vol, a[attendu[1]].vol, a[attendu[2]].vol, conformes, essais,
           erreurs ? "erreurs de creation" : (vu[0] ? vu : "—"));
    return conformes == essais ? 0 : 1;
}

int main(int argc, char **argv)
{
    int cpu = 0, essais = 200;
    static const struct option options[] = {
        { "cpu", required_argument, NULL, 'c' }, { "essais", required_argument, NULL, 'e' },
        { NULL, 0, NULL, 0 }
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "", options, NULL)) != -1) {
        if (opt == 'c')
            cpu = atoi(optarg);
        else if (opt == 'e')
            essais = atoi(optarg);
        else
            return EXIT_FAILURE;
    }

    /* Le thread principal : SCHED_FIFO 60, au-dessus de la bande IA, sur le meme coeur. */
    rt_configurer(1, cpu);
    struct sched_param sp = { .sched_priority = 60 };
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(cpu, &set);
    if (pthread_setaffinity_np(pthread_self(), sizeof set, &set) != 0 ||
        pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp) != 0) {
        fprintf(stderr, "test_bande : SCHED_FIFO refuse (lancer en root)\n");
        return EXIT_FAILURE;
    }

    printf("### Correspondance risque -> priorite (common/bandes.h)\n\n");
    printf("| Risque | Ordre fixe | Ordre guidé |\n|---|---|---|\n");
    const double risques[] = { 0.84, 0.74, 0.17, 0.0, 1.0, -1.0 };
    for (size_t i = 0; i < sizeof risques / sizeof risques[0]; i++) {
        char r[16];
        if (risques[i] < 0)
            snprintf(r, sizeof r, "inconnu (repli)");
        else
            snprintf(r, sizeof r, "%.2f", risques[i]);
        printf("| %s | %d | %d |\n", r, bande_ia_priorite(risques[i], BANDE_FIXE),
               bande_ia_priorite(risques[i], BANDE_GUIDEE));
    }
    printf("\nBornage d'une priorite recue : 99 -> %d, 70 -> %d, -5 -> %d, NaN -> %d "
           "(jamais hors de %d..%d).\n\n", bande_ia_borner(99), bande_ia_borner(70),
           bande_ia_borner(-5), bande_ia_borner(NAN), BANDE_IA_MIN, BANDE_IA_MAX);

    printf("### Ordre de reveil sur un semaphore (%d essais, coeur %d)\n\n", essais, cpu);
    printf("Ordre d'endormissement : TU702, TU703, TU701 (le plus a risque arrive en dernier).\n\n");
    printf("| Bande | Priorités | Ordre attendu | Essais conformes | Autre ordre observé |\n");
    printf("|---|---|---|---|---|\n");

    attente_t a[N] = { { "TU702", 0.17, 0, 0 }, { "TU703", 0.74, 0, 0 }, { "TU701", 0.84, 0, 0 } };
    int echecs = 0;
    for (int i = 0; i < N; i++)
        a[i].prio = bande_ia_priorite(a[i].risque, BANDE_FIXE);
    const int fifo[N] = { 0, 1, 2 };
    echecs += serie("fixe", a, fifo, essais);
    for (int i = 0; i < N; i++)
        a[i].prio = bande_ia_priorite(a[i].risque, BANDE_GUIDEE);
    const int risque[N] = { 2, 1, 0 };
    echecs += serie("guidée par le risque", a, risque, essais);
    printf("\n%s\n", echecs ? "ECHEC : un ordre de reveil differe de l'attendu."
                            : "Les deux ordres sont respectes a chaque essai.");
    return echecs ? EXIT_FAILURE : EXIT_SUCCESS;
}

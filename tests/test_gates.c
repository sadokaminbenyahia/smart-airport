/*
 * test_gates.c - M4 : concurrence sur les portes et sur les bus.
 *
 *   [1] Course de l'enonce : G15 et G18 libres (G12 HS), TU701 et TU702 demandent une porte
 *       au meme instant (barriere), 1 000 repetitions, sans verrou puis avec moniteur.
 *   [2] Semaphore des portes libres : attente bornee, liberation pendant l'attente, refus.
 *   [3] Stress : 4 threads reservent et rendent, un 5e met des portes HS et les repare ;
 *       a chaque instant une porte n'a qu'un detenteur, et au repos l'invariant tient.
 *   [4] Bus : semaphore initialise a 5, 8 groupes simultanes, jamais plus de 5 servis.
 *
 * Usage : ./build/test_gates [--rapport results/m4.md] [--donnees scenarios/aeroport]
 */
#include "config.h"
#include "gates.h"
#include "rt.h"

#include <errno.h>
#include <getopt.h>
#include <pthread.h>
#include <sched.h>
#include <semaphore.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define REPETITIONS 1000
#define PAUSE_US    200

static int echecs = 0;
static FILE *rapport = NULL;

#define VERIFIER(cond)                                                    \
    do {                                                                  \
        if (!(cond)) {                                                    \
            printf("  ECHEC ligne %d : %s\n", __LINE__, #cond);           \
            echecs++;                                                     \
        }                                                                 \
    } while (0)

static void r(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void r(const char *fmt, ...)
{
    va_list ap;
    if (rapport) {
        va_start(ap, fmt);
        vfprintf(rapport, fmt, ap);
        va_end(ap);
    }
}

static void dormir_ms(double ms)
{
    rt_attendre_jusqu_a(mono_ns() + (int64_t)(ms * 1e6));
}

/* ------------------------------------------------------------------ */
/* [1] Course de l'enonce                                              */
/* ------------------------------------------------------------------ */

typedef struct {
    const char        *vol, *depart;
    pthread_barrier_t *barriere;
    char               porte[8];
    int                rc;
} demande_t;

static void *demandeur(void *arg)
{
    demande_t *d = arg;
    pthread_barrier_wait(d->barriere);         /* les deux threads partent ensemble */
    d->rc = gates_reserver(d->vol, 1, 50, d->depart, d->porte, sizeof d->porte);
    return NULL;
}

typedef struct {
    int doubles, tu701_g15, tu702_g15, incoherents;
    char exemple[160];
} course_t;

static course_t course(gates_mode_t mode, int pause)
{
    course_t c = { 0 };
    gates_mode(mode, pause);
    for (int i = 0; i < REPETITIONS; i++) {
        gates_definir("G12:hs,G15:libre,G18:libre");
        pthread_barrier_t b;
        pthread_barrier_init(&b, NULL, 2);
        demande_t d1 = { "TU701", "G22", &b, "", -1 }, d2 = { "TU702", "G24", &b, "", -1 };
        pthread_t t1, t2;
        pthread_create(&t1, NULL, demandeur, &d1);
        pthread_create(&t2, NULL, demandeur, &d2);
        pthread_join(t1, NULL);
        pthread_join(t2, NULL);
        pthread_barrier_destroy(&b);

        char etat[96];
        gates_etat(etat, sizeof etat);
        if (d1.rc == 0 && d2.rc == 0 && strcmp(d1.porte, d2.porte) == 0) {
            c.doubles++;
            if (c.exemple[0] == '\0')
                snprintf(c.exemple, sizeof c.exemple, "TU701 -> %s, TU702 -> %s ; etat reel : %s",
                         d1.porte, d2.porte, etat);
        }
        if (strstr(etat, "TU701") == NULL || strstr(etat, "TU702") == NULL)
            c.incoherents++;                   /* un vol croit avoir une porte qui ne l'a pas */
        if (d1.rc == 0 && strcmp(d1.porte, "G15") == 0)
            c.tu701_g15++;
        if (d2.rc == 0 && strcmp(d2.porte, "G15") == 0)
            c.tu702_g15++;
    }
    gates_mode(GATES_MONITEUR, 0);
    return c;
}

static void test_course(void)
{
    printf("[1] Course de l'enonce : TU701 et TU702 demandent une porte en meme temps (%d fois)\n",
           REPETITIONS);
    course_t sans_pause = course(GATES_SANS_VERROU, 0);
    course_t avec_pause = course(GATES_SANS_VERROU, PAUSE_US);
    course_t moniteur = course(GATES_MONITEUR, 0);

    printf("  sans verrou, sans pause      : %4d doubles attributions\n", sans_pause.doubles);
    printf("  sans verrou, pause %d us    : %4d doubles attributions\n", PAUSE_US, avec_pause.doubles);
    printf("  moniteur                     : %4d doubles attributions\n", moniteur.doubles);
    if (avec_pause.exemple[0])
        printf("  exemple sans verrou : %s\n", avec_pause.exemple);

    VERIFIER(avec_pause.doubles > REPETITIONS / 2);   /* la course est reproductible */
    VERIFIER(moniteur.doubles == 0);
    VERIFIER(moniteur.incoherents == 0);
    VERIFIER(moniteur.tu701_g15 + moniteur.tu702_g15 == REPETITIONS);  /* G15 a exactement un vol */

    r("## 1. Double réservation d'une porte\n\n");
    r("G12 hors service, G15 et G18 libres. TU701 (départ G22) et TU702 (départ G24) préfèrent tous "
      "deux G15, la porte libre la plus proche de leur départ. Deux threads partent au même instant "
      "(barrière POSIX) ; %d répétitions par ligne.\n\n", REPETITIONS);
    r("| Mode | Doubles attributions | État final incohérent | G15 pour TU701 / TU702 |\n");
    r("|---|---|---|---|\n");
    r("| Sans verrou, sans pause | %d / %d | %d | %d / %d |\n", sans_pause.doubles, REPETITIONS,
      sans_pause.incoherents, sans_pause.tu701_g15, sans_pause.tu702_g15);
    r("| Sans verrou, pause de %d µs entre lecture et écriture | %d / %d | %d | %d / %d |\n", PAUSE_US,
      avec_pause.doubles, REPETITIONS, avec_pause.incoherents, avec_pause.tu701_g15, avec_pause.tu702_g15);
    r("| **Moniteur** (sémaphore des portes libres + mutex) | **%d / %d** | %d | %d / %d |\n\n",
      moniteur.doubles, REPETITIONS, moniteur.incoherents, moniteur.tu701_g15, moniteur.tu702_g15);
    if (avec_pause.exemple[0])
        r("Exemple sans verrou : %s. Les deux vols croient avoir G15, mais l'état n'en garde qu'un : "
          "l'autre groupe sera envoyé vers une porte occupée.\n\n", avec_pause.exemple);
    r("Avec le moniteur, chaque répétition donne G15 à l'un et G18 à l'autre ; l'ordre dépend de "
      "celui qui prend le mutex le premier.\n\n");
}

/* ------------------------------------------------------------------ */
/* [2] Semaphore des portes libres : attente bornee                    */
/* ------------------------------------------------------------------ */

typedef struct {
    const char *vol;
    int         prioritaire, delai_ms, rc;
    char        porte[8];
    double      attente_ms;
} attente_t;

static void *demandeur_attente(void *arg)
{
    attente_t *a = arg;
    int64_t t0 = mono_ns();
    a->rc = gates_reserver(a->vol, a->prioritaire, a->delai_ms, "G22", a->porte, sizeof a->porte);
    a->attente_ms = (double)(mono_ns() - t0) / 1e6;
    return NULL;
}

static void test_attente(void)
{
    printf("[2] Semaphore des portes libres : attente bornee\n");
    char porte[8], why[96];
    gates_definir("G15:libre");
    VERIFIER(gates_reserver("TU701", 1, 0, "G22", porte, sizeof porte) == 0 && strcmp(porte, "G15") == 0);

    attente_t b = { "TU702", 1, 300, -1, "", 0 };       /* attend qu'une porte se libere */
    pthread_t t;
    pthread_create(&t, NULL, demandeur_attente, &b);
    dormir_ms(50);
    gates_liberer("G15");                               /* TU701 part : V */
    pthread_join(t, NULL);
    printf("  TU702 prioritaire, delai 300 ms, G15 liberee a 50 ms : %s apres %.1f ms\n",
           b.rc == 0 ? b.porte : "refus", b.attente_ms);
    VERIFIER(b.rc == 0 && strcmp(b.porte, "G15") == 0 && b.attente_ms >= 45 && b.attente_ms < 150);

    attente_t c = { "TU703", 0, 300, -1, "", 0 };       /* non prioritaire : n'attend pas */
    demandeur_attente(&c);
    printf("  TU703 non prioritaire, aucune porte : %s apres %.3f ms\n", c.rc == 0 ? c.porte : "refus",
           c.attente_ms);
    VERIFIER(c.rc == -1 && c.attente_ms < 5);

    attente_t d = { "TU703", 1, 100, -1, "", 0 };       /* prioritaire : attend puis abandonne */
    demandeur_attente(&d);
    printf("  TU703 prioritaire, delai 100 ms, aucune porte : %s apres %.1f ms\n",
           d.rc == 0 ? d.porte : "refus", d.attente_ms);
    VERIFIER(d.rc == -1 && d.attente_ms >= 99 && d.attente_ms < 150);
    VERIFIER(gates_verifier(why, sizeof why) == 0);

    r("## 2. Sémaphore des portes libres : attente bornée\n\n");
    r("Une seule porte, G15, déjà prise par TU701.\n\n");
    r("| Demande | Ce qui se passe | Résultat | Attente |\n|---|---|---|---|\n");
    r("| TU702 prioritaire, délai 300 ms | G15 libérée 50 ms plus tard (V) | %s | %.1f ms |\n",
      b.rc == 0 ? b.porte : "refus", b.attente_ms);
    r("| TU703 non prioritaire | aucune porte libre, pas d'attente (sem_trywait) | %s | %.3f ms |\n",
      c.rc == 0 ? c.porte : "refus", c.attente_ms);
    r("| TU703 prioritaire, délai 100 ms | aucune porte ne se libère (sem_clockwait expire) | %s | %.1f ms |\n\n",
      d.rc == 0 ? d.porte : "refus", d.attente_ms);
    r("Un thread du pool T4 ne reste donc jamais bloqué plus longtemps que son délai : la "
      "deadline de T4 (100 ms) reste tenable.\n\n");
}

/* ------------------------------------------------------------------ */
/* [3] Stress : reservations, liberations, portes HS                   */
/* ------------------------------------------------------------------ */

#define STRESS_THREADS 4
#define STRESS_TOURS   3000
static const char *const NOMS[] = { "G12", "G15", "G18" };
static atomic_int detenteur[3];               /* 0 : personne, sinon numero du thread */
static atomic_int stress_doubles, stress_refus, stress_ok, stress_perdues;
static atomic_int stress_fin;

static int indice(const char *porte)
{
    for (int i = 0; i < 3; i++)
        if (strcmp(NOMS[i], porte) == 0)
            return i;
    return -1;
}

static void *stress_reserveur(void *arg)
{
    long id = (long)arg;
    char vol[8], porte[8];
    snprintf(vol, sizeof vol, "V%ld", id);
    for (int i = 0; i < STRESS_TOURS; i++) {
        if (gates_reserver(vol, 1, 5, "G22", porte, sizeof porte) != 0) {
            atomic_fetch_add(&stress_refus, 1);
            continue;
        }
        atomic_fetch_add(&stress_ok, 1);
        int g = indice(porte), libre = 0;
        if (!atomic_compare_exchange_strong(&detenteur[g], &libre, (int)id))
            atomic_fetch_add(&stress_doubles, 1);  /* quelqu'un la tenait deja */
        sched_yield();
        int moi = (int)id;
        atomic_compare_exchange_strong(&detenteur[g], &moi, 0);
        gates_liberer(porte);                      /* rend la porte (ou la repare si HS entre-temps) */
    }
    return NULL;
}

static void *stress_pannes(void *arg)
{
    (void)arg;
    unsigned graine = 12345;
    while (!atomic_load(&stress_fin)) {
        char vol[8];
        const char *p = NOMS[rand_r(&graine) % 3];
        int rc = gates_hors_service(p, vol, sizeof vol);
        if (rc == 1)
            atomic_fetch_add(&stress_perdues, 1);  /* le detenteur la rendra (reparation) */
        sched_yield();
        if (rc == 0)
            gates_liberer(p);                      /* elle etait libre : reparation immediate */
    }
    return NULL;
}

static void test_stress(void)
{
    printf("[3] Stress : %d threads x %d reservations, pannes aleatoires en parallele\n",
           STRESS_THREADS, STRESS_TOURS);
    gates_definir("G12:libre,G15:libre,G18:libre");
    pthread_t t[STRESS_THREADS], panne;
    atomic_store(&stress_fin, 0);
    pthread_create(&panne, NULL, stress_pannes, NULL);
    for (long i = 0; i < STRESS_THREADS; i++)
        pthread_create(&t[i], NULL, stress_reserveur, (void *)(i + 1));
    for (int i = 0; i < STRESS_THREADS; i++)
        pthread_join(t[i], NULL);
    atomic_store(&stress_fin, 1);
    pthread_join(panne, NULL);

    char why[96];
    int inv = gates_verifier(why, sizeof why);
    printf("  %d reservations, %d refus (delai 5 ms), %d portes perdues par panne, %d doubles ; "
           "invariant au repos : %s\n", stress_ok, stress_refus, stress_perdues, stress_doubles, why);
    VERIFIER(stress_doubles == 0);
    VERIFIER(inv == 0);

    r("## 3. Stress avec pannes\n\n");
    r("%d threads réservent puis rendent une porte %d fois chacun (G12, G15, G18), pendant qu'un "
      "cinquième met des portes hors service et les répare au hasard. Chaque réservation réussie "
      "est enregistrée dans un compteur atomique de détenteur.\n\n", STRESS_THREADS, STRESS_TOURS);
    r("| Réservations | Refus après 5 ms | Portes perdues par panne | Deux détenteurs à la fois | Invariant au repos |\n");
    r("|---|---|---|---|---|\n");
    r("| %d | %d | %d | **%d** | %s |\n\n", stress_ok, stress_refus, stress_perdues, stress_doubles,
      inv == 0 ? "sémaphore = portes libres, dette nulle" : why);
}

/* ------------------------------------------------------------------ */
/* [4] Bus : semaphore compteur de 5                                   */
/* ------------------------------------------------------------------ */

#define GROUPES 8
#define TOURS_BUS 100
static sem_t      bus;
static atomic_int en_cours, max_en_cours;
static int        avec_semaphore;

static void *groupe(void *arg)
{
    (void)arg;
    for (int i = 0; i < TOURS_BUS; i++) {
        if (avec_semaphore)
            while (sem_wait(&bus) != 0 && errno == EINTR)
                ;                                  /* P, repris si interrompu par un signal */
        int n = atomic_fetch_add(&en_cours, 1) + 1;
        int m = atomic_load(&max_en_cours);
        while (n > m && !atomic_compare_exchange_weak(&max_en_cours, &m, n))
            ;
        dormir_ms(0.5);                            /* transfert du groupe */
        atomic_fetch_sub(&en_cours, 1);
        if (avec_semaphore)
            sem_post(&bus);                        /* V */
    }
    return NULL;
}

static int essai_bus(int semaphore)
{
    avec_semaphore = semaphore;
    atomic_store(&en_cours, 0);
    atomic_store(&max_en_cours, 0);
    sem_init(&bus, 0, 5);
    pthread_t t[GROUPES];
    for (int i = 0; i < GROUPES; i++)
        pthread_create(&t[i], NULL, groupe, NULL);
    for (int i = 0; i < GROUPES; i++)
        pthread_join(t[i], NULL);
    int v;
    sem_getvalue(&bus, &v);
    sem_destroy(&bus);
    if (semaphore)
        VERIFIER(v == 5);                          /* tous les bus sont rendus */
    return atomic_load(&max_en_cours);
}

static void test_bus(void)
{
    printf("[4] Bus : %d groupes simultanes, %d transferts chacun\n", GROUPES, TOURS_BUS);
    int sans = essai_bus(0), avec = essai_bus(1);
    printf("  sans semaphore : jusqu'a %d groupes a la fois ; sem_init(&bus, 0, 5) : jusqu'a %d\n",
           sans, avec);
    VERIFIER(avec <= 5);
    VERIFIER(avec == 5);
    VERIFIER(sans > 5);

    r("## 4. Bus : sémaphore compteur\n\n");
    r("%d groupes demandent un bus en même temps, %d transferts chacun ; un transfert dure 0,5 ms.\n\n",
      GROUPES, TOURS_BUS);
    r("| Version | Groupes transportés en même temps, au maximum |\n|---|---|\n");
    r("| Sans sémaphore | %d |\n", sans);
    r("| `sem_init(&bus, 0, 5)`, P avant, V après | **%d** |\n\n", avec);
}

int main(int argc, char **argv)
{
    const char *chemin = NULL, *donnees = "scenarios/aeroport";
    static const struct option options[] = {
        { "rapport", required_argument, NULL, 'r' },
        { "donnees", required_argument, NULL, 'd' },
        { NULL, 0, NULL, 0 }
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "", options, NULL)) != -1) {
        if (opt == 'r') chemin = optarg;
        else if (opt == 'd') donnees = optarg;
        else return 2;
    }
    if (config_charger(donnees) != 0)
        return 2;
    if (chemin && !(rapport = fopen(chemin, "w"))) {
        perror(chemin);
        return 2;
    }
    r("# Mesures du M4 : sémaphores et moniteur\n\n");
    r("Produit par `tests/test_gates.c` (`make m4`). Threads SCHED_OTHER, machine à plusieurs cœurs : "
      "les deux demandeurs s'exécutent vraiment en parallèle.\n\n");

    test_course();
    test_attente();
    test_stress();
    test_bus();

    printf("\n%s (%d echec(s))\n", echecs ? "TESTS EN ECHEC" : "TOUS LES TESTS PASSENT", echecs);
    if (rapport)
        fclose(rapport);
    return echecs ? 1 : 0;
}

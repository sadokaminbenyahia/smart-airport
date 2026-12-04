/*
 * sched.c - banc d'ordonnancement du M5 : taches periodiques synthetiques sur un seul coeur.
 *
 * Chaque tache est un thread epingle sur le CPU choisi. Le job k est active a la date
 * absolue t0 + k.T (clock_nanosleep TIMER_ABSTIME), puis execute exactement C : la boucle
 * relit CLOCK_MONOTONIC sans cesse et additionne les intervalles de moins de 15 us entre
 * deux lectures (le thread tournait). Un trou plus long signifie que le thread a ete
 * preempte (par une tache plus prioritaire, ou par l'hyperviseur) : il ne compte pas, et
 * il separe deux segments d'execution du chronogramme. La boucle s'arrete donc sur
 * l'horloge, pas sur un nombre d'iterations. Le temps CPU du thread
 * (CLOCK_THREAD_CPUTIME_ID) est aussi releve, pour comparaison.
 *
 * Politiques :
 *   rm, dm : SCHED_FIFO, priorites fixes par periode (RM) ou par echeance (DM) ;
 *   edf    : SCHED_FIFO a priorites dynamiques. Chaque tache porte l'echeance absolue de
 *            son job courant, ou du prochain si elle dort ; les priorites suivent l'ordre
 *            de ces echeances (la plus proche = 80, puis 79...). Une echeance ne change
 *            qu'a la fin d'un job : c'est le seul moment ou l'on reclasse. Une tache qui
 *            se reveille a donc deja la bonne priorite et preempte si son echeance est
 *            plus proche, sans etape d'inscription. SCHED_DEADLINE ne peut pas etre
 *            epingle sur un coeur sans partition cpuset (voir le rapport).
 *
 * Fin de l'essai a t0 + duree : un job non termine a ce moment est une echeance manquee.
 *
 * --eveil : un thread SCHED_FIFO de priorite 1 tourne sur le meme coeur quand aucune tache
 * n'a de travail. Le coeur virtuel ne s'endort jamais (comme idle=poll, mais pour ce coeur
 * seulement) : sous WSL2, le reveil d'un coeur endormi coute jusqu'a plusieurs ms. Ce thread
 * doit etre temps reel : une tache SCHED_OTHER ou SCHED_IDLE prete a tourner declenche le
 * "fair server" du noyau (6.12 et plus), qui lui reserve 50 ms par seconde en arretant les
 * taches temps reel, ce qui fausserait les essais en surcharge.
 *
 * Usage : sched --taches "t1:5:20:20,t2:10:50:50" --politique rm|dm|edf [--duree 2000]
 *               [--cpu 0] [--jobs jobs.csv] [--segments segments.csv]
 */
#include "rt.h"

#include <errno.h>
#include <getopt.h>
#include <sched.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define TACHES_MAX   16
#define JOBS_MAX     8192
#define SEGMENTS_MAX 200000
#define PRIO_HAUTE   80
#define TROU_NS      15000

typedef enum { POL_RM, POL_DM, POL_EDF } politique_t;

typedef struct {
    int64_t lib, debut, fin;       /* fin < 0 : non termine */
    int64_t cpu;                   /* temps CPU du thread pendant le job */
} job_t;

typedef struct {
    char      nom[16];
    int       indice;
    int64_t   C, T, D;             /* ns */
    int       prio;
    pthread_t th;
    job_t    *jobs;
    int       nb_jobs;
} banc_t;

typedef struct {
    int     tache;
    int64_t debut, fin;
} segment_t;

static banc_t       taches[TACHES_MAX];
static int          nb_taches;
static politique_t  politique;
static int64_t      t0, t_fin;
static segment_t   *segments;
static atomic_int   nb_segments;
static atomic_long  segments_perdus;
static int          g_cpu;

/* ---------- EDF par priorites dynamiques ---------- */

static pthread_mutex_t edf_verrou;
static int64_t         edf_echeance[TACHES_MAX];    /* job courant, ou prochain job */
static int             edf_prio[TACHES_MAX];
static atomic_long     edf_changements;

/* Classe toutes les taches par echeance ; appele sous edf_verrou (ou avant le depart). */
static void edf_reclasser(int appliquer)
{
    int ordre[TACHES_MAX], n = 0;
    for (int i = 0; i < nb_taches; i++)
        ordre[n++] = i;
    for (int a = 1; a < n; a++)                     /* tri par insertion : echeance, puis rang */
        for (int b = a; b > 0; b--) {
            int x = ordre[b - 1], y = ordre[b];
            if (edf_echeance[x] < edf_echeance[y] || (edf_echeance[x] == edf_echeance[y] && x < y))
                break;
            ordre[b - 1] = y;
            ordre[b] = x;
        }
    for (int r = 0; r < n; r++) {
        int i = ordre[r], p = PRIO_HAUTE - r;
        if (edf_prio[i] != p) {
            if (appliquer) {
                pthread_setschedprio(taches[i].th, p);
                atomic_fetch_add(&edf_changements, 1);
            }
            edf_prio[i] = p;
        }
    }
}

/* Fin d'un job : la tache prend l'echeance de son job suivant, puis on reclasse. */
static void edf_job_suivant(int i, int64_t echeance_suivante)
{
    pthread_mutex_lock(&edf_verrou);
    edf_echeance[i] = echeance_suivante;
    edf_reclasser(1);
    pthread_mutex_unlock(&edf_verrou);
}

/* ---------- travail calibre et segments ---------- */

static void noter_segment(int tache, int64_t debut, int64_t fin)
{
    if (!segments || fin <= debut)
        return;
    int k = atomic_fetch_add(&nb_segments, 1);
    if (k >= SEGMENTS_MAX) {
        atomic_fetch_add(&segments_perdus, 1);
        return;
    }
    segments[k] = (segment_t){ tache, debut, fin };
}

/* Execute duree ns. 0 : fait ; -1 : fin de l'essai atteinte avant. */
static int travailler(int tache, int64_t duree)
{
    int64_t prec = mono_ns(), debut_seg = prec, actif = 0;
    for (;;) {
        int64_t t = mono_ns();
        if (t - prec > TROU_NS) {                 /* le thread a ete preempte entre-temps */
            noter_segment(tache, debut_seg, prec);
            debut_seg = t;
        } else {
            actif += t - prec;
        }
        prec = t;
        if (t >= t_fin) {
            noter_segment(tache, debut_seg, t);
            return -1;
        }
        if (actif >= duree)
            break;
    }
    noter_segment(tache, debut_seg, prec);
    return 0;
}

static void *executer(void *arg)
{
    banc_t *b = arg;
    for (int k = 0; k < JOBS_MAX; k++) {
        int64_t lib = t0 + (int64_t)k * b->T;
        if (lib >= t_fin)
            break;
        rt_attendre_jusqu_a(lib);                 /* immediat si le job precedent a deborde */
        job_t *j = &b->jobs[b->nb_jobs++];
        j->lib = lib;
        j->debut = mono_ns();
        j->fin = -1;
        if (j->debut >= t_fin)
            continue;                             /* job jamais servi : echeance manquee */
        int64_t cpu0 = rt_cpu_thread_ns();
        if (travailler(b->indice, b->C) == 0)
            j->fin = mono_ns();
        j->cpu = rt_cpu_thread_ns() - cpu0;
        if (politique == POL_EDF)
            edf_job_suivant(b->indice, lib + b->T + b->D);
    }
    return NULL;
}

/* Garde le coeur eveille entre les jobs (option --eveil). */
static void *veilleur(void *arg)
{
    (void)arg;
    while (mono_ns() < t_fin)
        ;
    return NULL;
}

static int lancer_veilleur(pthread_t *th)
{
    pthread_attr_t a;
    pthread_attr_init(&a);
    cpu_set_t c;
    CPU_ZERO(&c);
    CPU_SET(g_cpu, &c);
    pthread_attr_setaffinity_np(&a, sizeof c, &c);
    pthread_attr_setinheritsched(&a, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&a, SCHED_FIFO);
    struct sched_param sp = { .sched_priority = 1 };
    pthread_attr_setschedparam(&a, &sp);
    int rc = pthread_create(th, &a, veilleur, NULL);
    pthread_attr_destroy(&a);
    return rc;
}

/* ---------- configuration et sorties ---------- */

static int lire_taches(const char *spec)
{
    char copie[1024];
    if (strlen(spec) >= sizeof copie)
        return -1;
    memcpy(copie, spec, strlen(spec) + 1);
    for (char *tok = strtok(copie, ","); tok; tok = strtok(NULL, ",")) {
        if (nb_taches >= TACHES_MAX)
            return -1;
        banc_t *b = &taches[nb_taches];
        double c, t, d;
        char nom[16];
        if (sscanf(tok, "%15[^:]:%lf:%lf:%lf", nom, &c, &t, &d) != 4 || c <= 0 || t <= 0 || d <= 0)
            return -1;
        snprintf(b->nom, sizeof b->nom, "%s", nom);
        b->indice = nb_taches++;
        b->C = (int64_t)(c * 1e6);
        b->T = (int64_t)(t * 1e6);
        b->D = (int64_t)(d * 1e6);
        b->jobs = calloc(JOBS_MAX, sizeof(job_t));
        if (!b->jobs)
            return -1;
    }
    return nb_taches > 0 ? 0 : -1;
}

/* Priorites fixes : rang par periode (RM) ou par echeance (DM), a egalite l'ordre donne. */
static void fixer_priorites(void)
{
    for (int i = 0; i < nb_taches; i++) {
        int rang = 0;
        for (int j = 0; j < nb_taches; j++) {
            int64_t a = politique == POL_RM ? taches[j].T : taches[j].D;
            int64_t b = politique == POL_RM ? taches[i].T : taches[i].D;
            if (a < b || (a == b && j < i))
                rang++;
        }
        taches[i].prio = PRIO_HAUTE - rang;
        edf_echeance[i] = t0 + taches[i].D;          /* EDF : echeance du premier job */
        edf_prio[i] = taches[i].prio;
    }
    if (politique == POL_EDF) {                       /* au depart, EDF classe comme DM */
        edf_reclasser(0);
        for (int i = 0; i < nb_taches; i++)
            taches[i].prio = edf_prio[i];
    }
}

static double ms(int64_t t) { return (double)(t - t0) / 1e6; }

static void ecrire_jobs(const char *chemin)
{
    FILE *f = fopen(chemin, "w");
    if (!f) {
        perror(chemin);
        return;
    }
    fprintf(f, "tache,k,liberation_ms,debut_ms,fin_ms,echeance_ms,R_ms,manquee,cpu_ms\n");
    for (int i = 0; i < nb_taches; i++) {
        banc_t *b = &taches[i];
        for (int k = 0; k < b->nb_jobs; k++) {
            job_t *j = &b->jobs[k];
            int64_t ech = j->lib + b->D;
            int manquee = j->fin < 0 || j->fin > ech;
            fprintf(f, "%s,%d,%.3f,%.3f,", b->nom, k, ms(j->lib), ms(j->debut));
            if (j->fin >= 0)
                fprintf(f, "%.3f,%.3f,%.3f,%d,%.3f\n", ms(j->fin), ms(ech),
                        (double)(j->fin - j->lib) / 1e6, manquee, (double)j->cpu / 1e6);
            else
                fprintf(f, ",%.3f,,%d,%.3f\n", ms(ech), manquee, (double)j->cpu / 1e6);
        }
    }
    fclose(f);
}

static void ecrire_segments(const char *chemin)
{
    FILE *f = fopen(chemin, "w");
    if (!f) {
        perror(chemin);
        return;
    }
    fprintf(f, "tache,debut_ms,fin_ms\n");
    int n = atomic_load(&nb_segments);
    if (n > SEGMENTS_MAX)
        n = SEGMENTS_MAX;
    for (int k = 0; k < n; k++)
        fprintf(f, "%s,%.3f,%.3f\n", taches[segments[k].tache].nom, ms(segments[k].debut),
                ms(segments[k].fin));
    fclose(f);
}

static void usage(const char *prog)
{
    fprintf(stderr,
            "usage : %s --taches \"nom:C:T:D,...\" (ms) --politique rm|dm|edf\n"
            "          [--duree 2000] [--cpu 0] [--jobs f.csv] [--segments f.csv] [--eveil]\n", prog);
}

int main(int argc, char **argv)
{
    const char *spec = NULL, *f_jobs = NULL, *f_segments = NULL, *pol = "rm";
    double duree_ms = 2000;
    int cpu = 0, eveil = 0;
    static const struct option options[] = {
        { "taches", required_argument, NULL, 't' }, { "politique", required_argument, NULL, 'p' },
        { "duree", required_argument, NULL, 'd' },  { "cpu", required_argument, NULL, 'c' },
        { "jobs", required_argument, NULL, 'j' },   { "segments", required_argument, NULL, 's' },
        { "eveil", no_argument, NULL, 'e' },        { "help", no_argument, NULL, 'h' },
        { NULL, 0, NULL, 0 }
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "h", options, NULL)) != -1) {
        switch (opt) {
        case 't': spec = optarg; break;
        case 'p': pol = optarg; break;
        case 'd': duree_ms = atof(optarg); break;
        case 'c': cpu = atoi(optarg); break;
        case 'j': f_jobs = optarg; break;
        case 's': f_segments = optarg; break;
        case 'e': eveil = 1; break;
        case 'h': usage(argv[0]); return EXIT_SUCCESS;
        default:  usage(argv[0]); return EXIT_FAILURE;
        }
    }
    if (strcmp(pol, "rm") == 0)
        politique = POL_RM;
    else if (strcmp(pol, "dm") == 0)
        politique = POL_DM;
    else if (strcmp(pol, "edf") == 0)
        politique = POL_EDF;
    else {
        usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (!spec || lire_taches(spec) != 0 || duree_ms <= 0 || cpu < 0) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (f_segments && !(segments = calloc(SEGMENTS_MAX, sizeof(segment_t)))) {
        perror("segments");
        return EXIT_FAILURE;
    }
    if (mlockall(MCL_CURRENT | MCL_FUTURE) != 0)
        fprintf(stderr, "sched : mlockall refuse (lancer en root)\n");

    rt_configurer(1, cpu);
    g_cpu = cpu;
    rt_mutex_init(&edf_verrou);
    t0 = mono_ns() + MS(200);                     /* activations synchrones : instant critique */
    t_fin = t0 + (int64_t)(duree_ms * 1e6);
    fixer_priorites();
    for (int i = 0; i < nb_taches; i++) {
        char nom[16];
        snprintf(nom, sizeof nom, "M5-%.12s", taches[i].nom);
        if (rt_creer_thread(&taches[i].th, nom, taches[i].prio, executer, &taches[i]) != 0) {
            fprintf(stderr, "sched : creation du thread %s impossible\n", taches[i].nom);
            return EXIT_FAILURE;
        }
    }
    pthread_t th_veilleur;
    if (eveil && lancer_veilleur(&th_veilleur) != 0) {
        fprintf(stderr, "sched : thread d'eveil impossible\n");
        eveil = 0;
    }
    for (int i = 0; i < nb_taches; i++)
        pthread_join(taches[i].th, NULL);
    if (eveil)
        pthread_join(th_veilleur, NULL);

    int total = 0, manquees_total = 0;
    printf("sched : %s, %s, cpu %d%s, %.0f ms\n", pol,
           rt_actif() ? "SCHED_FIFO" : "SCHED_OTHER (sans root)", cpu, eveil ? " garde eveille" : "",
           duree_ms);
    for (int i = 0; i < nb_taches; i++) {
        banc_t *b = &taches[i];
        double r_max = 0, r_somme = 0;
        int finis = 0, manquees = 0;
        for (int k = 0; k < b->nb_jobs; k++) {
            job_t *j = &b->jobs[k];
            if (j->fin >= 0) {
                double r = (double)(j->fin - j->lib) / 1e6;
                r_somme += r;
                finis++;
                if (r > r_max)
                    r_max = r;
            }
            if (j->fin < 0 || j->fin > j->lib + b->D)
                manquees++;
        }
        printf("  %-4s prio %2d : %4d jobs, R max %8.3f ms, R moyen %8.3f ms, %d manquee(s)\n", b->nom,
               b->prio, b->nb_jobs, r_max, finis ? r_somme / finis : 0, manquees);
        total += b->nb_jobs;
        manquees_total += manquees;
    }
    printf("  total : %d jobs, %d echeance(s) manquee(s)", total, manquees_total);
    if (politique == POL_EDF)
        printf(", %ld changement(s) de priorite", atomic_load(&edf_changements));
    if (atomic_load(&segments_perdus))
        printf(", %ld segment(s) non notes", atomic_load(&segments_perdus));
    printf("\n");
    if (f_jobs)
        ecrire_jobs(f_jobs);
    if (f_segments)
        ecrire_segments(f_segments);
    return EXIT_SUCCESS;
}

/*
 * banc_reseau.c - M7 : latence et pertes d'une liaison entre noeuds, en fonction du debit.
 *
 * Se connecte au port de liaison d'un noeud (A, C ou D en cours d'execution) en se presentant
 * comme le pair X, puis envoie des PING a debit fixe pendant une duree donnee. Le thread de
 * reception du noeud repond PONG tout de suite, en recopiant :
 *   t_ping_ns  : CLOCK_MONOTONIC du banc a l'envoi du PING,
 *   t_recu_ns  : CLOCK_MONOTONIC du noeud a la reception du PING.
 * Les deux processus sont sur la meme machine : CLOCK_MONOTONIC leur est commune, d'ou
 *   aller       = t_recu_ns - t_ping_ns   (banc -> thread de reception du noeud)
 *   aller-retour = reception du PONG - t_ping_ns
 * Un PING sans PONG quand plus rien n'arrive depuis 1 s est compte perdu (file sortante du
 * noeud pleine : le noeud ne bloque jamais, il jette et compte). Au-dela du plafond de
 * reception du noeud (RESEAU_DEBIT_MAX), rien n'est perdu : TCP freine l'envoi (le debit
 * tenu baisse) et les messages attendent dans les tampons (la latence monte).
 *
 * Envoi a dates absolues (clock_nanosleep TIMER_ABSTIME) : debit tenu sans derive.
 * Usage : banc_reseau --port 6002 --debit 1000 --duree 3 [--hote 127.0.0.1] [--cpu 0]
 *                     [--prio 82] [--entete]
 * Sortie : une ligne de tableau Markdown.
 */
#include "net.h"
#include "protocole.h"
#include "rt.h"

#include <getopt.h>
#include <sched.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int64_t   *aller, *rtt;
static long       nb;
static atomic_long recus = 0, hors_seq = 0;
static int        fd;

static void *reception(void *arg)
{
    (void)arg;
    net_lecteur_t l;
    char ligne[MSG_LIGNE_MAX], erreur[128];
    net_lecteur_init(&l, fd);
    for (;;) {
        ssize_t n = net_lire_ligne(&l, ligne, sizeof ligne);
        if (n < 0)
            break;
        int64_t t = mono_ns();
        msg_t m;
        double seq, t_ping, t_recu;
        if (n == 0 || msg_depuis_json(ligne, &m, erreur, sizeof erreur) != 0 || m.type != MSG_PONG)
            continue;
        if (msg_nombre(&m, "seq", &seq) != 0)
            continue;                                   /* PONG de la presentation */
        long k = (long)seq;
        if (k < 0 || k >= nb || msg_nombre(&m, "t_ping_ns", &t_ping) != 0 ||
            msg_nombre(&m, "t_recu_ns", &t_recu) != 0 || rtt[k] >= 0) {
            atomic_fetch_add(&hors_seq, 1);
            continue;
        }
        rtt[k] = t - (int64_t)t_ping;
        aller[k] = (int64_t)t_recu - (int64_t)t_ping;
        atomic_fetch_add(&recus, 1);
    }
    return NULL;
}

static int comparer(const void *a, const void *b)
{
    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;
    return (x > y) - (x < y);
}

/* Trie les valeurs >= 0 ; renvoie leur nombre. */
static long garder(int64_t *v, long n, int64_t *sortie)
{
    long k = 0;
    for (long i = 0; i < n; i++)
        if (v[i] >= 0)
            sortie[k++] = v[i];
    qsort(sortie, (size_t)k, sizeof *sortie, comparer);
    return k;
}

static double centile(const int64_t *v, long k, double q)
{
    return k ? v[(long)((k - 1) * q + 0.5)] / 1e6 : -1;
}

int main(int argc, char **argv)
{
    const char *hote = "127.0.0.1";
    int port = 6002, cpu = 0, prio = 82, entete = 0;
    double debit = 1000, duree = 3;
    static const struct option options[] = {
        { "hote", required_argument, NULL, 'H' }, { "port", required_argument, NULL, 'p' },
        { "debit", required_argument, NULL, 'd' }, { "duree", required_argument, NULL, 't' },
        { "cpu", required_argument, NULL, 'c' }, { "prio", required_argument, NULL, 'P' },
        { "entete", no_argument, NULL, 'e' }, { NULL, 0, NULL, 0 }
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "", options, NULL)) != -1) {
        switch (opt) {
        case 'H': hote = optarg; break;
        case 'p': port = atoi(optarg); break;
        case 'd': debit = atof(optarg); break;
        case 't': duree = atof(optarg); break;
        case 'c': cpu = atoi(optarg); break;
        case 'P': prio = atoi(optarg); break;
        case 'e': entete = 1; break;
        default: return EXIT_FAILURE;
        }
    }
    if (entete) {
        printf("| Débit visé (msg/s) | Débit tenu (msg/s) | Envoyés | Reçus | Pertes | "
               "Aller médian (ms) | Aller 99e c. (ms) | Aller-retour médian (ms) | "
               "Aller-retour 99e c. (ms) | Aller-retour max (ms) |\n");
        printf("|---|---|---|---|---|---|---|---|---|---|\n");
        return EXIT_SUCCESS;
    }
    nb = (long)(debit * duree);
    if (nb <= 0 || debit <= 0)
        return EXIT_FAILURE;

    /* Le banc joue le role d'un noeud : SCHED_FIFO, sur le meme coeur. */
    rt_configurer(1, cpu);
    struct sched_param sp = { .sched_priority = prio };
    cpu_set_t set;
    CPU_ZERO(&set);
    if (cpu >= 0) {
        CPU_SET(cpu, &set);
        pthread_setaffinity_np(pthread_self(), sizeof set, &set);
    }
    if (pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp) != 0)
        rt_configurer(0, cpu);

    aller = malloc(sizeof *aller * (size_t)nb);
    rtt = malloc(sizeof *rtt * (size_t)nb);
    int64_t *tri = malloc(sizeof *tri * (size_t)nb);
    if (!aller || !rtt || !tri)
        return EXIT_FAILURE;
    for (long i = 0; i < nb; i++)
        aller[i] = rtt[i] = -1;

    fd = net_connecter(hote, port);
    if (fd < 0) {
        fprintf(stderr, "banc_reseau : %s:%d injoignable\n", hote, port);
        return EXIT_FAILURE;
    }
    char ligne[MSG_LIGNE_MAX];
    msg_t m;
    msg_init(&m, MSG_PING, "X-presentation", "X", "?", "00:00:00");
    msg_ajouter_booleen(&m, "presentation", 1);
    m.t_mono_ns = mono_ns();
    msg_vers_json(&m, ligne, sizeof ligne);
    net_envoyer_ligne(fd, ligne);

    pthread_t th;
    if (rt_creer_thread(&th, "banc-recep", prio, reception, NULL) != 0)
        return EXIT_FAILURE;
    rt_attendre_jusqu_a(mono_ns() + MS(100));           /* presentation traitee */

    int64_t periode = (int64_t)(1e9 / debit), t0 = mono_ns() + MS(10);
    long envoyes = 0;
    for (long k = 0; k < nb; k++) {
        rt_attendre_jusqu_a(t0 + k * periode);
        char id[MSG_ID_MAX];
        snprintf(id, sizeof id, "X-%07ld", k);
        msg_init(&m, MSG_PING, id, "X", "?", "00:00:00");
        msg_ajouter_nombre(&m, "seq", (double)k);
        m.t_mono_ns = mono_ns();
        if (msg_vers_json(&m, ligne, sizeof ligne) < 0 || net_envoyer_ligne(fd, ligne) != 0)
            break;
        envoyes++;
    }
    int64_t fin = mono_ns();
    /* Attente des derniers PONG : tant qu'il en arrive (au-dela du plafond de reception du
     * noeud, des messages attendent dans les tampons TCP), jusqu'a 1 s sans progres. */
    long vu = -1;
    int64_t progres = fin, limite = fin + MS(120000);
    while (atomic_load(&recus) < envoyes && mono_ns() < limite) {
        long r = atomic_load(&recus);
        if (r != vu) {
            vu = r;
            progres = mono_ns();
        } else if (mono_ns() - progres > MS(1000)) {
            break;
        }
        rt_attendre_jusqu_a(mono_ns() + MS(20));
    }
    shutdown(fd, SHUT_RDWR);
    pthread_join(th, NULL);
    close(fd);

    double tenu = envoyes > 1 ? (envoyes - 1) / ((double)(fin - t0) / 1e9) : 0;
    long r = atomic_load(&recus);
    long ka = garder(aller, nb, tri);
    double a50 = centile(tri, ka, 0.5), a99 = centile(tri, ka, 0.99);
    long kr = garder(rtt, nb, tri);
    printf("| %.0f | %.0f | %ld | %ld | %ld | %.3f | %.3f | %.3f | %.3f | %.3f |\n", debit, tenu,
           envoyes, r, envoyes - r, a50, a99, centile(tri, kr, 0.5), centile(tri, kr, 0.99),
           centile(tri, kr, 1.0));
    free(aller);
    free(rtt);
    free(tri);
    return EXIT_SUCCESS;
}

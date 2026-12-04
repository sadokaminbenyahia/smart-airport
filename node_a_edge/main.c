/*
 * main.c - programme airport : noeuds A, C et D, dans un seul processus (--role all) ou
 * chacun dans le sien (--role a | c | d, M7) relies par TCP (common/reseau.h).
 *
 * Trois bandes de priorites SCHED_FIFO (common/bandes.h), un seul coeur :
 *
 *   bande haute, priorites fixes par deadline croissante (Deadline Monotonic) :
 *   C-ia-recep 88  reception des reponses de B (court, comme une interruption)
 *   T0         85  acquisition            D 20 ms
 *   NET        84  reception reseau (M7), un thread par liaison, travail tres court
 *   NET        83  envoi reseau (M7), un thread par pair
 *   T5         80  alerte porte HS        D 50 ms
 *   T1         75  surveillance des vols  D 100 ms
 *   T4 (x3)    74  allocation des portes  D 100 ms
 *   T8         70  decision               D 250 ms
 *   T2         55  files de securite      D 500 ms
 *   bande IA, 30..49, priorite de chaque groupe fixee par C (M6) :
 *   T6 (x4)        chemin du groupe, puis attente bornee d'un bus   D 300 ms
 *   T7             notification du groupe                           D 500 ms
 *   bande basse :
 *   NET-sonde  20  PING periodique vers les pairs (M7)
 *   T9         10  vidage du journal      D 1000 ms (seule tache qui ecrit sur la sortie)
 *
 * Reparti : chaque processus a ses taches, son journal et son T9. Tous sont epingles sur le
 * meme coeur : les priorites SCHED_FIFO se comparent entre processus comme entre threads.
 * A s'arrete a la fin du scenario ; C et D s'arretent quand la liaison avec A se ferme.
 *
 * Usage : airport [--role all|a|c|d] [--noeuds A=hote:port,C=hote:port,D=hote:port]
 *                 [--sonde MS] [--port 5000] [--sessions N] [--rt] [--cpu 0]
 *                 [--donnees scenarios/aeroport] [--ia 127.0.0.1:5001 | --sans-ia]
 *                 [--acceleration 60] [--grace 1500] [--mesures fichier.md]
 *                 [--sans-verrou PAUSE_US]   (M4 : demonstration de la course sur les portes)
 *                 [--bande fixe|ia] [--bus-occupes 10:50,11:00]   (M6 : bande IA, bus rares)
 *                 [--entree tri|fifo]   (M8 : tri a l'entree de T0 en surcharge)
 */
#include "bandes.h"
#include "config.h"
#include "gates.h"
#include "horloge.h"
#include "journal.h"
#include "noeud_a.h"
#include "noeud_c.h"
#include "noeud_d.h"
#include "reseau.h"
#include "routage.h"
#include "rt.h"
#include "tache.h"

#include <ctype.h>
#include <getopt.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define NOEUDS_DEFAUT "A=127.0.0.1:6001,C=127.0.0.1:6002,D=127.0.0.1:6003"
#define GRACE_APRES_A_MS 300

static tache_t           T9;
static volatile sig_atomic_t interrompu = 0;
static bande_mode_t      bande_mode = BANDE_GUIDEE;
static char              locaux[4] = "ACD";
static int               reparti = 0;

static void sur_signal(int s)
{
    (void)s;
    interrompu = 1;
}

static void t9_journal(void *ctx)
{
    (void)ctx;
    journal_vider(stdout);
}

static int local(char n) { return strchr(locaux, n) != NULL; }

static void usage(const char *prog)
{
    fprintf(stderr,
            "usage : %s [options]\n"
            "  --role all|a|c|d      noeuds executes : tous dans ce processus, ou un seul (M7)\n"
            "  --noeuds SPEC         adresses des noeuds en mode reparti\n"
            "                        (" NOEUDS_DEFAUT ")\n"
            "  --sonde MS            M7 : un PING vers chaque pair toutes les MS ms (100 ; 0 : aucun)\n"
            "  --port N              port des evenements du simulateur, noeud A (5000)\n"
            "  --sessions N          s'arreter apres N connexions du simulateur (0 = jamais)\n"
            "  --rt                  threads SCHED_FIFO (droits root) et memoire verrouillee\n"
            "  --cpu N               coeur d'epinglage (0 ; -1 : aucun)\n"
            "  --donnees DOSSIER     donnees statiques (scenarios/aeroport)\n"
            "  --ia HOTE:PORT        noeud B (127.0.0.1:5001)\n"
            "  --sans-ia             pas de noeud B : regle de repli\n"
            "  --acceleration X      secondes de scenario par seconde reelle (60)\n"
            "  --grace MS            attente apres la fin du simulateur (1500)\n"
            "  --mesures FICHIER     ecrit le tableau des taches et des decisions (Markdown)\n"
            "  --sans-verrou US      M4 : portes SANS moniteur, pause de US microsecondes entre\n"
            "                        lecture et ecriture (demonstration de la double attribution)\n"
            "  --bande fixe|ia       M6 : ordre de la bande IA, fixe (arrivee) ou guide par le\n"
            "                        risque (ia, par defaut)\n"
            "  --bus-occupes LISTE   M6 : bus deja en service et heure ou chacun se libere\n"
            "                        (ex. 10:50,11:00,12:00)\n"
            "  --entree tri|fifo     M8 : en surcharge, T0 jette les mesures de file depassees et\n"
            "                        sert les portes, puis les retards (tri, par defaut), ou\n"
            "                        sert dans l'ordre d'arrivee (fifo)\n",
            prog);
}

static void bilan(FILE *f, tache_t *const *taches, int n, const char *titre)
{
    fprintf(f, "## %s\n\n", titre);
    fprintf(f, "Noeud(s) : %s%s. Ordonnancement : %s, %s, bande IA %s. Journal : %ld entree(s) "
               "perdue(s).\n\n", locaux, reparti ? " (processus separe, liaisons TCP)" : "",
            rt_actif() ? "SCHED_FIFO, bande haute DM" : "SCHED_OTHER (sans droits root)",
            rt_cpu() >= 0 ? "un seul coeur" : "sans epinglage",
            bande_mode == BANDE_GUIDEE ? "guidee par le risque" : "en ordre fixe", journal_pertes());
    fprintf(f, "### Taches\n\n");
    taches_tableau(f, taches, n);
    if (local('C')) {
        fprintf(f, "\n### Decisions\n\n");
        noeud_c_bilan(f);
    }
    if (local('D')) {
        fprintf(f, "\n### Groupes en correspondance\n\n");
        noeud_d_bilan(f);
        fprintf(f, "\nBus libres : %d / %d.\n", noeud_d_bus_libres(), NB_BUS);
    }
    if (local('A')) {
        char portes[256], controle[128];
        noeud_a_etat_portes(portes, sizeof portes);
        int coherent = gates_verifier(controle, sizeof controle) == 0;
        fprintf(f, "\nEtat final des portes : %s.\n", portes);
        fprintf(f, "Controle du moniteur des portes : %s%s.\n",
                coherent ? "coherent" : "INCOHERENT, ", coherent ? "" : controle);
        long fusionnes, reordonnes;
        noeud_a_tri_entree(&fusionnes, &reordonnes);
        fprintf(f, "Tri a l'entree de T0 : %ld mesure(s) de file remplacee(s) par une plus recente, "
                   "%ld evenement(s) traite(s) avant un plus ancien%s.\n", fusionnes, reordonnes,
                fusionnes + reordonnes == 0 ? " (aucune attente devant T0, ou --entree fifo)" : "");
    }
    if (reparti) {
        fprintf(f, "\n### Liaisons\n\n");
        reseau_bilan(f);
    }
}

int main(int argc, char **argv)
{
    const char *role = "all", *donnees = "scenarios/aeroport", *mesures = NULL;
    const char *noeuds = NOEUDS_DEFAUT;
    char ia_hote[128] = "127.0.0.1";
    int port = 5000, sessions = 0, temps_reel = 0, cpu = 0, ia_port = 5001, sans_ia = 0, grace = 1500;
    int sans_verrou = -1;                       /* pause en microsecondes ; -1 : moniteur */
    int sonde_ms = 100;
    const char *bus_occupes = NULL;
    double acceleration = 60;

    static const struct option options[] = {
        { "role", required_argument, NULL, 'r' },   { "port", required_argument, NULL, 'p' },
        { "sessions", required_argument, NULL, 's' }, { "rt", no_argument, NULL, 'R' },
        { "cpu", required_argument, NULL, 'c' },    { "donnees", required_argument, NULL, 'd' },
        { "ia", required_argument, NULL, 'i' },     { "sans-ia", no_argument, NULL, 'n' },
        { "acceleration", required_argument, NULL, 'x' }, { "grace", required_argument, NULL, 'g' },
        { "mesures", required_argument, NULL, 'm' }, { "help", no_argument, NULL, 'h' },
        { "sans-verrou", required_argument, NULL, 'u' },
        { "bande", required_argument, NULL, 'b' }, { "bus-occupes", required_argument, NULL, 'o' },
        { "noeuds", required_argument, NULL, 'N' }, { "sonde", required_argument, NULL, 'S' },
        { "entree", required_argument, NULL, 'E' },
        { NULL, 0, NULL, 0 }
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "h", options, NULL)) != -1) {
        switch (opt) {
        case 'r': role = optarg; break;
        case 'p': port = atoi(optarg); break;
        case 's': sessions = atoi(optarg); break;
        case 'R': temps_reel = 1; break;
        case 'c': cpu = atoi(optarg); break;
        case 'd': donnees = optarg; break;
        case 'n': sans_ia = 1; break;
        case 'x': acceleration = atof(optarg); break;
        case 'g': grace = atoi(optarg); break;
        case 'm': mesures = optarg; break;
        case 'u': sans_verrou = atoi(optarg); break;
        case 'o': bus_occupes = optarg; break;
        case 'N': noeuds = optarg; break;
        case 'S': sonde_ms = atoi(optarg); break;
        case 'E':
            if (strcmp(optarg, "tri") != 0 && strcmp(optarg, "fifo") != 0) {
                usage(argv[0]);
                return EXIT_FAILURE;
            }
            noeud_a_entree_triee(strcmp(optarg, "tri") == 0);
            break;
        case 'b':
            if (strcmp(optarg, "fixe") == 0)
                bande_mode = BANDE_FIXE;
            else if (strcmp(optarg, "ia") == 0)
                bande_mode = BANDE_GUIDEE;
            else {
                usage(argv[0]);
                return EXIT_FAILURE;
            }
            break;
        case 'i': {
            char *deux_points = strrchr(optarg, ':');
            if (!deux_points || deux_points == optarg) {
                usage(argv[0]);
                return EXIT_FAILURE;
            }
            snprintf(ia_hote, sizeof ia_hote, "%.*s", (int)(deux_points - optarg), optarg);
            ia_port = atoi(deux_points + 1);
            break;
        }
        case 'h': usage(argv[0]); return EXIT_SUCCESS;
        default:  usage(argv[0]); return EXIT_FAILURE;
        }
    }
    if (strcmp(role, "all") == 0) {
        snprintf(locaux, sizeof locaux, "ACD");
    } else if (strlen(role) == 1 && strchr("acd", role[0])) {
        locaux[0] = (char)toupper((unsigned char)role[0]);
        locaux[1] = '\0';
        reparti = 1;
    } else {
        usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (port <= 0 || port > 65535 || sessions < 0 || acceleration <= 0 || grace < 0 ||
        sans_verrou < -1 || sonde_ms < 0) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    setvbuf(stdout, NULL, _IOLBF, 0);
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = sur_signal;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    signal(SIGPIPE, SIG_IGN);

    rt_configurer(temps_reel, cpu);
    if (temps_reel && mlockall(MCL_CURRENT | MCL_FUTURE) != 0)
        fprintf(stderr, "airport : mlockall refuse (droits root necessaires)\n");

    if (journal_init() != 0 || config_charger(donnees) != 0)
        return EXIT_FAILURE;
    horloge_scenario_init(acceleration);
    routage_configurer(locaux);
    tache_init(&T9, "T9", "Vidage du journal", locaux[0], TACHE_PERIODIQUE, 10, 5, 1000, 1000, 1);

    if ((local('A') && noeud_a_init(port, sessions) != 0) ||
        (local('C') && noeud_c_init(sans_ia ? NULL : ia_hote, ia_port) != 0) ||
        (local('D') && noeud_d_init() != 0)) {
        fprintf(stderr, "airport : initialisation impossible\n");
        return EXIT_FAILURE;
    }
    if (local('C'))
        noeud_c_bande(bande_mode);
    if (local('D') && bus_occupes && noeud_d_bus_occupes(bus_occupes) < 0) {
        fprintf(stderr, "airport : --bus-occupes %s invalide (au plus %d heures hh:mm)\n",
                bus_occupes, NB_BUS);
        return EXIT_FAILURE;
    }
    if (local('A') && sans_verrou >= 0) {
        gates_mode(GATES_SANS_VERROU, sans_verrou);
        printf("airport : ATTENTION portes SANS moniteur (pause %d us) : demonstration M4\n",
               sans_verrou);
    }

    printf("airport : role %s (noeud(s) %s), %zu vol(s) au programme, IA %s, cpu %d, %s demande, "
           "bande IA %s\n", role, locaux, (size_t)g_config.nb_vols,
           !local('C') ? "sans objet" : sans_ia ? "desactivee" : ia_hote, cpu,
           temps_reel ? "SCHED_FIFO" : "SCHED_OTHER", bande_mode == BANDE_GUIDEE ? "guidee" : "fixe");
    printf("airport : origine du journal %lld ns (CLOCK_MONOTONIC)\n", journal_origine());

    /* Reparti : les liaisons d'abord ; aucune tache ne demarre avant que tous les pairs
     * soient connectes (A n'ouvre le port du simulateur qu'ensuite). */
    if (reparti) {
        if (reseau_init(locaux[0], noeuds, routage_local, sonde_ms) != 0 || reseau_demarrer() != 0) {
            fprintf(stderr, "airport : --noeuds %s invalide ou port indisponible\n", noeuds);
            return EXIT_FAILURE;
        }
        int64_t t = mono_ns();
        if (reseau_attendre_pairs(15000) != 0) {
            fprintf(stderr, "airport : pairs injoignables apres 15 s\n");
            reseau_arreter();
            reseau_attendre();
            return EXIT_FAILURE;
        }
        printf("airport : noeud %s relie a ses pairs en %.1f ms\n", locaux,
               (double)(mono_ns() - t) / 1e6);
    }

    /* Toutes les taches periodiques partent du meme instant (instant critique). */
    int64_t depart = mono_ns() + MS(20);
    periodique_t per_t9 = { &T9, t9_journal, NULL, depart };
    pthread_t th_t9;
    if (rt_creer_thread(&th_t9, "T9-journal", T9.prio, tache_boucle_periodique, &per_t9) != 0 ||
        (local('D') && noeud_d_demarrer(depart) != 0) || (local('C') && noeud_c_demarrer() != 0) ||
        (local('A') && noeud_a_demarrer(depart) != 0)) {
        fprintf(stderr, "airport : creation des threads impossible\n");
        return EXIT_FAILURE;
    }

    /* Le thread principal n'est pas temps reel : il attend la fin. */
    int etat = 1;
    if (local('A')) {
        while (!interrompu && (etat = noeud_a_injection_terminee()) == 0)
            rt_attendre_jusqu_a(mono_ns() + MS(50));
        if (!interrompu && etat == 1)
            for (int64_t fin = mono_ns() + MS(grace); !interrompu && mono_ns() < fin;)
                rt_attendre_jusqu_a(mono_ns() + MS(50));  /* laisser les chaines se terminer */
    } else {
        while (!interrompu && !reseau_pair_perdu('A'))    /* A ferme : le scenario est fini */
            rt_attendre_jusqu_a(mono_ns() + MS(50));
        rt_attendre_jusqu_a(mono_ns() + MS(GRACE_APRES_A_MS));
    }

    atomic_store(&taches_arret, 1);
    if (local('A'))
        noeud_a_arreter();
    if (local('C'))
        noeud_c_arreter();
    if (local('D'))
        noeud_d_arreter();
    if (reparti)
        reseau_arreter();
    if (local('A'))
        noeud_a_attendre();
    if (local('C'))
        noeud_c_attendre();
    if (local('D'))
        noeud_d_attendre();
    if (reparti)
        reseau_attendre();
    pthread_join(th_t9, NULL);
    journal_vider(stdout);

    tache_t *taches[10];
    int n = 0;
    if (local('A')) {
        taches[n++] = &T0; taches[n++] = &T5; taches[n++] = &T1; taches[n++] = &T4;
    }
    if (local('C'))
        taches[n++] = &T8;
    if (local('D')) {
        taches[n++] = &T6; taches[n++] = &T2; taches[n++] = &T7;
    }
    taches[n++] = &T9;
    printf("\n");
    bilan(stdout, taches, n, "Bilan de l'execution");
    if (mesures) {
        FILE *f = fopen(mesures, "w");
        if (f) {
            bilan(f, taches, n, "Mesures de l'execution");
            fclose(f);
        } else {
            fprintf(stderr, "airport : %s non ecrit\n", mesures);
        }
    }
    long depassements = 0;
    for (int i = 0; i < n; i++)
        depassements += taches[i]->depassements;
    return (etat < 0) ? EXIT_FAILURE : (depassements ? 2 : EXIT_SUCCESS);
}

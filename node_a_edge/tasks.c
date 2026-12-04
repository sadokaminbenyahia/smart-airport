/*
 * tasks.c - taches du noeud A : T0 acquisition, T1 vols, T4 allocation (pool), T5 alerte.
 */
#include "noeud_a.h"

#include "file.h"
#include "gates.h"
#include "horloge.h"
#include "journal.h"
#include "net.h"
#include "routage.h"
#include "rt.h"
#include "vols.h"

#include <stdatomic.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

tache_t T0, T1, T4, T5;

static file_t       file_t4, file_t5;
static pthread_t    th_t0, th_t1, th_t4[T4_POOL], th_t5;
static periodique_t per_t1;
static int          g_port, g_sessions;
static atomic_int   injection = 0;          /* 1 : terminee, -1 : echec de l'ecoute */
static atomic_int   fd_ecoute = -1, fd_session = -1;

/* ------------------------------------------------------------------ */
/* Messages emis par A                                                 */
/* ------------------------------------------------------------------ */

/* EVENT vers C : evenement valide sur un vol. t_recu = reception de l'evenement d'origine. */
static void envoyer_event(const char *sous_type, const vol_t *v, double t_recu)
{
    msg_t e;
    routage_init_msg(&e, MSG_EVENT, 'A', "C");
    msg_ajouter_texte(&e, "sous_type", sous_type);
    msg_ajouter_texte(&e, "vol", v->prog.vol);
    msg_ajouter_nombre(&e, "retard_min", v->retard_min);
    msg_ajouter_nombre(&e, "arrivee_estimee", v->arrivee_estimee);
    msg_ajouter_texte(&e, "porte", v->porte);
    msg_ajouter_nombre(&e, "t_recu_ns", t_recu);
    routage_envoyer(&e);
}

/* ------------------------------------------------------------------ */
/* T0 : acquisition                                                    */
/* ------------------------------------------------------------------ */

static long fusionnes = 0, reordonnes = 0;    /* compteurs du tri a l'entree (bilan) */
static int  tri_actif = 1;

void noeud_a_entree_triee(int actif)
{
    tri_actif = actif;
}

static void traiter_entree(const char *ligne, int64_t t_arrivee, int dans_l_ordre)
{
    msg_t m;
    char erreur[128], payload[256];
    if (msg_depuis_json(ligne, &m, erreur, sizeof erreur) != 0) {
        journal_ecrire("T0", "message rejete : %s", erreur);
        return;
    }
    int t_sc = scenario_secondes(m.t_scenario);
    if (t_sc < 0) {
        journal_ecrire("T0", "message %s rejete : t_scenario invalide", m.id);
        return;
    }
    if (dans_l_ordre)
        horloge_scenario_ancrer(t_sc, t_arrivee);
    else                                           /* traite avant un plus ancien : */
        horloge_scenario_avancer(t_sc, t_arrivee); /* l'horloge ne recule pas */
    msg_payload_texte(&m, payload, sizeof payload);
    journal_ecrire("T0", "recu %s %s (transit %.3f ms) %s", m.id, msg_type_nom(m.type),
                   (double)(t_arrivee - m.t_mono_ns) / 1e6, payload);

    const char *vol = msg_texte(&m, "vol");
    const char *porte = msg_texte(&m, "porte");
    double retard;
    vol_t v;

    switch (m.type) {
    case MSG_FLIGHT_DELAY:
        if (!vol || msg_nombre(&m, "retard_min", &retard) != 0 || retard < 0 || retard > 24 * 60) {
            journal_ecrire("T0", "FLIGHT_DELAY %s rejete : vol ou retard_min invalide", m.id);
            return;
        }
        if (vols_maj_retard(vol, (int)retard, &v) != 0) {
            journal_ecrire("T0", "FLIGHT_DELAY %s rejete : vol %s absent du programme", m.id, vol);
            return;
        }
        envoyer_event("retard", &v, (double)t_arrivee);
        break;
    case MSG_GATE_DOWN:
        if (!porte) {
            journal_ecrire("T0", "GATE_DOWN %s rejete : porte absente", m.id);
            return;
        }
        msg_ajouter_nombre(&m, "t_recu_ns", (double)t_arrivee);
        if (file_deposer(&file_t5, &m, mono_ns()) != 0)
            journal_ecrire("T0", "file de T5 pleine : %s perdu", m.id);
        break;
    case MSG_GATE_RELEASE:
        if (!porte || gates_liberer(porte) != 0)
            journal_ecrire("T0", "GATE_RELEASE %s rejete : porte inconnue", m.id);
        else
            journal_ecrire("T0", "porte %s liberee", porte);
        break;
    case MSG_QUEUE_LEVEL:
        msg_ajouter_nombre(&m, "t_recu_ns", (double)t_arrivee);
        routage_envoyer(&m);                       /* vers D */
        break;
    default:
        journal_ecrire("T0", "%s : type %s inattendu en entree", m.id, msg_type_nom(m.type));
    }
}

/* Tri a l'entree de T0 (M8). T0 ne traite qu'un evenement par Tmin (20 ms) ; en surcharge,
 * les evenements attendent. Plutot que de les servir dans l'ordre d'arrivee, T0 vide ce qui
 * est deja arrive sur la socket (sans bloquer) dans un tampon, puis :
 *   - une mesure de file (QUEUE_LEVEL) remplacee par une plus recente de la meme zone est
 *     jetee : c'est un etat, seule la derniere valeur compte ;
 *   - les evenements de porte (GATE_DOWN, GATE_RELEASE) passent d'abord, puis les retards,
 *     puis les mesures de file ; a urgence egale, ordre d'arrivee (une panne puis une
 *     reparation de la meme porte restent dans cet ordre).
 * Sans surcharge, le tampon ne contient qu'un evenement : rien ne change. */
#define ENTREES_MAX 64

typedef struct {
    char    ligne[MSG_LIGNE_MAX];
    int64_t t_arrivee;
    int     rang;                    /* 0 porte, 1 retard, 2 autre, 3 file */
    char    zone[MSG_TEXTE_MAX];
    char    id[MSG_ID_MAX];
} entree_t;

static entree_t entrees[ENTREES_MAX];
static int      nb_entrees;

static void entree_ajouter(const char *ligne, int64_t t_arrivee)
{
    entree_t *e = &entrees[nb_entrees++];
    snprintf(e->ligne, sizeof e->ligne, "%s", ligne);
    e->t_arrivee = t_arrivee;
    e->rang = 2;
    e->zone[0] = e->id[0] = '\0';
    msg_t m;
    char erreur[64];
    if (msg_depuis_json(ligne, &m, erreur, sizeof erreur) != 0)
        return;                                    /* rejete plus tard, au traitement */
    snprintf(e->id, sizeof e->id, "%s", m.id);
    switch (m.type) {
    case MSG_GATE_DOWN:
    case MSG_GATE_RELEASE: e->rang = 0; break;
    case MSG_FLIGHT_DELAY: e->rang = 1; break;
    case MSG_QUEUE_LEVEL:
        e->rang = 3;
        snprintf(e->zone, sizeof e->zone, "%s", msg_texte(&m, "zone") ? msg_texte(&m, "zone") : "");
        break;
    default: break;
    }
}

static void entree_retirer(int k)
{
    memmove(&entrees[k], &entrees[k + 1], sizeof entrees[0] * (size_t)(nb_entrees - k - 1));
    nb_entrees--;
}

/* Jette les mesures de file depassees, puis rend l'indice de l'evenement le plus urgent. */
static int entree_choisir(void)
{
    if (!tri_actif)
        return 0;                                  /* ordre d'arrivee */
    for (int i = 0; i < nb_entrees; i++) {
        if (entrees[i].rang != 3)
            continue;
        for (int j = i + 1; j < nb_entrees; j++) {
            if (entrees[j].rang == 3 && strcmp(entrees[j].zone, entrees[i].zone) == 0) {
                journal_ecrire("T0", "%s remplace par %s : mesure de file %s plus recente",
                               entrees[i].id, entrees[j].id, entrees[i].zone);
                fusionnes++;
                entree_retirer(i--);
                break;
            }
        }
    }
    int k = 0;
    for (int i = 1; i < nb_entrees; i++)
        if (entrees[i].rang < entrees[k].rang)
            k = i;
    if (k > 0)
        reordonnes++;
    return k;
}

void noeud_a_tri_entree(long *nb_fusionnes, long *nb_reordonnes)
{
    *nb_fusionnes = fusionnes;
    *nb_reordonnes = reordonnes;
}

static void *t0_acquisition(void *arg)
{
    (void)arg;
    int fe = net_ecouter(g_port);
    if (fe < 0) {
        journal_ecrire("T0", "ecoute sur le port %d impossible", g_port);
        atomic_store(&injection, -1);
        return NULL;
    }
    atomic_store(&fd_ecoute, fe);
    journal_ecrire("T0", "en attente du simulateur sur le port %d", g_port);

    for (int s = 1; g_sessions == 0 || s <= g_sessions; s++) {
        char pair[64];
        int fd = net_accepter(fe, pair, sizeof pair);
        if (fd < 0)
            break;
        atomic_store(&fd_session, fd);
        journal_ecrire("T0", "simulateur connecte (%s)", pair);

        net_lecteur_t lecteur;
        char ligne[MSG_LIGNE_MAX];
        net_lecteur_init(&lecteur, fd);
        nb_entrees = 0;
        int fin = 0;
        while (!fin || nb_entrees > 0) {
            /* Rien en attente : on bloque sur la socket pour un evenement. */
            if (nb_entrees == 0) {
                ssize_t n = net_lire_ligne(&lecteur, ligne, sizeof ligne);
                int64_t t_arrivee = mono_ns();     /* horodater avant tout traitement */
                if (n < 0)
                    break;
                if (n == 0)
                    continue;
                entree_ajouter(ligne, t_arrivee);
            }
            /* Puis tout ce qui est deja arrive, sans bloquer. */
            while (!fin && nb_entrees < ENTREES_MAX && net_ligne_disponible(&lecteur)) {
                ssize_t n = net_lire_ligne(&lecteur, ligne, sizeof ligne);
                int64_t t_arrivee = mono_ns();
                if (n < 0)
                    fin = 1;
                else if (n > 0)
                    entree_ajouter(ligne, t_arrivee);
            }
            int k = entree_choisir();
            entree_t e = entrees[k];
            entree_retirer(k);
            int64_t liberation = tache_liberation(&T0, e.t_arrivee);   /* intervalle minimal */
            int64_t cpu = rt_cpu_thread_ns();
            traiter_entree(e.ligne, e.t_arrivee, k == 0);
            tache_job_fin(&T0, liberation, cpu);
        }
        atomic_store(&fd_session, -1);
        close(fd);
        journal_ecrire("T0", "fin de la session %d du simulateur", s);
    }
    atomic_store(&fd_ecoute, -1);
    close(fe);
    atomic_store(&injection, 1);
    return NULL;
}

/* ------------------------------------------------------------------ */
/* T5 : alerte porte hors service                                      */
/* ------------------------------------------------------------------ */

static void *t5_alerte(void *arg)
{
    (void)arg;
    evt_t e;
    while (file_retirer(&file_t5, &e) == 0) {
        int64_t cpu = rt_cpu_thread_ns();
        const char *porte = msg_texte(&e.msg, "porte");
        double t_recu = 0;
        msg_nombre(&e.msg, "t_recu_ns", &t_recu);
        char vol[8];
        int r = gates_hors_service(porte, vol, sizeof vol);
        if (r < 0) {
            journal_ecrire("T5", "porte %s inconnue", porte);
        } else if (r == 2) {
            journal_ecrire("T5", "porte %s deja hors service", porte);
        } else {
            journal_ecrire("T5", "ALERTE %s hors service : retiree des portes attribuables", porte);
            vol_t v;
            if (r == 1 && vols_maj_porte(vol, "", &v) == 0) {
                journal_ecrire("T5", "%s perd sa porte %s : reaffectation demandee a C", vol, porte);
                envoyer_event("porte_hs", &v, t_recu);
            }
        }
        tache_job_fin(&T5, e.t_depot, cpu);
    }
    return NULL;
}

/* ------------------------------------------------------------------ */
/* T4 : allocation des portes (pool de threads)                        */
/* ------------------------------------------------------------------ */

static void *t4_allocation(void *arg)
{
    long numero = (long)arg;
    evt_t e;
    while (file_retirer(&file_t4, &e) == 0) {
        int64_t cpu = rt_cpu_thread_ns();
        const char *vol = msg_texte(&e.msg, "vol");
        const programme_vol_t *p = vol ? config_vol(vol) : NULL;
        char porte[8] = "";
        double prio = 0;
        msg_nombre(&e.msg, "prioritaire", &prio);
        /* Prioritaire : attend une porte au plus 60 ms (D de T4 = 100 ms). Sinon : pas d'attente. */
        int ok = p && gates_reserver(vol, prio != 0, T4_DELAI_PORTE_MS, p->porte_depart, porte,
                                     sizeof porte) == 0;
        if (ok)
            vols_maj_porte(vol, porte, NULL);

        msg_t ack;
        routage_init_msg(&ack, MSG_GATE_ACK, 'A', e.msg.origine);
        msg_ajouter_texte(&ack, "requete", e.msg.id);
        msg_ajouter_texte(&ack, "vol", vol ? vol : "?");
        msg_ajouter_texte(&ack, "porte", porte);
        msg_ajouter_booleen(&ack, "accepte", ok);
        routage_envoyer(&ack);

        if (ok)
            journal_ecrire("T4", "[thread %ld] porte %s reservee pour %s (la plus proche de %s)",
                           numero, porte, vol, p->porte_depart);
        else
            journal_ecrire("T4", "[thread %ld] aucune porte libre pour %s", numero, vol ? vol : "?");
        tache_job_fin(&T4, e.t_depot, cpu);
    }
    return NULL;
}

/* ------------------------------------------------------------------ */
/* Cycle de vie                                                        */
/* ------------------------------------------------------------------ */

int noeud_a_init(int port, int sessions)
{
    g_port = port;
    g_sessions = sessions;
    /* Priorites par deadline croissante (DM) sur tout le processus ; voir main.c. */
    tache_init(&T0, "T0", "Acquisition des événements", 'A', TACHE_SPORADIQUE, 85, 1, 20, 20, 1);
    tache_init(&T5, "T5", "Alerte critique (porte HS)", 'A', TACHE_SPORADIQUE, 80, 2, 200, 50, 1);
    tache_init(&T1, "T1", "Surveillance des vols", 'A', TACHE_PERIODIQUE, 75, 5, 100, 100, 1);
    tache_init(&T4, "T4", "Allocation des portes", 'A', TACHE_SPORADIQUE, 74, 3, 100, 100, T4_POOL);
    if (file_init(&file_t4, "T4") != 0 || file_init(&file_t5, "T5") != 0)
        return -1;
    if (vols_init() != 0 || gates_init() != 0)
        return -1;
    return 0;
}

int noeud_a_demarrer(int64_t depart)
{
    per_t1 = (periodique_t){ &T1, vols_surveiller, NULL, depart };
    int rc = 0;
    rc |= rt_creer_thread(&th_t5, "A-T5-alerte", T5.prio, t5_alerte, NULL);
    for (long i = 0; i < T4_POOL; i++) {
        char nom[16];
        snprintf(nom, sizeof nom, "A-T4-pool%ld", i + 1);
        rc |= rt_creer_thread(&th_t4[i], nom, T4.prio, t4_allocation, (void *)(i + 1));
    }
    rc |= rt_creer_thread(&th_t1, "A-T1-vols", T1.prio, tache_boucle_periodique, &per_t1);
    rc |= rt_creer_thread(&th_t0, "A-T0-acquis", T0.prio, t0_acquisition, NULL);
    return rc ? -1 : 0;
}

void noeud_a_recevoir(const msg_t *m)
{
    if (m->type == MSG_GATE_REQ && file_deposer(&file_t4, m, mono_ns()) != 0)
        journal_ecrire("A", "file de T4 pleine : %s perdu", m->id);
}

int noeud_a_injection_terminee(void)
{
    return atomic_load(&injection);
}

void noeud_a_arreter(void)
{
    int fd = atomic_load(&fd_session);
    if (fd >= 0)
        shutdown(fd, SHUT_RDWR);                  /* debloque recv() de T0 */
    fd = atomic_load(&fd_ecoute);
    if (fd >= 0)
        shutdown(fd, SHUT_RDWR);                  /* debloque accept() de T0 */
    file_fermer(&file_t4);
    file_fermer(&file_t5);
}

void noeud_a_attendre(void)
{
    pthread_join(th_t0, NULL);
    pthread_join(th_t1, NULL);
    pthread_join(th_t5, NULL);
    for (int i = 0; i < T4_POOL; i++)
        pthread_join(th_t4[i], NULL);
}

void noeud_a_etat_portes(char *sortie, size_t taille)
{
    gates_etat(sortie, taille);
}

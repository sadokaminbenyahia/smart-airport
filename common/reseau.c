/*
 * reseau.c - liaisons TCP entre noeuds (voir reseau.h).
 */
#include "reseau.h"

#include "file.h"
#include "horloge.h"
#include "journal.h"
#include "net.h"
#include "rt.h"

#include <errno.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    char            nom;
    char            hote[64];
    int             port;
    int             sortant;          /* 1 : je me connecte a lui ; 0 : il se connecte a moi */
    int             attendu;          /* pair de la spec (A, C, D), pas un banc d'essai */
    char            nom_file[12];
    pthread_mutex_t m;                /* fd et compteurs */
    int             fd;
    int             deja;             /* a deja ete connecte */
    file_t          sortie;
    pthread_t       th_envoi, th_lien;
    int             th_lien_lance;
    long            envoyes, recus, perdus_file, perdus_deconnecte, erreurs_envoi, connexions;
    long            sondes;
    long            freinages;        /* endormissements du thread de reception (plafond) */
    int64_t         cpu_reception_ns, cpu_envoi_ns;
    int             nb_rtt;
    int64_t         rtt[RESEAU_SONDES_MAX];
} pair_t;

static pair_t          pairs[RESEAU_PAIRS_MAX];
static atomic_int      nb_pairs = 0;
static pthread_mutex_t verrou_pairs;
static char            moi;
static reseau_livrer_t livrer;
static int             sonde_ms;
static int             port_ecoute = -1;
static atomic_int      arret = 0;
static atomic_int      fd_ecoute = -1;
static atomic_int      liens_actifs = 0;
static atomic_long     compteur_id = 0;
static pthread_t       th_ecoute, th_sonde;
static int             ecoute_lancee = 0, sonde_lancee = 0;

static pair_t *pair_de(char nom)
{
    int n = atomic_load(&nb_pairs);
    for (int i = 0; i < n; i++)
        if (pairs[i].nom == nom)
            return &pairs[i];
    return NULL;
}

static void *envoi(void *arg);

/* Ajoute un pair (sous verrou_pairs) ; demarre son thread d'envoi si demarrer. */
static pair_t *ajouter(char nom, const char *hote, int port, int sortant, int attendu, int demarrer)
{
    int n = atomic_load(&nb_pairs);
    if (n >= RESEAU_PAIRS_MAX)
        return NULL;
    pair_t *p = &pairs[n];
    memset(p, 0, sizeof *p);
    p->nom = nom;
    snprintf(p->hote, sizeof p->hote, "%s", hote ? hote : "");
    p->port = port;
    p->sortant = sortant;
    p->attendu = attendu;
    p->fd = -1;
    snprintf(p->nom_file, sizeof p->nom_file, "vers %c", nom);
    rt_mutex_init(&p->m);
    if (file_init(&p->sortie, p->nom_file) != 0)
        return NULL;
    if (demarrer && rt_creer_thread(&p->th_envoi, NULL, RESEAU_PRIO_ENVOI, envoi, p) != 0)
        return NULL;
    atomic_store(&nb_pairs, n + 1);
    return p;
}

static void configurer_socket(int fd)
{
    struct timeval tv = { .tv_sec = 0, .tv_usec = 100000 };   /* envoi bloque au plus 100 ms */
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
}

static void nouvel_id(char *id, size_t taille, const char *genre)
{
    snprintf(id, taille, "%c-%s%05ld", moi, genre, atomic_fetch_add(&compteur_id, 1) + 1);
}

static void preparer_ping(msg_t *m, char dest, int presentation)
{
    char id[MSG_ID_MAX], sc[16], d[2] = { dest, '\0' }, o[2] = { moi, '\0' };
    nouvel_id(id, sizeof id, "P");
    horloge_scenario_texte(sc, sizeof sc);
    msg_init(m, MSG_PING, id, o, d, sc);
    msg_ajouter_booleen(m, "presentation", presentation);
    m->t_mono_ns = mono_ns();
}

/* ---------- envoi ---------- */

static int envoyer_maintenant(pair_t *p, const msg_t *m)
{
    char ligne[MSG_LIGNE_MAX];
    if (msg_vers_json(m, ligne, sizeof ligne) < 0)
        return -1;
    pthread_mutex_lock(&p->m);
    int rc = -2;
    if (p->fd >= 0)
        rc = net_envoyer_ligne(p->fd, ligne);
    if (rc == 0)
        p->envoyes++;
    else if (rc == -2)
        p->perdus_deconnecte++;
    else
        p->erreurs_envoi++;
    pthread_mutex_unlock(&p->m);
    return rc;
}

static int64_t cpu_thread_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

static void *envoi(void *arg)
{
    pair_t *p = arg;
    evt_t e;
    while (file_retirer(&p->sortie, &e) == 0)
        envoyer_maintenant(p, &e.msg);
    int64_t cpu = cpu_thread_ns();
    pthread_mutex_lock(&p->m);
    p->cpu_envoi_ns = cpu;
    pthread_mutex_unlock(&p->m);
    return NULL;
}

/* ---------- reception ---------- */

static void traiter(pair_t *p, const msg_t *m, int64_t t_recu)
{
    pthread_mutex_lock(&p->m);
    p->recus++;
    pthread_mutex_unlock(&p->m);

    if (m->type == MSG_PING) {                     /* PONG tout de suite, sans tache */
        msg_t r;
        char id[MSG_ID_MAX], d[2] = { p->nom, '\0' }, o[2] = { moi, '\0' };
        double seq;
        nouvel_id(id, sizeof id, "Q");
        msg_init(&r, MSG_PONG, id, o, d, m->t_scenario);
        msg_ajouter_texte(&r, "ping", m->id);
        msg_ajouter_nombre(&r, "t_ping_ns", (double)m->t_mono_ns);
        msg_ajouter_nombre(&r, "t_recu_ns", (double)t_recu);
        if (msg_nombre(m, "seq", &seq) == 0)
            msg_ajouter_nombre(&r, "seq", seq);
        r.t_mono_ns = mono_ns();
        if (file_deposer(&p->sortie, &r, r.t_mono_ns) != 0) {
            pthread_mutex_lock(&p->m);
            p->perdus_file++;
            pthread_mutex_unlock(&p->m);
        }
        return;
    }
    if (m->type == MSG_PONG) {                     /* reponse a une de nos sondes */
        double t_ping;
        if (msg_nombre(m, "t_ping_ns", &t_ping) == 0 && t_ping > 0) {
            pthread_mutex_lock(&p->m);
            if (p->nb_rtt < RESEAU_SONDES_MAX)
                p->rtt[p->nb_rtt++] = t_recu - (int64_t)t_ping;
            pthread_mutex_unlock(&p->m);
        }
        return;
    }
    horloge_scenario_avancer(scenario_secondes(m->t_scenario), m->t_mono_ns);
    livrer(m);
}

/* Lit les lignes jusqu'a la fin de la connexion, au plus RESEAU_DEBIT_MAX par seconde.
 * GCRA : tat est la date theorique du prochain message au rythme plafond ; un message qui
 * arrive plus de RESEAU_RAFALE intervalles en avance attend (la socket n'est plus lue). */
static void recevoir(pair_t *p, net_lecteur_t *l)
{
    char ligne[MSG_LIGNE_MAX], erreur[128];
    const int64_t intervalle = 1000000000LL / RESEAU_DEBIT_MAX;
    const int64_t tolerance = RESEAU_RAFALE * intervalle;
    int64_t tat = mono_ns(), cpu0 = cpu_thread_ns();
    long freins = 0;
    for (;;) {
        ssize_t n = net_lire_ligne(l, ligne, sizeof ligne);
        if (n < 0)
            break;
        if (n == 0)
            continue;
        int64_t t_recu = mono_ns();
        msg_t m;
        if (msg_depuis_json(ligne, &m, erreur, sizeof erreur) != 0) {
            journal_ecrire("NET", "message de %c rejete : %s", p->nom, erreur);
            continue;
        }
        traiter(p, &m, t_recu);

        int64_t t = mono_ns();
        if (tat < t)
            tat = t;
        tat += intervalle;
        if (tat - t > tolerance) {                 /* trop vite : on laisse TCP freiner */
            freins++;
            rt_attendre_jusqu_a(tat - tolerance);
        }
    }
    int64_t cpu = cpu_thread_ns() - cpu0;
    pthread_mutex_lock(&p->m);
    p->cpu_reception_ns += cpu;
    p->freinages += freins;
    pthread_mutex_unlock(&p->m);
}

static void attacher(pair_t *p, int fd)
{
    pthread_mutex_lock(&p->m);
    int ancien = p->fd;
    p->fd = fd;
    p->deja = 1;
    p->connexions++;
    long n = p->connexions;
    pthread_mutex_unlock(&p->m);
    if (ancien >= 0)
        shutdown(ancien, SHUT_RDWR);               /* l'ancien lien se termine seul */
    journal_ecrire("NET", "liaison avec %c etablie%s", p->nom, n > 1 ? " (reconnexion)" : "");
}

static void detacher(pair_t *p, int fd)
{
    pthread_mutex_lock(&p->m);
    int etait = p->fd == fd;
    if (etait)
        p->fd = -1;
    pthread_mutex_unlock(&p->m);
    close(fd);
    if (etait && !atomic_load(&arret))
        journal_ecrire("NET", "liaison avec %c perdue", p->nom);
}

/* Cote qui se connecte : connexion, presentation, reception ; recommence apres une coupure. */
static void *lien_sortant(void *arg)
{
    pair_t *p = arg;
    while (!atomic_load(&arret)) {
        int fd = net_connecter(p->hote, p->port);
        if (fd < 0) {
            rt_attendre_jusqu_a(mono_ns() + MS(RESEAU_RECONNEXION_MS));
            continue;
        }
        configurer_socket(fd);
        msg_t hello;
        char ligne[MSG_LIGNE_MAX];
        preparer_ping(&hello, p->nom, 1);
        if (msg_vers_json(&hello, ligne, sizeof ligne) < 0 || net_envoyer_ligne(fd, ligne) != 0) {
            close(fd);
            continue;
        }
        attacher(p, fd);
        net_lecteur_t l;
        net_lecteur_init(&l, fd);
        recevoir(p, &l);
        detacher(p, fd);
    }
    return NULL;
}

/* Cote qui accepte : la presentation dit qui parle. */
static void *lien_accepte(void *arg)
{
    int fd = (int)(intptr_t)arg;
    net_lecteur_t l;
    char ligne[MSG_LIGNE_MAX], erreur[128];
    msg_t m;
    net_lecteur_init(&l, fd);
    configurer_socket(fd);
    ssize_t n = net_lire_ligne(&l, ligne, sizeof ligne);
    int64_t t_recu = mono_ns();
    pair_t *p = NULL;
    if (n > 0 && msg_depuis_json(ligne, &m, erreur, sizeof erreur) == 0 && m.type == MSG_PING &&
        m.origine[0] && m.origine[0] != moi) {
        pthread_mutex_lock(&verrou_pairs);
        p = pair_de(m.origine[0]);
        if (!p)                                    /* banc d'essai : pair inconnu de la spec */
            p = ajouter(m.origine[0], NULL, 0, 0, 0, 1);
        pthread_mutex_unlock(&verrou_pairs);
    }
    if (!p || p->sortant) {
        journal_ecrire("NET", "connexion refusee : presentation absente ou pair inattendu");
        close(fd);
        atomic_fetch_sub(&liens_actifs, 1);
        return NULL;
    }
    attacher(p, fd);
    traiter(p, &m, t_recu);                        /* PONG de la presentation */
    recevoir(p, &l);
    detacher(p, fd);
    atomic_fetch_sub(&liens_actifs, 1);
    return NULL;
}

static void *ecoute(void *arg)
{
    (void)arg;
    for (;;) {
        int fd = net_accepter(atomic_load(&fd_ecoute), NULL, 0);
        if (fd < 0) {
            if (atomic_load(&arret) || errno == EBADF || errno == EINVAL)
                break;
            continue;
        }
        if (atomic_load(&arret)) {
            close(fd);
            break;
        }
        pthread_t th;
        atomic_fetch_add(&liens_actifs, 1);
        if (rt_creer_thread(&th, "NET-lien", RESEAU_PRIO_RECEPTION, lien_accepte,
                            (void *)(intptr_t)fd) != 0) {
            atomic_fetch_sub(&liens_actifs, 1);
            close(fd);
            continue;
        }
        pthread_detach(th);
    }
    return NULL;
}

static void *sonde(void *arg)
{
    (void)arg;
    int64_t prochain = mono_ns() + MS(sonde_ms);
    while (!atomic_load(&arret)) {
        rt_attendre_jusqu_a(prochain);
        prochain += MS(sonde_ms);
        int n = atomic_load(&nb_pairs);
        for (int i = 0; i < n; i++) {
            pair_t *p = &pairs[i];
            if (!p->sortant)                       /* chaque liaison est sondee d'un seul cote */
                continue;
            pthread_mutex_lock(&p->m);
            int connecte = p->fd >= 0;
            pthread_mutex_unlock(&p->m);
            if (!connecte)
                continue;
            msg_t m;
            preparer_ping(&m, p->nom, 0);
            if (file_deposer(&p->sortie, &m, m.t_mono_ns) == 0) {
                pthread_mutex_lock(&p->m);
                p->sondes++;
                pthread_mutex_unlock(&p->m);
            }
        }
    }
    return NULL;
}

/* ---------- interface ---------- */

int reseau_init(char nom, const char *spec, reseau_livrer_t fn, int sonde)
{
    moi = nom;
    livrer = fn;
    sonde_ms = sonde;
    rt_mutex_init(&verrou_pairs);
    char copie[256];
    snprintf(copie, sizeof copie, "%s", spec);
    for (char *s = NULL, *e = strtok_r(copie, ",", &s); e; e = strtok_r(NULL, ",", &s)) {
        char lettre, hote[64];
        int port;
        if (sscanf(e, " %c=%63[^:]:%d", &lettre, hote, &port) != 3 || port <= 0 || port > 65535)
            return -1;
        if (lettre == moi)
            port_ecoute = port;
        else if (!ajouter(lettre, hote, port, lettre < moi, 1, 0))
            return -1;
    }
    return port_ecoute > 0 ? 0 : -1;
}

int reseau_demarrer(void)
{
    int fd = net_ecouter(port_ecoute);
    if (fd < 0) {
        fprintf(stderr, "reseau : port %d indisponible\n", port_ecoute);
        return -1;
    }
    atomic_store(&fd_ecoute, fd);
    int rc = rt_creer_thread(&th_ecoute, "NET-ecoute", RESEAU_PRIO_RECEPTION, ecoute, NULL);
    ecoute_lancee = rc == 0;
    int n = atomic_load(&nb_pairs);
    for (int i = 0; i < n; i++) {
        pair_t *p = &pairs[i];
        char nom[16];
        snprintf(nom, sizeof nom, "NET-envoi-%c", p->nom);
        rc |= rt_creer_thread(&p->th_envoi, nom, RESEAU_PRIO_ENVOI, envoi, p);
        if (p->sortant) {
            snprintf(nom, sizeof nom, "NET-lien-%c", p->nom);
            int r = rt_creer_thread(&p->th_lien, nom, RESEAU_PRIO_RECEPTION, lien_sortant, p);
            p->th_lien_lance = r == 0;
            rc |= r;
        }
    }
    if (sonde_ms > 0) {
        int r = rt_creer_thread(&th_sonde, "NET-sonde", RESEAU_PRIO_SONDE, sonde, NULL);
        sonde_lancee = r == 0;
        rc |= r;
    }
    return rc ? -1 : 0;
}

int reseau_attendre_pairs(int delai_ms)
{
    int64_t limite = mono_ns() + MS(delai_ms);
    for (;;) {
        int ok = 1, n = atomic_load(&nb_pairs);
        for (int i = 0; i < n; i++) {
            pthread_mutex_lock(&pairs[i].m);
            if (pairs[i].attendu && pairs[i].fd < 0)
                ok = 0;
            pthread_mutex_unlock(&pairs[i].m);
        }
        if (ok)
            return 0;
        if (mono_ns() >= limite)
            return -1;
        rt_attendre_jusqu_a(mono_ns() + MS(10));
    }
}

int reseau_envoyer(char dest, const msg_t *m)
{
    pair_t *p = pair_de(dest);
    if (!p)
        return -1;
    if (file_deposer(&p->sortie, m, mono_ns()) != 0) {
        pthread_mutex_lock(&p->m);
        p->perdus_file++;
        pthread_mutex_unlock(&p->m);
        return -1;
    }
    return 0;
}

int reseau_pair_perdu(char nom)
{
    pair_t *p = pair_de(nom);
    if (!p)
        return 0;
    pthread_mutex_lock(&p->m);
    int perdu = p->deja && p->fd < 0;
    pthread_mutex_unlock(&p->m);
    return perdu;
}

void reseau_arreter(void)
{
    atomic_store(&arret, 1);
    int fd = atomic_load(&fd_ecoute);
    if (fd >= 0)
        shutdown(fd, SHUT_RDWR);                   /* debloque accept() */
    int n = atomic_load(&nb_pairs);
    for (int i = 0; i < n; i++) {
        pthread_mutex_lock(&pairs[i].m);
        if (pairs[i].fd >= 0)
            shutdown(pairs[i].fd, SHUT_RDWR);      /* debloque recv() */
        pthread_mutex_unlock(&pairs[i].m);
        file_fermer(&pairs[i].sortie);
    }
}

void reseau_attendre(void)
{
    if (ecoute_lancee)
        pthread_join(th_ecoute, NULL);
    int fd = atomic_exchange(&fd_ecoute, -1);
    if (fd >= 0)
        close(fd);
    if (sonde_lancee)
        pthread_join(th_sonde, NULL);
    int n = atomic_load(&nb_pairs);
    for (int i = 0; i < n; i++) {
        pthread_join(pairs[i].th_envoi, NULL);
        if (pairs[i].th_lien_lance)
            pthread_join(pairs[i].th_lien, NULL);
    }
    for (int k = 0; k < 200 && atomic_load(&liens_actifs) > 0; k++)
        rt_attendre_jusqu_a(mono_ns() + MS(10));   /* liens acceptes, detaches */
}

static int comparer(const void *a, const void *b)
{
    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;
    return (x > y) - (x < y);
}

void reseau_bilan(FILE *f)
{
    fprintf(f, "| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | "
               "Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | "
               "C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | "
               "Max (ms) |\n");
    fprintf(f, "|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n");
    int n = atomic_load(&nb_pairs);
    for (int i = 0; i < n; i++) {
        pair_t *p = &pairs[i];
        pthread_mutex_lock(&p->m);
        int k = p->nb_rtt;
        int64_t *t = k ? malloc(sizeof *t * (size_t)k) : NULL;
        if (t)
            memcpy(t, p->rtt, sizeof *t * (size_t)k);
        double c_rec = p->recus ? p->cpu_reception_ns / 1e3 / (double)p->recus : 0;
        double c_env = p->envoyes ? p->cpu_envoi_ns / 1e3 / (double)p->envoyes : 0;
        fprintf(f, "| %c | %s | %ld | %ld | %ld | %ld | %ld | %ld | %ld | %.1f | %.1f | %ld |",
                p->nom, p->sortant ? "sortante (je me connecte)" : "entrante", p->connexions,
                p->envoyes, p->recus, p->perdus_file, p->perdus_deconnecte, p->erreurs_envoi,
                p->freinages, c_rec, c_env, p->sondes);
        pthread_mutex_unlock(&p->m);
        if (t) {
            qsort(t, (size_t)k, sizeof *t, comparer);
            size_t c99 = (size_t)((k - 1) * 0.99 + 0.5);
            fprintf(f, " %.3f | %.3f | %.3f |\n", t[k / 2] / 1e6, t[c99] / 1e6, t[k - 1] / 1e6);
            free(t);
        } else {
            fprintf(f, " — | — | — |\n");
        }
    }
}

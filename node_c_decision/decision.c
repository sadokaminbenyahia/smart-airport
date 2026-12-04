/*
 * decision.c - noeud C : tache T8, delai maximal sur l'IA, regle de repli.
 *
 * Attente bornee d'une reponse (RISK de B, GATE_ACK de A) : un semaphore poste par le
 * thread qui recoit la reponse, attendu avec sem_clockwait(CLOCK_MONOTONIC, date absolue).
 * sem_clockwait est la variante de sem_timedwait qui prend l'horloge en parametre :
 * sem_timedwait mesure sur CLOCK_REALTIME, qu'un reglage d'heure peut faire sauter.
 *
 * Les reponses portent l'identifiant de la requete ("requete"). Une reponse arrivee apres
 * l'echeance est ignoree : elle ne peut pas etre prise pour la reponse de la requete suivante.
 */
#include "noeud_c.h"

#include "config.h"
#include "file.h"
#include "horloge.h"
#include "journal.h"
#include "net.h"
#include "routage.h"
#include "rt.h"

#include <errno.h>
#include <math.h>
#include <semaphore.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SUIVIS_MAX    16
#define DECISIONS_MAX 64

tache_t T8;

static file_t       file_t8;
static pthread_t    th_t8;
static bande_mode_t bande_mode = BANDE_GUIDEE;

/* ---------- attente bornee d'une reponse ---------- */

typedef struct {
    pthread_mutex_t m;
    sem_t           sem;
    char            id[MSG_ID_MAX];
    int             actif;
    msg_t           rep;
} attente_t;

static attente_t att_ia, att_porte;

static void attente_init(attente_t *a)
{
    rt_mutex_init(&a->m);
    sem_init(&a->sem, 0, 0);
    a->actif = 0;
}

static void attente_armer(attente_t *a, const char *id)
{
    pthread_mutex_lock(&a->m);
    while (sem_trywait(&a->sem) == 0)
        ;                                        /* jeton perime d'une reponse a la limite */
    snprintf(a->id, sizeof a->id, "%s", id);
    a->actif = 1;
    pthread_mutex_unlock(&a->m);
}

static void attente_deposer(attente_t *a, const msg_t *m)
{
    const char *req = msg_texte(m, "requete");
    pthread_mutex_lock(&a->m);
    if (a->actif && req && strcmp(req, a->id) == 0) {
        a->rep = *m;
        a->actif = 0;
        pthread_mutex_unlock(&a->m);
        sem_post(&a->sem);
        return;
    }
    pthread_mutex_unlock(&a->m);
    journal_ecrire("C", "reponse %s %s arrivee trop tard : ignoree", msg_type_nom(m->type), m->id);
}

/* Attend jusqu'a la date absolue limite ; 0 si la reponse est la, -1 sinon. */
static int attente_attendre(attente_t *a, int64_t limite, msg_t *rep)
{
    struct timespec ts = rt_timespec(limite);
    int rc;
    while ((rc = sem_clockwait(&a->sem, CLOCK_MONOTONIC, &ts)) != 0 && errno == EINTR)
        ;
    pthread_mutex_lock(&a->m);
    int arrivee = (rc == 0) || !a->actif;        /* postee juste a l'echeance : on la garde */
    a->actif = 0;
    if (arrivee)
        *rep = a->rep;
    pthread_mutex_unlock(&a->m);
    if (rc != 0 && arrivee)
        sem_trywait(&a->sem);
    return arrivee ? 0 : -1;
}

/* ---------- connexion au noeud B ---------- */

static const char     *ia_hote;
static int             ia_port;
static int             ia_fd = -1;
static pthread_mutex_t ia_verrou;
static pthread_t       th_ia;
static int             th_ia_lance = 0;

static void *ia_reception(void *arg)
{
    int fd = (int)(intptr_t)arg;
    net_lecteur_t l;
    char ligne[MSG_LIGNE_MAX], erreur[128];
    net_lecteur_init(&l, fd);
    for (;;) {
        ssize_t n = net_lire_ligne(&l, ligne, sizeof ligne);
        if (n < 0)
            break;
        if (n == 0)
            continue;
        msg_t m;
        if (msg_depuis_json(ligne, &m, erreur, sizeof erreur) != 0)
            journal_ecrire("C", "reponse de B rejetee : %s", erreur);
        else if (m.type == MSG_RISK)
            attente_deposer(&att_ia, &m);
    }
    pthread_mutex_lock(&ia_verrou);
    if (ia_fd == fd)
        ia_fd = -1;
    pthread_mutex_unlock(&ia_verrou);
    close(fd);
    journal_ecrire("C", "connexion au noeud B fermee");
    return NULL;
}

/* Connexion a B si elle n'existe pas ; 0 si connecte. */
static int ia_connecter(void)
{
    if (!ia_hote)
        return -1;
    pthread_mutex_lock(&ia_verrou);
    if (ia_fd >= 0) {
        pthread_mutex_unlock(&ia_verrou);
        return 0;
    }
    int fd = net_connecter(ia_hote, ia_port);
    if (fd >= 0) {
        if (th_ia_lance)
            pthread_join(th_ia, NULL);             /* l'ancien recepteur est termine */
        ia_fd = fd;
        th_ia_lance = rt_creer_thread(&th_ia, "C-ia-recep", 88, ia_reception,
                                      (void *)(intptr_t)fd) == 0;
        journal_ecrire("C", "connecte au noeud B (%s:%d)", ia_hote, ia_port);
    }
    pthread_mutex_unlock(&ia_verrou);
    return fd >= 0 ? 0 : -1;
}

static int ia_envoyer(msg_t *m)
{
    char ligne[MSG_LIGNE_MAX];
    m->t_mono_ns = mono_ns();
    if (msg_vers_json(m, ligne, sizeof ligne) < 0)
        return -1;
    pthread_mutex_lock(&ia_verrou);
    int rc = ia_fd >= 0 ? net_envoyer_ligne(ia_fd, ligne) : -1;
    pthread_mutex_unlock(&ia_verrou);
    return rc;
}

/* ---------- etat du noeud C (touche par T8 seul) ---------- */

typedef struct {
    char   vol[8];
    int    retard_min;
    int    arrivee_estimee;
    char   porte[8];
    int    prioritaire;
    int    evalue;
} suivi_t;

typedef struct {
    char   vol[8], cause[12], source[40], porte[8];
    double risque;
    int    prioritaire, bande;
    double attente_ia_ms, r_t8_ms, bout_en_bout_ms;
    char   heure[12];
} decision_t;

static suivi_t    suivis[SUIVIS_MAX];
static int        nb_suivis;
static double     attente_securite = -1;     /* minutes, publie par D */
static decision_t decisions[DECISIONS_MAX];
static int        nb_decisions;

static suivi_t *suivi(const char *vol)
{
    for (int i = 0; i < nb_suivis; i++)
        if (strcmp(suivis[i].vol, vol) == 0)
            return &suivis[i];
    if (nb_suivis >= SUIVIS_MAX)
        return NULL;
    suivi_t *s = &suivis[nb_suivis++];
    memset(s, 0, sizeof *s);
    snprintf(s->vol, sizeof s->vol, "%s", vol);
    return s;
}

static int64_t min64(int64_t a, int64_t b) { return a < b ? a : b; }

/* ---------- T8 : evaluation d'un vol ---------- */

static void evaluer(suivi_t *s, const char *cause, int besoin_porte, int64_t liberation, double t_recu)
{
    const programme_vol_t *p = config_vol(s->vol);
    if (!p) {
        journal_ecrire("T8", "%s absent du programme", s->vol);
        return;
    }
    int64_t echeance = liberation + T8.deadline_ns;

    /* 1. Porte : demandee a A, seul proprietaire des portes. */
    if (besoin_porte) {
        msg_t req, ack;
        routage_init_msg(&req, MSG_GATE_REQ, 'C', "A");
        msg_ajouter_texte(&req, "vol", s->vol);
        msg_ajouter_booleen(&req, "prioritaire", s->prioritaire);
        attente_armer(&att_porte, req.id);
        routage_envoyer(&req);
        int64_t limite = min64(mono_ns() + MS(PORTE_DELAI_MS), echeance - MS(10));
        double accepte = 0;
        if (attente_attendre(&att_porte, limite, &ack) == 0 &&
            msg_nombre(&ack, "accepte", &accepte) == 0 && accepte != 0) {
            snprintf(s->porte, sizeof s->porte, "%s", msg_texte(&ack, "porte"));
        } else {
            s->porte[0] = '\0';
            journal_ecrire("T8", "%s : aucune porte obtenue a temps", s->vol);
        }
    }

    /* 2. Risque : conseil de l'IA dans un delai borne, sinon regle de repli. */
    const char *porte_calcul = s->porte[0] ? s->porte : p->porte;
    double marge = (p->depart_suivant - s->arrivee_estimee) / 60.0;
    double distance = graphe_distance(&g_config.graphe, porte_calcul, p->porte_depart);
    double attente = attente_securite >= 0 ? attente_securite
                   : g_config.nb_zones ? g_config.zones[0].personnes / g_config.zones[0].debit_par_min : 0;

    double risque = -1;
    char source[40];
    int64_t debut_ia = mono_ns();
    int64_t limite = min64(debut_ia + MS(IA_DELAI_MS), echeance - MS(30));
    if (limite <= debut_ia) {
        snprintf(source, sizeof source, "repli (plus de temps pour l'IA)");
    } else if (ia_connecter() != 0) {
        snprintf(source, sizeof source, "repli (IA injoignable)");
    } else {
        msg_t req, rep;
        routage_init_msg(&req, MSG_PREDICT_REQ, 'C', "B");
        msg_ajouter_texte(&req, "vol", s->vol);
        msg_ajouter_nombre(&req, "retard_min", s->retard_min);
        msg_ajouter_nombre(&req, "correspondances", p->correspondances);
        msg_ajouter_nombre(&req, "marge_min", marge);
        msg_ajouter_nombre(&req, "distance_m", distance);
        msg_ajouter_nombre(&req, "attente_securite_min", attente);
        msg_ajouter_nombre(&req, "heure", s->arrivee_estimee / 3600.0);
        attente_armer(&att_ia, req.id);
        if (ia_envoyer(&req) != 0) {
            snprintf(source, sizeof source, "repli (envoi a l'IA impossible)");
        } else if (attente_attendre(&att_ia, limite, &rep) != 0) {
            snprintf(source, sizeof source, "repli (delai IA depasse)");
        } else if (msg_texte(&rep, "erreur")) {
            snprintf(source, sizeof source, "repli (IA : %.24s)", msg_texte(&rep, "erreur"));
        } else {
            double prio = 0;
            msg_nombre(&rep, "risque", &risque);
            msg_nombre(&rep, "prioritaire", &prio);
            s->prioritaire = prio != 0;
            snprintf(source, sizeof source, "IA");
        }
    }
    double attente_ia_ms = (double)(mono_ns() - debut_ia) / 1e6;
    if (risque < 0)                                     /* regle deterministe, prouvable */
        s->prioritaire = p->correspondances > REPLI_CORRESPONDANCES && marge < REPLI_MARGE_MIN;
    s->evalue = 1;

    /* Bande IA : seule chose que le risque reordonne. T8 et la bande haute n'en dependent pas. */
    int bande = bande_ia_priorite(risque, bande_mode);

    /* 3. Groupe en correspondance : confie a D (chemin, bus, notification). */
    msg_t g;
    routage_init_msg(&g, MSG_GROUP_REQ, 'C', "D");
    msg_ajouter_texte(&g, "vol", s->vol);
    msg_ajouter_texte(&g, "porte", porte_calcul);
    msg_ajouter_texte(&g, "porte_depart", p->porte_depart);
    msg_ajouter_nombre(&g, "nombre", p->correspondances);
    msg_ajouter_booleen(&g, "prioritaire", s->prioritaire);
    msg_ajouter_nombre(&g, "risque", risque);
    msg_ajouter_nombre(&g, "bande", bande);
    msg_ajouter_nombre(&g, "arrivee_estimee", s->arrivee_estimee);
    msg_ajouter_nombre(&g, "t_recu_ns", t_recu);
    routage_envoyer(&g);

    /* 4. Decision, avec ses temps de reponse. */
    int64_t fin = mono_ns();
    double r_ms = (double)(fin - liberation) / 1e6;
    double e2e_ms = t_recu > 0 ? ((double)fin - t_recu) / 1e6 : r_ms;

    msg_t d;
    char json[MSG_LIGNE_MAX];
    routage_init_msg(&d, MSG_DECISION, 'C', "J");
    msg_ajouter_texte(&d, "vol", s->vol);
    msg_ajouter_texte(&d, "cause", cause);
    msg_ajouter_texte(&d, "source", source);
    msg_ajouter_nombre(&d, "risque", risque >= 0 ? round(risque * 1000) / 1000 : -1);
    msg_ajouter_booleen(&d, "prioritaire", s->prioritaire);
    msg_ajouter_nombre(&d, "bande", bande);
    msg_ajouter_texte(&d, "porte", porte_calcul);
    msg_ajouter_texte(&d, "porte_depart", p->porte_depart);
    msg_ajouter_nombre(&d, "marge_min", marge);
    msg_ajouter_nombre(&d, "attente_ia_ms", round(attente_ia_ms * 1000) / 1000);
    msg_ajouter_nombre(&d, "r_t8_ms", round(r_ms * 1000) / 1000);
    msg_ajouter_nombre(&d, "bout_en_bout_ms", round(e2e_ms * 1000) / 1000);
    d.t_mono_ns = fin;
    msg_vers_json(&d, json, sizeof json);

    char risque_txt[16];
    if (risque >= 0)
        snprintf(risque_txt, sizeof risque_txt, "%.3f", risque);
    else
        snprintf(risque_txt, sizeof risque_txt, "—");
    journal_ecrire("T8", "DECISION %s (%s) : porte %s, risque %s [%s], %s, bande IA %d, "
                   "T8 %.3f ms, bout en bout %.3f ms", s->vol, cause, porte_calcul, risque_txt,
                   source, s->prioritaire ? "PRIORITAIRE" : "normal", bande, r_ms, e2e_ms);
    journal_ecrire("T8", "%s", json);

    if (nb_decisions < DECISIONS_MAX) {
        decision_t *x = &decisions[nb_decisions++];
        snprintf(x->vol, sizeof x->vol, "%s", s->vol);
        snprintf(x->cause, sizeof x->cause, "%s", cause);
        snprintf(x->source, sizeof x->source, "%s", source);
        snprintf(x->porte, sizeof x->porte, "%s", porte_calcul);
        horloge_scenario_texte(x->heure, sizeof x->heure);
        x->risque = risque;
        x->prioritaire = s->prioritaire;
        x->bande = bande;
        x->attente_ia_ms = attente_ia_ms;
        x->r_t8_ms = r_ms;
        x->bout_en_bout_ms = e2e_ms;
    }
}

static void traiter_event(const evt_t *e)
{
    const msg_t *m = &e->msg;
    const char *st = msg_texte(m, "sous_type");
    double t_recu = 0, v;
    msg_nombre(m, "t_recu_ns", &t_recu);
    if (!st) {
        journal_ecrire("T8", "EVENT %s sans sous_type", m->id);
        return;
    }

    if (strcmp(st, "file") == 0) {               /* attente a la securite publiee par D */
        if (msg_nombre(m, "attente_min", &v) != 0)
            return;
        double ancienne = attente_securite;
        attente_securite = v;
        journal_ecrire("T8", "attente a la securite : %.1f min", v);
        if (ancienne >= 0 && fabs(v - ancienne) >= 2.0)
            for (int i = 0; i < nb_suivis; i++)    /* le risque des groupes suivis a change */
                if (suivis[i].evalue)
                    evaluer(&suivis[i], "file", 0, e->t_depot, t_recu);
        return;
    }

    const char *vol = msg_texte(m, "vol");
    suivi_t *s = vol ? suivi(vol) : NULL;
    if (!s) {
        journal_ecrire("T8", "EVENT %s : vol absent ou trop de vols suivis", m->id);
        return;
    }
    if (msg_nombre(m, "retard_min", &v) == 0)
        s->retard_min = (int)v;
    if (msg_nombre(m, "arrivee_estimee", &v) == 0)
        s->arrivee_estimee = (int)v;
    const char *porte = msg_texte(m, "porte");
    snprintf(s->porte, sizeof s->porte, "%s", porte ? porte : "");
    evaluer(s, st, s->porte[0] == '\0', e->t_depot, t_recu);
}

static void *t8_decision(void *arg)
{
    (void)arg;
    evt_t e;
    while (file_retirer(&file_t8, &e) == 0) {
        int64_t cpu = rt_cpu_thread_ns();
        traiter_event(&e);
        tache_job_fin(&T8, e.t_depot, cpu);
    }
    return NULL;
}

/* ---------- cycle de vie ---------- */

int noeud_c_init(const char *hote, int port)
{
    ia_hote = hote;
    ia_port = port;
    rt_mutex_init(&ia_verrou);
    attente_init(&att_ia);
    attente_init(&att_porte);
    tache_init(&T8, "T8", "Décision (attente IA comprise)", 'C', TACHE_SPORADIQUE, 70, 2, 100, 250, 1);
    return file_init(&file_t8, "T8");
}

void noeud_c_bande(bande_mode_t mode)
{
    bande_mode = mode;
}

int noeud_c_demarrer(void)
{
    if (ia_hote && ia_connecter() != 0)
        journal_ecrire("C", "noeud B injoignable (%s:%d) : repli tant qu'il ne repond pas",
                       ia_hote, ia_port);
    return rt_creer_thread(&th_t8, "C-T8-decision", T8.prio, t8_decision, NULL);
}

void noeud_c_recevoir(const msg_t *m)
{
    switch (m->type) {
    case MSG_EVENT:
        if (file_deposer(&file_t8, m, mono_ns()) != 0)
            journal_ecrire("C", "file de T8 pleine : %s perdu", m->id);
        break;
    case MSG_RISK:
        attente_deposer(&att_ia, m);
        break;
    case MSG_GATE_ACK:
        attente_deposer(&att_porte, m);
        break;
    default:
        break;
    }
}

void noeud_c_arreter(void)
{
    file_fermer(&file_t8);
    pthread_mutex_lock(&ia_verrou);
    if (ia_fd >= 0)
        shutdown(ia_fd, SHUT_RDWR);
    pthread_mutex_unlock(&ia_verrou);
}

void noeud_c_attendre(void)
{
    pthread_join(th_t8, NULL);
    pthread_mutex_lock(&ia_verrou);
    int lance = th_ia_lance;
    th_ia_lance = 0;
    pthread_mutex_unlock(&ia_verrou);
    if (lance)
        pthread_join(th_ia, NULL);
}

void noeud_c_bilan(FILE *f)
{
    fprintf(f, "| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | "
               "Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |\n");
    fprintf(f, "|---|---|---|---|---|---|---|---|---|---|---|\n");
    for (int i = 0; i < nb_decisions; i++) {
        const decision_t *x = &decisions[i];
        char r[16];
        if (x->risque >= 0)
            snprintf(r, sizeof r, "%.3f", x->risque);
        else
            snprintf(r, sizeof r, "—");
        fprintf(f, "| %s | %s | %s | %s | %s | %s | %s | %d | %.3f | %.3f | %.3f |\n", x->heure,
                x->vol, x->cause, x->porte, r, x->source, x->prioritaire ? "oui" : "non", x->bande,
                x->attente_ia_ms, x->r_t8_ms, x->bout_en_bout_ms);
    }
}

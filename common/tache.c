/*
 * tache.c - gabarits de taches et mesures (voir tache.h).
 */
#include "tache.h"

#include "journal.h"
#include "rt.h"

#include <string.h>

atomic_int taches_arret = 0;

void tache_init(tache_t *t, const char *nom, const char *role, char noeud, tache_type_t type,
                int prio, double c_ms, double p_ms, double d_ms, int nb_threads)
{
    memset(t, 0, sizeof *t);
    t->nom         = nom;
    t->role        = role;
    t->noeud       = noeud;
    t->type        = type;
    t->prio        = prio;
    t->c_estime_ns = MS(c_ms);
    t->periode_ns  = MS(p_ms);
    t->deadline_ns = MS(d_ms);
    t->nb_threads  = nb_threads;
    t->derniere_liberation = INT64_MIN / 2;
    rt_mutex_init(&t->mutex);
}

int64_t tache_liberation(tache_t *t, int64_t arrivee)
{
    pthread_mutex_lock(&t->mutex);
    int64_t au_plus_tot = t->derniere_liberation + t->periode_ns;
    int64_t liberation = arrivee >= au_plus_tot ? arrivee : au_plus_tot;
    if (liberation > arrivee) {
        t->retardees++;
        if (liberation - arrivee > t->retard_tmin_max_ns)
            t->retard_tmin_max_ns = liberation - arrivee;
    }
    t->derniere_liberation = liberation;
    pthread_mutex_unlock(&t->mutex);

    if (liberation > arrivee) {
        journal_ecrire(t->nom, "evenement arrive %.3f ms avant Tmin : libere a derniere + %.0f ms",
                       (double)(liberation - arrivee) / 1e6, (double)t->periode_ns / 1e6);
        rt_attendre_jusqu_a(liberation);
    }
    return liberation;
}

void tache_job_fin(tache_t *t, int64_t liberation, int64_t cpu_debut)
{
    int64_t fin = mono_ns();
    int64_t c = rt_cpu_thread_ns() - cpu_debut;
    int64_t r = fin - liberation;
    int depasse = r > t->deadline_ns;

    pthread_mutex_lock(&t->mutex);
    t->activations++;
    t->c_somme_ns += c;
    t->r_somme_ns += r;
    if (c > t->c_max_ns) t->c_max_ns = c;
    if (r > t->r_max_ns) t->r_max_ns = r;
    if (depasse) t->depassements++;
    pthread_mutex_unlock(&t->mutex);

    if (depasse)
        journal_ecrire(t->nom, "DEPASSEMENT d'echeance : R = %.3f ms > D = %.0f ms",
                       (double)r / 1e6, (double)t->deadline_ns / 1e6);
}

void *tache_boucle_periodique(void *arg)
{
    periodique_t *p = arg;
    int64_t liberation = p->depart;
    while (!atomic_load(&taches_arret)) {
        rt_attendre_jusqu_a(liberation);
        if (atomic_load(&taches_arret))
            break;
        int64_t cpu = rt_cpu_thread_ns();
        p->job(p->ctx);
        tache_job_fin(p->t, liberation, cpu);
        liberation += p->t->periode_ns;          /* date absolue suivante : aucune derive */
    }
    return NULL;
}

static double ms(int64_t ns) { return (double)ns / 1e6; }

void taches_tableau(FILE *f, tache_t *const *taches, int n)
{
    fprintf(f, "| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | "
               "C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | "
               "Dépassements | Retardées par Tmin |\n");
    fprintf(f, "|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n");
    for (int i = 0; i < n; i++) {
        tache_t *t = taches[i];
        pthread_mutex_lock(&t->mutex);
        char nom[32];
        if (t->nb_threads > 1)
            snprintf(nom, sizeof nom, "%s (×%d)", t->nom, t->nb_threads);
        else
            snprintf(nom, sizeof nom, "%s", t->nom);
        fprintf(f, "| %s | %c | %s | %s | %d | %.0f | %.0f | %ld | %.3f |",
                nom, t->noeud, t->role, t->type == TACHE_PERIODIQUE ? "périodique" : "sporadique",
                t->prio, ms(t->periode_ns), ms(t->deadline_ns), t->activations, ms(t->c_estime_ns));
        if (t->activations > 0)
            fprintf(f, " %.3f | %.3f | %.3f | %.3f | %ld | %ld |\n",
                    ms(t->c_max_ns), ms(t->c_somme_ns) / t->activations,
                    ms(t->r_max_ns), ms(t->r_somme_ns) / t->activations,
                    t->depassements, t->retardees);
        else
            fprintf(f, " — | — | — | — | 0 | 0 |\n");
        pthread_mutex_unlock(&t->mutex);
    }
}

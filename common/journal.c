/*
 * journal.c - tampon circulaire en memoire (voir journal.h).
 *
 * Les ecrivains remplissent les cases [ecriture, ...) sous le mutex. Le lecteur (T9) lit
 * les cases [lecture, fin) SANS le mutex : aucun ecrivain n'y touche tant que 'lecture'
 * n'a pas avance. La section critique ne contient donc jamais d'entree-sortie.
 */
#include "journal.h"

#include "horloge.h"
#include "rt.h"

#include <pthread.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    int64_t t_mono;
    double  t_scenario;
    char    tache[8];
    char    texte[JOURNAL_TEXTE];
} entree_t;

static entree_t        cases[JOURNAL_CAPACITE];
static long            lecture, ecriture, pertes;
static pthread_mutex_t verrou;
static int64_t         t_origine;

long long journal_origine(void)
{
    return (long long)t_origine;
}

int journal_init(void)
{
    t_origine = mono_ns();
    return rt_mutex_init(&verrou);
}

void journal_ecrire(const char *tache, const char *fmt, ...)
{
    int64_t t = mono_ns();
    double sc = horloge_scenario_sec();

    pthread_mutex_lock(&verrou);
    if (ecriture - lecture >= JOURNAL_CAPACITE) {
        pertes++;
        pthread_mutex_unlock(&verrou);
        return;
    }
    entree_t *e = &cases[ecriture % JOURNAL_CAPACITE];
    e->t_mono = t;
    e->t_scenario = sc;
    snprintf(e->tache, sizeof e->tache, "%s", tache);
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(e->texte, sizeof e->texte, fmt, ap);
    va_end(ap);
    ecriture++;
    pthread_mutex_unlock(&verrou);
}

int journal_vider(FILE *f)
{
    pthread_mutex_lock(&verrou);
    long debut = lecture, fin = ecriture;
    pthread_mutex_unlock(&verrou);

    for (long i = debut; i < fin; i++) {
        const entree_t *e = &cases[i % JOURNAL_CAPACITE];
        char sc[16];
        if (e->t_scenario < 0)
            snprintf(sc, sizeof sc, "--:--:--");
        else
            scenario_format((int)e->t_scenario, sc, sizeof sc);
        fprintf(f, "[%s] %+11.3f ms %-4s %s\n", sc, (double)(e->t_mono - t_origine) / 1e6,
                e->tache, e->texte);
    }
    fflush(f);

    pthread_mutex_lock(&verrou);
    lecture = fin;
    pthread_mutex_unlock(&verrou);
    return (int)(fin - debut);
}

long journal_pertes(void)
{
    pthread_mutex_lock(&verrou);
    long p = pertes;
    pthread_mutex_unlock(&verrou);
    return p;
}

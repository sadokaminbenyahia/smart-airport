/*
 * horloge.c - horloge du scenario dans le programme airport (voir horloge.h).
 */
#include "horloge.h"
#include "rt.h"

#include <pthread.h>

static pthread_mutex_t verrou;
static double  acceleration = 60.0;
static int     ancree = 0;
static double  ancre_sec;
static int64_t ancre_mono;

void horloge_scenario_init(double accel)
{
    rt_mutex_init(&verrou);
    acceleration = accel > 0 ? accel : 60.0;
}

void horloge_scenario_ancrer(int t_scenario_sec, int64_t t_mono)
{
    pthread_mutex_lock(&verrou);
    ancre_sec  = t_scenario_sec;
    ancre_mono = t_mono;
    ancree     = 1;
    pthread_mutex_unlock(&verrou);
}

void horloge_scenario_avancer(int t_scenario_sec, int64_t t_mono)
{
    if (t_scenario_sec < 0 || t_mono <= 0)
        return;
    int64_t maintenant = mono_ns();
    pthread_mutex_lock(&verrou);
    double candidat = t_scenario_sec + (double)(maintenant - t_mono) / 1e9 * acceleration;
    double actuel = ancree ? ancre_sec + (double)(maintenant - ancre_mono) / 1e9 * acceleration : -1;
    if (candidat > actuel) {
        ancre_sec  = t_scenario_sec;
        ancre_mono = t_mono;
        ancree     = 1;
    }
    pthread_mutex_unlock(&verrou);
}

double horloge_scenario_sec(void)
{
    pthread_mutex_lock(&verrou);
    double s = ancree ? ancre_sec + (double)(mono_ns() - ancre_mono) / 1e9 * acceleration : -1.0;
    pthread_mutex_unlock(&verrou);
    return s;
}

void horloge_scenario_texte(char *sortie, size_t taille)
{
    double s = horloge_scenario_sec();
    if (s < 0)
        snprintf(sortie, taille, "--:--:--");
    else
        scenario_format((int)s, sortie, taille);
}

int64_t horloge_scenario_vers_mono(double t)
{
    pthread_mutex_lock(&verrou);
    int64_t m = ancree ? ancre_mono + (int64_t)((t - ancre_sec) / acceleration * 1e9) : -1;
    pthread_mutex_unlock(&verrou);
    return m;
}

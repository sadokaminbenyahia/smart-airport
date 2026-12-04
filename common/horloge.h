/*
 * horloge.h - les deux horloges du systeme, a ne jamais melanger.
 *
 *   Horloge du scenario : heure simulee de l'aeroport ("10:05:00"), en secondes
 *                         depuis minuit. 1 min de scenario = 1 s reelle par defaut.
 *                         Date les vols, alimente l'IA. Jamais de deadline dessus.
 *   Horloge systeme     : CLOCK_MONOTONIC en nanosecondes. Deadlines, periodes,
 *                         mesures. Jamais CLOCK_REALTIME (peut etre reajustee).
 */
#ifndef HORLOGE_H
#define HORLOGE_H

#include <stdint.h>
#include <stdio.h>
#include <time.h>

/* ---------- Horloge systeme ---------- */

static inline int64_t mono_ns(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000000000LL + t.tv_nsec;
}

static inline double ns_vers_ms(int64_t ns)
{
    return (double)ns / 1e6;
}

/* ---------- Horloge du scenario ---------- */

/* "hh:mm" ou "hh:mm:ss" -> secondes depuis minuit ; -1 si le format est invalide. */
static inline int scenario_secondes(const char *hms)
{
    int h = 0, m = 0, s = 0;
    int n = sscanf(hms, "%d:%d:%d", &h, &m, &s);
    if (n < 2 || h < 0 || h > 47 || m < 0 || m > 59 || s < 0 || s > 59)
        return -1;
    return h * 3600 + m * 60 + s;
}

/* secondes depuis minuit -> "hh:mm:ss" (buffer d'au moins 9 octets). */
static inline void scenario_format(int secondes, char *sortie, size_t taille)
{
    snprintf(sortie, taille, "%02d:%02d:%02d",
             secondes / 3600, (secondes / 60) % 60, secondes % 60);
}

/* ---------- Horloge du scenario dans le programme airport (horloge.c) ----------
 * Recalee a chaque evenement recu (t_scenario, instant de reception), puis
 * extrapolee : scenario = ancre + (maintenant - instant d'ancrage) x acceleration. */

void   horloge_scenario_init(double acceleration);
void   horloge_scenario_ancrer(int t_scenario_sec, int64_t t_mono);
/* M7, noeuds C et D : recale sur un message recu d'un autre noeud (heure du message,
 * instant d'envoi). L'heure d'un message interne est tronquee a la seconde : elle ne peut
 * qu'etre en retard, donc on ne recale que vers l'avant. CLOCK_MONOTONIC est commune a
 * tous les processus d'une meme machine : t_mono vient de l'emetteur. */
void   horloge_scenario_avancer(int t_scenario_sec, int64_t t_mono);
double horloge_scenario_sec(void);              /* -1 tant qu'aucun evenement n'est arrive */
void   horloge_scenario_texte(char *sortie, size_t taille);   /* "hh:mm:ss" ou "--:--:--" */
/* Date CLOCK_MONOTONIC (ns) a laquelle l'horloge du scenario atteindra t_scenario_sec ;
 * -1 tant qu'aucun evenement n'est arrive. Sert a borner une attente exprimee en heure
 * de l'aeroport (dernier bus utile) : l'attente elle-meme reste sur CLOCK_MONOTONIC. */
int64_t horloge_scenario_vers_mono(double t_scenario_sec);

#endif

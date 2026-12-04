/*
 * vols.c - table des vols du noeud A (voir vols.h).
 */
#include "vols.h"

#include "horloge.h"
#include "journal.h"
#include "rt.h"

#include <pthread.h>
#include <string.h>

static vol_t           table[CONFIG_VOLS_MAX];
static int             nb;
static pthread_mutex_t verrou;

int vols_init(void)
{
    rt_mutex_init(&verrou);
    nb = g_config.nb_vols;
    for (int i = 0; i < nb; i++) {
        table[i].prog = g_config.vols[i];
        table[i].retard_min = 0;
        table[i].arrivee_estimee = table[i].prog.arrivee_prevue;
        snprintf(table[i].porte, sizeof table[i].porte, "%s", table[i].prog.porte);
        table[i].statut = VOL_EN_VOL;
    }
    return 0;
}

static vol_t *trouver(const char *vol)
{
    for (int i = 0; i < nb; i++)
        if (strcmp(table[i].prog.vol, vol) == 0)
            return &table[i];
    return NULL;
}

int vols_maj_retard(const char *vol, int retard_min, vol_t *copie)
{
    pthread_mutex_lock(&verrou);
    vol_t *v = trouver(vol);
    if (v) {
        v->retard_min = retard_min;
        v->arrivee_estimee = v->prog.arrivee_prevue + retard_min * 60;
        if (copie)
            *copie = *v;
    }
    pthread_mutex_unlock(&verrou);
    return v ? 0 : -1;
}

int vols_maj_porte(const char *vol, const char *porte, vol_t *copie)
{
    pthread_mutex_lock(&verrou);
    vol_t *v = trouver(vol);
    if (v) {
        snprintf(v->porte, sizeof v->porte, "%s", porte);
        if (copie)
            *copie = *v;
    }
    pthread_mutex_unlock(&verrou);
    return v ? 0 : -1;
}

int vols_copie(const char *vol, vol_t *copie)
{
    pthread_mutex_lock(&verrou);
    vol_t *v = trouver(vol);
    if (v)
        *copie = *v;
    pthread_mutex_unlock(&verrou);
    return v ? 0 : -1;
}

void vols_surveiller(void *ctx)
{
    (void)ctx;
    double maintenant = horloge_scenario_sec();
    if (maintenant < 0)
        return;                                   /* aucun evenement recu : heure inconnue */

    pthread_mutex_lock(&verrou);
    for (int i = 0; i < nb; i++) {
        vol_t *v = &table[i];
        vol_statut_t statut = maintenant >= v->arrivee_estimee ? VOL_AU_SOL : VOL_EN_VOL;
        if (statut != v->statut) {
            v->statut = statut;
            journal_ecrire("T1", "%s %s (arrivee estimee %02d:%02d, porte %s)", v->prog.vol,
                           statut == VOL_AU_SOL ? "au sol" : "en vol",
                           v->arrivee_estimee / 3600, v->arrivee_estimee / 60 % 60,
                           v->porte[0] ? v->porte : "aucune");
            if (statut == VOL_AU_SOL && v->porte[0] == '\0')
                journal_ecrire("T1", "ALERTE %s au sol sans porte", v->prog.vol);
        }
    }
    pthread_mutex_unlock(&verrou);
}

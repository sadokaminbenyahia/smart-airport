/*
 * file.c - file bornee producteur / consommateur (voir file.h).
 */
#include "file.h"

#include "rt.h"

#include <errno.h>
#include <string.h>

int file_init(file_t *f, const char *nom)
{
    memset(f, 0, sizeof *f);
    f->nom = nom;
    if (sem_init(&f->vides, 0, FILE_CAPACITE) != 0 || sem_init(&f->pleins, 0, 0) != 0)
        return -1;
    return rt_mutex_init(&f->mutex);
}

int file_deposer(file_t *f, const msg_t *m, int64_t t_depot)
{
    if (sem_trywait(&f->vides) != 0) {            /* P(vides) sans attendre */
        pthread_mutex_lock(&f->mutex);
        f->pertes++;
        pthread_mutex_unlock(&f->mutex);
        return -1;
    }
    pthread_mutex_lock(&f->mutex);
    if (f->fermee) {
        pthread_mutex_unlock(&f->mutex);
        sem_post(&f->vides);
        return -1;
    }
    evt_t *e = &f->cases[f->ecriture];
    e->msg = *m;
    e->t_depot = t_depot;
    f->ecriture = (f->ecriture + 1) % FILE_CAPACITE;
    f->nb++;
    pthread_mutex_unlock(&f->mutex);
    sem_post(&f->pleins);                         /* V(pleins) */
    return 0;
}

int file_retirer(file_t *f, evt_t *sortie)
{
    while (sem_wait(&f->pleins) != 0)             /* P(pleins) */
        if (errno != EINTR)
            return -1;

    pthread_mutex_lock(&f->mutex);
    if (f->nb == 0) {                             /* reveil de fermeture, file vide */
        pthread_mutex_unlock(&f->mutex);
        sem_post(&f->pleins);                     /* reveille le consommateur suivant du pool */
        return -1;
    }
    *sortie = f->cases[f->lecture];
    f->lecture = (f->lecture + 1) % FILE_CAPACITE;
    f->nb--;
    pthread_mutex_unlock(&f->mutex);
    sem_post(&f->vides);                          /* V(vides) */
    return 0;
}

void file_fermer(file_t *f)
{
    pthread_mutex_lock(&f->mutex);
    f->fermee = 1;
    pthread_mutex_unlock(&f->mutex);
    sem_post(&f->pleins);                         /* jeton de fermeture */
}

/*
 * file.h - file bornee producteur / consommateur entre taches (chapitres 3 et 4).
 *
 *   vides  : semaphore des cases libres   (producteur : P(vides), consommateur : V(vides))
 *   pleins : semaphore des cases occupees (consommateur : P(pleins), producteur : V(pleins))
 *   mutex  : acces exclusif aux indices, a heritage de priorite
 *
 * Le depot ne bloque jamais (sem_trywait) : une tache critique ne doit pas attendre
 * qu'une autre libere de la place. Une file pleine perd l'evenement et le compte.
 * Chaque element garde sa date de depot : c'est la date d'activation du job.
 */
#ifndef FILE_H
#define FILE_H

#include "protocole.h"

#include <pthread.h>
#include <semaphore.h>
#include <stdint.h>

#define FILE_CAPACITE 32

typedef struct {
    msg_t   msg;
    int64_t t_depot;    /* CLOCK_MONOTONIC au depot */
} evt_t;

typedef struct {
    const char     *nom;
    evt_t           cases[FILE_CAPACITE];
    int             lecture, ecriture, nb;
    sem_t           vides, pleins;
    pthread_mutex_t mutex;
    int             fermee;
    long            pertes;
} file_t;

int  file_init(file_t *f, const char *nom);

/* Depose sans attendre ; renvoie 0, ou -1 si la file est pleine ou fermee. */
int  file_deposer(file_t *f, const msg_t *m, int64_t t_depot);

/* Attend un element (P(pleins)) ; renvoie 0, ou -1 si la file est fermee et vide. */
int  file_retirer(file_t *f, evt_t *sortie);

/* Ferme la file : les consommateurs finissent les elements restants puis sortent. */
void file_fermer(file_t *f);

#endif

/*
 * journal.h - journal en memoire, vide par la tache T9 de basse priorite.
 *
 * Une tache critique ne fait jamais d'entree-sortie : journal_ecrire() formate le texte dans
 * un tampon circulaire en memoire (quelques microsecondes, sans bloquer sur un disque).
 * T9 recopie periodiquement les entrees vers la sortie, hors de toute section critique.
 * Si le tampon est plein, l'entree est perdue et comptee : on ne bloque jamais l'ecrivain.
 *
 * Mesure du M1 : une ligne ecrite dans /mnt/c par le thread de reception retardait le
 * message suivant de 2,5 a 3,8 ms. C'est ce que ce journal evite.
 */
#ifndef JOURNAL_H
#define JOURNAL_H

#include <stdio.h>

#define JOURNAL_CAPACITE 2048
#define JOURNAL_TEXTE    448

int  journal_init(void);

/* Ajoute une entree datee (horloge du scenario et CLOCK_MONOTONIC) ; ne bloque pas. */
void journal_ecrire(const char *tache, const char *fmt, ...) __attribute__((format(printf, 2, 3)));

/* Recopie les entrees en attente dans f ; renvoie leur nombre. Appele par T9 et a la fin. */
int  journal_vider(FILE *f);

long journal_pertes(void);

/* Date CLOCK_MONOTONIC (ns) du +0 des lignes du journal : sert a fusionner les journaux
 * de plusieurs processus (tools/chronologie.py). */
long long journal_origine(void);

#endif

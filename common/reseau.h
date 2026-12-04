/*
 * reseau.h - liaisons TCP entre les noeuds A, C et D lances en processus separes (M7).
 *
 * Une connexion TCP par paire de noeuds, ouverte par le noeud de plus grande lettre :
 * C se connecte a A ; D se connecte a A et a C. Le premier message d'une connexion est un
 * PING de presentation : il dit qui parle. Le cote qui se connecte retente toutes les 200 ms
 * tant que le pair ne repond pas, et apres une coupure (reconnexion).
 *
 * Jamais de reseau dans une tache critique :
 *   - envoi : la tache depose le message dans la file sortante du pair, sans attendre
 *     (file pleine : le message est perdu et compte). Un thread d'envoi par pair le met en
 *     JSON et l'ecrit sur la socket (SO_SNDTIMEO de 100 ms : l'ecriture ne bloque pas
 *     indefiniment).
 *   - reception : un thread par connexion decoupe le flux en lignes (net_lire_ligne gere les
 *     lectures partielles), decode le message et le remet a la file de la tache destinataire.
 *     Un PING recoit son PONG tout de suite, depuis ce thread, sans passer par une tache.
 * Ces threads ont des priorites SCHED_FIFO hautes (84 et 83) mais un travail tres court,
 * comme des gestionnaires d'interruption.
 *
 * Plafond de debit en reception : un pair bavard (ou un flot de messages) ne doit pas affamer
 * les taches critiques du meme coeur. Chaque thread de reception traite au plus
 * RESEAU_DEBIT_MAX messages par seconde, avec une rafale de RESEAU_RAFALE (seau a jetons,
 * algorithme GCRA). Au-dela, il s'endort sans lire la socket : le tampon TCP se remplit et le
 * controle de flux de TCP freine l'emetteur. Rien n'est perdu, le message attend. Le thread
 * de reception devient une tache sporadique de Tmin = 1 / RESEAU_DEBIT_MAX, que l'analyse
 * de temps de reponse sait prendre en compte.
 */
#ifndef RESEAU_H
#define RESEAU_H

#include "protocole.h"

#include <stdio.h>

#define RESEAU_PAIRS_MAX      4        /* A, C, D et un banc d'essai (lettre X) */
#define RESEAU_PRIO_RECEPTION 84
#define RESEAU_PRIO_ENVOI     83
#define RESEAU_PRIO_SONDE     20       /* bande basse : la sonde ne fait que deposer un PING */
#define RESEAU_RECONNEXION_MS 200
#define RESEAU_SONDES_MAX     8192
#define RESEAU_DEBIT_MAX      2000     /* messages par seconde et par liaison, en reception */
#define RESEAU_RAFALE         50       /* messages acceptes d'affilee au-dela du rythme */

/* Remise d'un message recu a la tache locale (routage_local). */
typedef void (*reseau_livrer_t)(const msg_t *m);

/* moi : 'A', 'C' ou 'D' ; spec : "A=127.0.0.1:6001,C=127.0.0.1:6002,D=127.0.0.1:6003" ;
 * sonde_ms : un PING vers chaque pair toutes les sonde_ms (0 : aucun). */
int  reseau_init(char moi, const char *spec, reseau_livrer_t livrer, int sonde_ms);
int  reseau_demarrer(void);

/* Attend que tous les pairs de spec soient connectes ; 0, ou -1 apres delai_ms. */
int  reseau_attendre_pairs(int delai_ms);

/* Depose le message dans la file sortante du pair ; ne bloque jamais. 0, ou -1 s'il est perdu. */
int  reseau_envoyer(char dest, const msg_t *m);

/* 1 si le pair a ete connecte puis ne l'est plus. */
int  reseau_pair_perdu(char nom);

void reseau_arreter(void);
void reseau_attendre(void);

/* Tableau Markdown par pair : connexions, messages, pertes, freinages, cout CPU moyen par
 * message (reception, envoi), aller-retour mesure par les sondes. */
void reseau_bilan(FILE *f);

#endif

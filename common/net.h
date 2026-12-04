/*
 * net.h - TCP, une ligne JSON par message, TCP_NODELAY sur chaque connexion.
 *
 * TCP_NODELAY desactive l'algorithme de Nagle, qui retarde les petits messages
 * (jusqu'a 40 ms avec l'acquittement differe de Linux) : inacceptable quand
 * la deadline est de 20 ms.
 */
#ifndef NET_H
#define NET_H

#include <stddef.h>
#include <sys/types.h>

#define NET_TAMPON 4096

/* Socket d'ecoute sur toutes les interfaces ; renvoie le descripteur ou -1. */
int net_ecouter(int port);

/* Attend une connexion, active TCP_NODELAY ; renvoie le descripteur ou -1. */
int net_accepter(int fd_ecoute, char *pair, size_t taille_pair);

/* Se connecte a hote:port avec TCP_NODELAY ; renvoie le descripteur ou -1. */
int net_connecter(const char *hote, int port);

/* Envoie la ligne suivie de '\n' en entier ; renvoie 0 ou -1. */
int net_envoyer_ligne(int fd, const char *ligne);

/* Decoupe le flux TCP en lignes (un flux TCP ne respecte pas les frontieres d'envoi). */
typedef struct {
    int    fd;
    char   tampon[NET_TAMPON];
    size_t n;
} net_lecteur_t;

void net_lecteur_init(net_lecteur_t *l, int fd);

/* Lit la ligne suivante sans le '\n'.
 * Renvoie sa longueur (>= 0), -1 en fin de connexion, -2 en cas d'erreur
 * ou de ligne plus longue que le tampon. */
ssize_t net_lire_ligne(net_lecteur_t *l, char *ligne, size_t taille);

/* 1 si net_lire_ligne peut rendre quelque chose sans attendre le reseau : une ligne complete
 * est deja dans le tampon, ou des octets (ou la fin de connexion) attendent sur la socket.
 * Ne bloque jamais (poll avec un delai nul). */
int net_ligne_disponible(const net_lecteur_t *l);

#endif

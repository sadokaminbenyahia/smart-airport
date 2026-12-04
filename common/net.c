/*
 * net.c - TCP ligne par ligne (voir net.h).
 */
#include "net.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static void sans_nagle(int fd)
{
    int un = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &un, sizeof un);
}

int net_ecouter(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    int un = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &un, sizeof un);

    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family      = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_ANY);
    a.sin_port        = htons((unsigned short)port);
    if (bind(fd, (struct sockaddr *)&a, sizeof a) != 0 || listen(fd, 8) != 0) {
        int e = errno;
        close(fd);
        errno = e;
        return -1;
    }
    return fd;
}

int net_accepter(int fd_ecoute, char *pair, size_t taille_pair)
{
    struct sockaddr_in a;
    socklen_t la = sizeof a;
    int fd;
    do {
        fd = accept(fd_ecoute, (struct sockaddr *)&a, &la);
    } while (fd < 0 && errno == EINTR);
    if (fd < 0)
        return -1;
    sans_nagle(fd);
    if (pair && taille_pair) {
        char ip[INET_ADDRSTRLEN] = "?";
        inet_ntop(AF_INET, &a.sin_addr, ip, sizeof ip);
        snprintf(pair, taille_pair, "%s:%d", ip, ntohs(a.sin_port));
    }
    return fd;
}

int net_connecter(const char *hote, int port)
{
    struct addrinfo indic, *res, *r;
    char service[16];
    memset(&indic, 0, sizeof indic);
    indic.ai_family   = AF_INET;
    indic.ai_socktype = SOCK_STREAM;
    snprintf(service, sizeof service, "%d", port);
    if (getaddrinfo(hote, service, &indic, &res) != 0)
        return -1;

    int fd = -1;
    for (r = res; r; r = r->ai_next) {
        fd = socket(r->ai_family, r->ai_socktype, r->ai_protocol);
        if (fd < 0)
            continue;
        if (connect(fd, r->ai_addr, r->ai_addrlen) == 0)
            break;
        close(fd);
        fd = -1;
    }
    freeaddrinfo(res);
    if (fd >= 0)
        sans_nagle(fd);
    return fd;
}

static int envoyer_tout(int fd, const char *p, size_t n)
{
    while (n > 0) {
        ssize_t r = send(fd, p, n, MSG_NOSIGNAL);
        if (r < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        p += r;
        n -= (size_t)r;
    }
    return 0;
}

int net_envoyer_ligne(int fd, const char *ligne)
{
    /* Un seul appel send quand c'est possible : un seul segment TCP. */
    char tampon[NET_TAMPON];
    size_t n = strlen(ligne);
    if (n + 1 <= sizeof tampon) {
        memcpy(tampon, ligne, n);
        tampon[n] = '\n';
        return envoyer_tout(fd, tampon, n + 1);
    }
    if (envoyer_tout(fd, ligne, n) != 0)
        return -1;
    return envoyer_tout(fd, "\n", 1);
}

void net_lecteur_init(net_lecteur_t *l, int fd)
{
    l->fd = fd;
    l->n  = 0;
}

/* Extrait la premiere ligne complete du tampon, si elle existe. */
static ssize_t extraire(net_lecteur_t *l, char *ligne, size_t taille)
{
    char *fin = memchr(l->tampon, '\n', l->n);
    if (!fin)
        return -3;                                  /* pas encore de ligne complete */
    size_t lg = (size_t)(fin - l->tampon);
    size_t utile = lg;
    if (utile > 0 && l->tampon[utile - 1] == '\r')  /* tolere les fins de ligne Windows */
        utile--;
    if (utile + 1 > taille)
        return -2;
    memcpy(ligne, l->tampon, utile);
    ligne[utile] = '\0';
    l->n -= lg + 1;
    memmove(l->tampon, fin + 1, l->n);
    return (ssize_t)utile;
}

ssize_t net_lire_ligne(net_lecteur_t *l, char *ligne, size_t taille)
{
    for (;;) {
        ssize_t r = extraire(l, ligne, taille);
        if (r != -3)
            return r;
        if (l->n == sizeof l->tampon)
            return -2;                              /* ligne plus longue que le tampon */

        ssize_t lu = recv(l->fd, l->tampon + l->n, sizeof l->tampon - l->n, 0);
        if (lu < 0 && errno == EINTR)
            continue;
        if (lu < 0)
            return -2;
        if (lu == 0) {                              /* fin de connexion */
            if (l->n == 0)
                return -1;
            if (l->n + 1 > taille)                  /* derniere ligne sans '\n' */
                return -2;
            memcpy(ligne, l->tampon, l->n);
            ligne[l->n] = '\0';
            r = (ssize_t)l->n;
            l->n = 0;
            return r;
        }
        l->n += (size_t)lu;
    }
}

int net_ligne_disponible(const net_lecteur_t *l)
{
    if (memchr(l->tampon, '\n', l->n))
        return 1;
    struct pollfd p = { .fd = l->fd, .events = POLLIN };
    return poll(&p, 1, 0) > 0;
}

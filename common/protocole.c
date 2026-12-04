/*
 * protocole.c - ecriture et lecture des messages JSON (voir protocole.h).
 *
 * L'analyseur ne connait que ce dont le protocole a besoin : un objet de premier
 * niveau avec des champs fixes, et un payload a un seul niveau. Tout le reste
 * (tableaux, objets imbriques plus profonds, \u) est refuse avec un message clair.
 */
#include "protocole.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const NOMS[MSG_NB_TYPES] = {
    [MSG_INCONNU]      = "INCONNU",
    [MSG_FLIGHT_DELAY] = "FLIGHT_DELAY",
    [MSG_GATE_DOWN]    = "GATE_DOWN",
    [MSG_GATE_RELEASE] = "GATE_RELEASE",
    [MSG_QUEUE_LEVEL]  = "QUEUE_LEVEL",
    [MSG_EVENT]        = "EVENT",
    [MSG_PREDICT_REQ]  = "PREDICT_REQ",
    [MSG_RISK]         = "RISK",
    [MSG_GATE_REQ]     = "GATE_REQ",
    [MSG_GATE_ACK]     = "GATE_ACK",
    [MSG_GROUP_REQ]    = "GROUP_REQ",
    [MSG_DECISION]     = "DECISION",
    [MSG_PING]         = "PING",
    [MSG_PONG]         = "PONG",
};

const char *msg_type_nom(msg_type_t t)
{
    return (t > MSG_INCONNU && t < MSG_NB_TYPES) ? NOMS[t] : NOMS[MSG_INCONNU];
}

msg_type_t msg_type_depuis_nom(const char *nom)
{
    for (int t = MSG_INCONNU + 1; t < MSG_NB_TYPES; t++)
        if (strcmp(nom, NOMS[t]) == 0)
            return (msg_type_t)t;
    return MSG_INCONNU;
}

/* Copie bornee, toujours terminee par '\0' ; renvoie -1 si la source est tronquee. */
static int copier(char *dst, size_t taille, const char *src)
{
    size_t n = strlen(src);
    if (n >= taille) {
        memcpy(dst, src, taille - 1);
        dst[taille - 1] = '\0';
        return -1;
    }
    memcpy(dst, src, n + 1);
    return 0;
}

void msg_init(msg_t *m, msg_type_t type, const char *id,
              const char *origine, const char *destination, const char *t_scenario)
{
    memset(m, 0, sizeof *m);
    m->type = type;
    copier(m->id, sizeof m->id, id);
    copier(m->origine, sizeof m->origine, origine);
    copier(m->destination, sizeof m->destination, destination);
    copier(m->t_scenario, sizeof m->t_scenario, t_scenario);
}

static msg_champ_t *nouveau_champ(msg_t *m, const char *cle)
{
    if (m->nb_champs >= MSG_CHAMPS_MAX)
        return NULL;
    msg_champ_t *c = &m->champs[m->nb_champs];
    memset(c, 0, sizeof *c);
    if (copier(c->cle, sizeof c->cle, cle) != 0)
        return NULL;
    m->nb_champs++;
    return c;
}

int msg_ajouter_texte(msg_t *m, const char *cle, const char *valeur)
{
    msg_champ_t *c = nouveau_champ(m, cle);
    if (!c)
        return -1;
    c->kind = VAL_TEXTE;
    return copier(c->texte, sizeof c->texte, valeur);
}

int msg_ajouter_nombre(msg_t *m, const char *cle, double valeur)
{
    msg_champ_t *c = nouveau_champ(m, cle);
    if (!c)
        return -1;
    c->kind = VAL_NOMBRE;
    c->nombre = valeur;
    return 0;
}

int msg_ajouter_booleen(msg_t *m, const char *cle, int valeur)
{
    msg_champ_t *c = nouveau_champ(m, cle);
    if (!c)
        return -1;
    c->kind = VAL_BOOLEEN;
    c->nombre = valeur ? 1.0 : 0.0;
    return 0;
}

static const msg_champ_t *trouver(const msg_t *m, const char *cle)
{
    for (int i = 0; i < m->nb_champs; i++)
        if (strcmp(m->champs[i].cle, cle) == 0)
            return &m->champs[i];
    return NULL;
}

const char *msg_texte(const msg_t *m, const char *cle)
{
    const msg_champ_t *c = trouver(m, cle);
    return (c && c->kind == VAL_TEXTE) ? c->texte : NULL;
}

int msg_nombre(const msg_t *m, const char *cle, double *valeur)
{
    const msg_champ_t *c = trouver(m, cle);
    if (!c || c->kind == VAL_TEXTE)
        return -1;
    *valeur = c->nombre;
    return 0;
}

/* ------------------------------------------------------------------ */
/* Ecriture                                                            */
/* ------------------------------------------------------------------ */

typedef struct { char *p; size_t taille, n; int deborde; } sortie_t;

static void ecrire(sortie_t *s, const char *fmt, ...)
{
    if (s->deborde)
        return;
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(s->p + s->n, s->taille - s->n, fmt, ap);
    va_end(ap);
    if (r < 0 || (size_t)r >= s->taille - s->n)
        s->deborde = 1;
    else
        s->n += (size_t)r;
}

static void ecrire_chaine(sortie_t *s, const char *t)
{
    ecrire(s, "\"");
    for (; *t; t++) {
        switch (*t) {
        case '"':  ecrire(s, "\\\""); break;
        case '\\': ecrire(s, "\\\\"); break;
        case '\n': ecrire(s, "\\n");  break;
        case '\t': ecrire(s, "\\t");  break;
        default:
            if ((unsigned char)*t < 0x20)
                ecrire(s, " ");          /* autres caracteres de controle : ignores */
            else
                ecrire(s, "%c", *t);
        }
    }
    ecrire(s, "\"");
}

static void ecrire_nombre(sortie_t *s, double v)
{
    if (v == floor(v) && fabs(v) < 9.0e15)   /* 2^53 : entier exact en double */
        ecrire(s, "%lld", (long long)v);   /* entiers sans ".0" */
    else
        ecrire(s, "%.6g", v);
}

int msg_vers_json(const msg_t *m, char *ligne, size_t taille)
{
    sortie_t s = { ligne, taille, 0, 0 };
    ecrire(&s, "{\"id\":");             ecrire_chaine(&s, m->id);
    ecrire(&s, ",\"type\":");           ecrire_chaine(&s, msg_type_nom(m->type));
    ecrire(&s, ",\"origine\":");        ecrire_chaine(&s, m->origine);
    ecrire(&s, ",\"destination\":");    ecrire_chaine(&s, m->destination);
    ecrire(&s, ",\"t_scenario\":");     ecrire_chaine(&s, m->t_scenario);
    ecrire(&s, ",\"t_mono_ns\":%lld",   (long long)m->t_mono_ns);
    ecrire(&s, ",\"payload\":{");
    for (int i = 0; i < m->nb_champs; i++) {
        const msg_champ_t *c = &m->champs[i];
        if (i)
            ecrire(&s, ",");
        ecrire_chaine(&s, c->cle);
        ecrire(&s, ":");
        if (c->kind == VAL_TEXTE)
            ecrire_chaine(&s, c->texte);
        else if (c->kind == VAL_BOOLEEN)
            ecrire(&s, c->nombre != 0.0 ? "true" : "false");
        else
            ecrire_nombre(&s, c->nombre);
    }
    ecrire(&s, "}}");
    return s.deborde ? -1 : (int)s.n;
}

void msg_payload_texte(const msg_t *m, char *sortie, size_t taille)
{
    sortie_t s = { sortie, taille, 0, 0 };
    sortie[0] = '\0';
    for (int i = 0; i < m->nb_champs; i++) {
        const msg_champ_t *c = &m->champs[i];
        ecrire(&s, "%s%s=", i ? " " : "", c->cle);
        if (c->kind == VAL_TEXTE)
            ecrire(&s, "%s", c->texte);
        else if (c->kind == VAL_BOOLEEN)
            ecrire(&s, "%s", c->nombre != 0.0 ? "vrai" : "faux");
        else
            ecrire_nombre(&s, c->nombre);
    }
}

/* ------------------------------------------------------------------ */
/* Lecture                                                             */
/* ------------------------------------------------------------------ */

typedef struct {
    const char *p;
    char       *err;
    size_t      taille_err;
    int         en_erreur;
} lecteur_t;

static int echec(lecteur_t *l, const char *fmt, ...)
{
    if (!l->en_erreur && l->err && l->taille_err) {
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(l->err, l->taille_err, fmt, ap);
        va_end(ap);
    }
    l->en_erreur = 1;
    return -1;
}

static void blancs(lecteur_t *l)
{
    while (isspace((unsigned char)*l->p))
        l->p++;
}

static int attendre(lecteur_t *l, char c)
{
    blancs(l);
    if (*l->p == '\0')
        return echec(l, "'%c' attendu, trouve la fin de ligne", c);
    if (*l->p != c)
        return echec(l, "'%c' attendu, trouve '%.10s'", c, l->p);
    l->p++;
    return 0;
}

/* Lit une chaine JSON dans dst (tronquee a taille - 1 avec erreur). */
static int lire_chaine(lecteur_t *l, char *dst, size_t taille)
{
    if (attendre(l, '"') != 0)
        return -1;
    size_t n = 0;
    for (;;) {
        char c = *l->p++;
        if (c == '\0')
            return echec(l, "chaine non terminee");
        if (c == '"')
            break;
        if (c == '\\') {
            char e = *l->p++;
            switch (e) {
            case '"': case '\\': case '/': c = e; break;
            case 'n': c = '\n'; break;
            case 't': c = '\t'; break;
            case 'r': c = '\r'; break;
            case 'b': c = '\b'; break;
            case 'f': c = '\f'; break;
            default:  return echec(l, "echappement \\%c non gere", e ? e : '0');
            }
        }
        if (n + 1 >= taille)
            return echec(l, "texte trop long (max %zu caracteres)", taille - 1);
        dst[n++] = c;
    }
    dst[n] = '\0';
    return 0;
}

static int lire_nombre(lecteur_t *l, double *v)
{
    blancs(l);
    char *fin;
    errno = 0;
    *v = strtod(l->p, &fin);
    if (fin == l->p || errno == ERANGE)
        return echec(l, "nombre invalide a '%.10s'", l->p);
    l->p = fin;
    return 0;
}

static int lire_entier64(lecteur_t *l, int64_t *v)
{
    blancs(l);
    char *fin;
    errno = 0;
    long long x = strtoll(l->p, &fin, 10);
    if (fin == l->p || errno == ERANGE || *fin == '.' || *fin == 'e' || *fin == 'E')
        return echec(l, "entier invalide a '%.10s'", l->p);
    l->p = fin;
    *v = (int64_t)x;
    return 0;
}

static int lire_mot(lecteur_t *l, const char *mot)
{
    size_t n = strlen(mot);
    if (strncmp(l->p, mot, n) != 0)
        return -1;
    l->p += n;
    return 0;
}

/* Une valeur du payload : texte, nombre, true, false. */
static int lire_champ(lecteur_t *l, msg_t *m, const char *cle)
{
    if (m->nb_champs >= MSG_CHAMPS_MAX)
        return echec(l, "payload trop grand (max %d champs)", MSG_CHAMPS_MAX);
    msg_champ_t *c = &m->champs[m->nb_champs];
    memset(c, 0, sizeof *c);
    if (copier(c->cle, sizeof c->cle, cle) != 0)
        return echec(l, "cle '%s' trop longue", cle);

    blancs(l);
    if (*l->p == '"') {
        c->kind = VAL_TEXTE;
        if (lire_chaine(l, c->texte, sizeof c->texte) != 0)
            return -1;
    } else if (lire_mot(l, "true") == 0) {
        c->kind = VAL_BOOLEEN;
        c->nombre = 1.0;
    } else if (lire_mot(l, "false") == 0) {
        c->kind = VAL_BOOLEEN;
        c->nombre = 0.0;
    } else if (*l->p == '{' || *l->p == '[') {
        return echec(l, "payload.%s : objets et tableaux imbriques interdits", cle);
    } else {
        c->kind = VAL_NOMBRE;
        if (lire_nombre(l, &c->nombre) != 0)
            return -1;
    }
    m->nb_champs++;
    return 0;
}

static int lire_payload(lecteur_t *l, msg_t *m)
{
    if (attendre(l, '{') != 0)
        return -1;
    blancs(l);
    if (*l->p == '}') {
        l->p++;
        return 0;
    }
    for (;;) {
        char cle[MSG_CLE_MAX];
        if (lire_chaine(l, cle, sizeof cle) != 0 || attendre(l, ':') != 0)
            return -1;
        if (lire_champ(l, m, cle) != 0)
            return -1;
        blancs(l);
        if (*l->p == ',') { l->p++; continue; }
        if (*l->p == '}') { l->p++; return 0; }
        return echec(l, "',' ou '}' attendu dans le payload");
    }
}

enum { VU_ID = 1, VU_TYPE = 2, VU_ORIG = 4, VU_DEST = 8, VU_TSC = 16, VU_TMONO = 32, VU_PAYLOAD = 64 };
#define VU_TOUT 127

int msg_depuis_json(const char *ligne, msg_t *m, char *erreur, size_t taille_erreur)
{
    lecteur_t l = { ligne, erreur, taille_erreur, 0 };
    int vus = 0;
    memset(m, 0, sizeof *m);
    if (erreur && taille_erreur)
        erreur[0] = '\0';

    if (attendre(&l, '{') != 0)
        return -1;
    for (;;) {
        char cle[MSG_CLE_MAX], texte[MSG_TEXTE_MAX];
        if (lire_chaine(&l, cle, sizeof cle) != 0 || attendre(&l, ':') != 0)
            return -1;

        if (strcmp(cle, "id") == 0) {
            if (lire_chaine(&l, m->id, sizeof m->id) != 0) return -1;
            vus |= VU_ID;
        } else if (strcmp(cle, "type") == 0) {
            if (lire_chaine(&l, texte, sizeof texte) != 0) return -1;
            m->type = msg_type_depuis_nom(texte);
            if (m->type == MSG_INCONNU)
                return echec(&l, "type de message inconnu : %s", texte);
            vus |= VU_TYPE;
        } else if (strcmp(cle, "origine") == 0) {
            if (lire_chaine(&l, m->origine, sizeof m->origine) != 0) return -1;
            vus |= VU_ORIG;
        } else if (strcmp(cle, "destination") == 0) {
            if (lire_chaine(&l, m->destination, sizeof m->destination) != 0) return -1;
            vus |= VU_DEST;
        } else if (strcmp(cle, "t_scenario") == 0) {
            if (lire_chaine(&l, m->t_scenario, sizeof m->t_scenario) != 0) return -1;
            vus |= VU_TSC;
        } else if (strcmp(cle, "t_mono_ns") == 0) {
            if (lire_entier64(&l, &m->t_mono_ns) != 0) return -1;
            vus |= VU_TMONO;
        } else if (strcmp(cle, "payload") == 0) {
            if (lire_payload(&l, m) != 0) return -1;
            vus |= VU_PAYLOAD;
        } else {
            return echec(&l, "champ inattendu : %s", cle);
        }

        blancs(&l);
        if (*l.p == ',') { l.p++; continue; }
        if (*l.p == '}') { l.p++; break; }
        return echec(&l, "',' ou '}' attendu");
    }
    blancs(&l);
    if (*l.p != '\0')
        return echec(&l, "texte en trop apres le message");
    if (vus != VU_TOUT)
        return echec(&l, "champ obligatoire manquant (id, type, origine, destination, "
                         "t_scenario, t_mono_ns, payload)");
    return 0;
}

/*
 * routage.c - acheminement par type de message (voir routage.h).
 */
#include "routage.h"

#include "horloge.h"
#include "journal.h"
#include "noeud_a.h"
#include "noeud_c.h"
#include "noeud_d.h"
#include "reseau.h"

#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

static atomic_long compteur = 0;
static char        locaux[4] = "ACD";

void routage_configurer(const char *l)
{
    snprintf(locaux, sizeof locaux, "%s", l);
}

static char destinataire(msg_type_t t)
{
    switch (t) {
    case MSG_GATE_REQ:    return 'A';
    case MSG_EVENT:
    case MSG_RISK:
    case MSG_GATE_ACK:    return 'C';
    case MSG_QUEUE_LEVEL:
    case MSG_GROUP_REQ:   return 'D';
    default:              return 0;
    }
}

void routage_id(char noeud, char *id, size_t taille)
{
    snprintf(id, taille, "%c-%04ld", noeud, atomic_fetch_add(&compteur, 1) + 1);
}

void routage_init_msg(msg_t *m, msg_type_t type, char origine, const char *destination)
{
    char id[MSG_ID_MAX], sc[12], orig[2] = { origine, '\0' };
    routage_id(origine, id, sizeof id);
    horloge_scenario_texte(sc, sizeof sc);
    msg_init(m, type, id, orig, destination, sc);
}

void routage_local(const msg_t *m)
{
    char d = destinataire(m->type);
    if (!d || !strchr(locaux, d)) {
        journal_ecrire("ROUT", "message %s de type %s sans destinataire dans ce processus", m->id,
                       msg_type_nom(m->type));
        return;
    }
    switch (m->type) {
    case MSG_GATE_REQ:
        noeud_a_recevoir(m);
        break;
    case MSG_EVENT:
    case MSG_RISK:
    case MSG_GATE_ACK:
        noeud_c_recevoir(m);
        break;
    case MSG_QUEUE_LEVEL:
    case MSG_GROUP_REQ:
        noeud_d_recevoir(m);
        break;
    default:
        break;
    }
}

void routage_envoyer(msg_t *m)
{
    m->t_mono_ns = mono_ns();
    char d = destinataire(m->type);
    if (d && !strchr(locaux, d)) {
        if (reseau_envoyer(d, m) != 0)
            journal_ecrire("ROUT", "%s %s vers %c perdu (file reseau pleine)", msg_type_nom(m->type),
                           m->id, d);
        return;
    }
    routage_local(m);
}

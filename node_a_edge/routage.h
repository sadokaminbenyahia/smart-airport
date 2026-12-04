/*
 * routage.h - acheminement des messages entre les noeuds d'un meme processus.
 *
 * Le destinataire depend du type : GATE_REQ -> A ; EVENT, RISK, GATE_ACK -> C ;
 * QUEUE_LEVEL, GROUP_REQ -> D.
 *   - noeud local (--role all, ou role du processus) : remis directement a la file de la
 *     tache destinataire ;
 *   - noeud distant (M7) : depose dans la file sortante de la liaison TCP (common/reseau.h),
 *     sans jamais attendre. Le code des taches est le meme dans les deux cas.
 *
 * Le noeud B (Python) est toujours distant : C lui parle par TCP (node_c_decision/decision.c).
 */
#ifndef ROUTAGE_H
#define ROUTAGE_H

#include "protocole.h"

#include <stddef.h>

/* Noeuds executes dans ce processus : "ACD" (par defaut), "A", "C" ou "D". */
void routage_configurer(const char *locaux);

/* Horodate le message (t_mono_ns) et le remet a son destinataire selon son type. */
void routage_envoyer(msg_t *m);

/* Remise a une tache de ce processus ; appele aussi par les threads de reception reseau. */
void routage_local(const msg_t *m);

/* Identifiant unique "A-0007" pour un message emis par le noeud donne. */
void routage_id(char noeud, char *id, size_t taille);

/* Prepare un message interne date avec l'horloge du scenario. */
void routage_init_msg(msg_t *m, msg_type_t type, char origine, const char *destination);

#endif

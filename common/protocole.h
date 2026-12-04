/*
 * protocole.h - format unique des messages echanges entre les noeuds.
 *
 * Un message = une ligne JSON terminee par '\n', envoyee sur TCP :
 *
 *   {"id":"evt-0001","type":"FLIGHT_DELAY","origine":"SIM","destination":"A",
 *    "t_scenario":"10:05:00","t_mono_ns":81234567890123,
 *    "payload":{"vol":"TU701","retard_min":20,"passagers":240,"correspondances":35}}
 *
 * - t_scenario : heure simulee de l'aeroport (hh:mm:ss), 1 min de scenario = 1 s reelle.
 *   Elle date les vols et alimente l'IA. Jamais utilisee pour une deadline.
 * - t_mono_ns  : CLOCK_MONOTONIC de l'emetteur au moment de l'envoi, en nanosecondes.
 *   Sert aux mesures (deadlines, temps de reponse, temps de transit).
 * - payload    : objet a un seul niveau ; valeurs texte, nombre ou booleen.
 *
 * Ce format est fige au M1 : le changer plus tard casserait tous les noeuds.
 * Aucune allocation dynamique : tailles fixes, utilisable dans une tache temps reel.
 */
#ifndef PROTOCOLE_H
#define PROTOCOLE_H

#include <stddef.h>
#include <stdint.h>

#define MSG_LIGNE_MAX   1024   /* taille maximale d'une ligne JSON, '\n' compris */
#define MSG_CHAMPS_MAX  16     /* champs du payload */
#define MSG_CLE_MAX     24
#define MSG_TEXTE_MAX   48
#define MSG_ID_MAX      24
#define MSG_NOEUD_MAX   8

typedef enum {
    MSG_INCONNU = 0,
    /* entrees, envoyees par le simulateur */
    MSG_FLIGHT_DELAY,   /* Sim -> A : vol, retard                   */
    MSG_GATE_DOWN,      /* Sim -> A : porte hors service            */
    MSG_GATE_RELEASE,   /* Sim -> A : porte liberee, vol parti      */
    MSG_QUEUE_LEVEL,    /* Sim -> D : zone, personnes en file       */
    /* echanges internes */
    MSG_EVENT,          /* A -> C : evenement valide                */
    MSG_PREDICT_REQ,    /* C -> B : variables d'entree de l'IA      */
    MSG_RISK,           /* B -> C : risque, temps d'inference       */
    MSG_GATE_REQ,       /* C -> A : vol, priorite, porte souhaitee  */
    MSG_GATE_ACK,       /* A -> C : porte attribuee ou refus        */
    MSG_GROUP_REQ,      /* C -> D : groupe, porte, priorite         */
    /* sortie */
    MSG_DECISION,       /* C -> journal : actions, temps de reponse */
    /* M7 : mesure des liaisons entre noeuds (ajoutes a la fin : les noms ne changent pas) */
    MSG_PING,           /* noeud -> noeud : presentation, sonde d'aller-retour */
    MSG_PONG,           /* reponse immediate du thread reseau, sans passer par une tache */
    MSG_NB_TYPES
} msg_type_t;

typedef enum { VAL_TEXTE, VAL_NOMBRE, VAL_BOOLEEN } val_kind_t;

typedef struct {
    char       cle[MSG_CLE_MAX];
    val_kind_t kind;
    char       texte[MSG_TEXTE_MAX];  /* VAL_TEXTE                    */
    double     nombre;                /* VAL_NOMBRE et VAL_BOOLEEN (0/1) */
} msg_champ_t;

typedef struct {
    char        id[MSG_ID_MAX];
    msg_type_t  type;
    char        origine[MSG_NOEUD_MAX];
    char        destination[MSG_NOEUD_MAX];
    char        t_scenario[12];       /* "hh:mm:ss" */
    int64_t     t_mono_ns;
    int         nb_champs;
    msg_champ_t champs[MSG_CHAMPS_MAX];
} msg_t;

/* Noms des types <-> valeurs de l'enumeration. */
const char *msg_type_nom(msg_type_t t);
msg_type_t  msg_type_depuis_nom(const char *nom);

/* Initialise un message vide (type, origine, destination, heure du scenario). */
void msg_init(msg_t *m, msg_type_t type, const char *id,
              const char *origine, const char *destination, const char *t_scenario);

/* Ajout de champs au payload ; renvoie 0, ou -1 si le payload est plein. */
int msg_ajouter_texte(msg_t *m, const char *cle, const char *valeur);
int msg_ajouter_nombre(msg_t *m, const char *cle, double valeur);
int msg_ajouter_booleen(msg_t *m, const char *cle, int valeur);

/* Lecture du payload : NULL ou -1 si le champ est absent ou d'un autre type. */
const char *msg_texte(const msg_t *m, const char *cle);
int         msg_nombre(const msg_t *m, const char *cle, double *valeur);

/* Ecrit le message en une ligne JSON (sans '\n') ; renvoie sa longueur, ou -1. */
int msg_vers_json(const msg_t *m, char *ligne, size_t taille);

/* Lit une ligne JSON ; renvoie 0, ou -1 avec une explication dans erreur. */
int msg_depuis_json(const char *ligne, msg_t *m, char *erreur, size_t taille_erreur);

/* Payload lisible pour l'affichage : "vol=TU701 retard_min=20". */
void msg_payload_texte(const msg_t *m, char *sortie, size_t taille);

#endif

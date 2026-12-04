/*
 * test_protocole.c - verifie l'ecriture et la lecture des messages JSON.
 * Execution : make test
 */
#include "../common/horloge.h"
#include "../common/protocole.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int echecs = 0;

#define VERIFIER(cond)                                                     \
    do {                                                                   \
        if (!(cond)) {                                                     \
            printf("  ECHEC ligne %d : %s\n", __LINE__, #cond);            \
            echecs++;                                                      \
        }                                                                  \
    } while (0)

static void aller_retour(void)
{
    printf("[1] Ecriture puis relecture d'un FLIGHT_DELAY\n");
    msg_t m, r;
    char ligne[MSG_LIGNE_MAX], err[128];
    double v;

    msg_init(&m, MSG_FLIGHT_DELAY, "evt-0001", "SIM", "A", "10:05:00");
    m.t_mono_ns = 81234567890123LL;
    msg_ajouter_texte(&m, "vol", "TU701");
    msg_ajouter_nombre(&m, "retard_min", 20);
    msg_ajouter_nombre(&m, "risque", 0.87);
    msg_ajouter_booleen(&m, "prioritaire", 1);
    msg_ajouter_texte(&m, "note", "porte \"G12\" \\ HS");

    int n = msg_vers_json(&m, ligne, sizeof ligne);
    printf("  %s\n", ligne);
    VERIFIER(n > 0);
    VERIFIER(strstr(ligne, "\"retard_min\":20,") != NULL);      /* entier sans .0 */
    VERIFIER(msg_depuis_json(ligne, &r, err, sizeof err) == 0);
    VERIFIER(r.type == MSG_FLIGHT_DELAY);
    VERIFIER(strcmp(r.id, "evt-0001") == 0);
    VERIFIER(strcmp(r.origine, "SIM") == 0 && strcmp(r.destination, "A") == 0);
    VERIFIER(strcmp(r.t_scenario, "10:05:00") == 0);
    VERIFIER(r.t_mono_ns == 81234567890123LL);
    VERIFIER(r.nb_champs == 5);
    VERIFIER(msg_texte(&r, "vol") && strcmp(msg_texte(&r, "vol"), "TU701") == 0);
    VERIFIER(msg_nombre(&r, "retard_min", &v) == 0 && v == 20.0);
    VERIFIER(msg_nombre(&r, "risque", &v) == 0 && fabs(v - 0.87) < 1e-9);
    VERIFIER(msg_nombre(&r, "prioritaire", &v) == 0 && v == 1.0);
    VERIFIER(strcmp(msg_texte(&r, "note"), "porte \"G12\" \\ HS") == 0);
    VERIFIER(msg_texte(&r, "absent") == NULL);
    VERIFIER(msg_nombre(&r, "vol", &v) == -1);                  /* texte, pas nombre */
}

static void ligne_injecteur(void)
{
    printf("[2] Ligne produite par sim/injecteur.py (accents en UTF-8, espaces)\n");
    const char *ligne =
        "{\"id\": \"evt-0002\", \"type\": \"GATE_DOWN\", \"origine\": \"SIM\", "
        "\"destination\": \"A\", \"t_scenario\": \"10:10:00\", \"t_mono_ns\": 5, "
        "\"payload\": {\"porte\": \"G12\", \"cause\": \"passerelle bloqu\xc3\xa9" "e\"}}";
    msg_t r;
    char err[128];
    VERIFIER(msg_depuis_json(ligne, &r, err, sizeof err) == 0);
    VERIFIER(r.type == MSG_GATE_DOWN);
    VERIFIER(strcmp(msg_texte(&r, "cause"), "passerelle bloqu\xc3\xa9" "e") == 0);
}

static void reponse_noeud_b(void)
{
    printf("[2b] Reponse RISK produite par node_b_ai/server.py\n");
    const char *ligne =
        "{\"id\":\"risk-req-0001\",\"type\":\"RISK\",\"origine\":\"B\",\"destination\":\"C\","
        "\"t_scenario\":\"10:05:00\",\"t_mono_ns\":123456789,\"payload\":{\"requete\":\"req-0001\","
        "\"vol\":\"TU701\",\"risque\":0.844,\"prioritaire\":true,\"seuil\":0.2997,"
        "\"inference_ms\":6.818,\"attente_ms\":0.246,\"modele\":\"For\xc3\xaat al\xc3\xa9" "atoire\"}}";
    msg_t r;
    char err[128];
    double v;
    VERIFIER(msg_depuis_json(ligne, &r, err, sizeof err) == 0);
    VERIFIER(r.type == MSG_RISK);
    VERIFIER(msg_nombre(&r, "risque", &v) == 0 && fabs(v - 0.844) < 1e-9);
    VERIFIER(msg_nombre(&r, "prioritaire", &v) == 0 && v == 1.0);
    VERIFIER(msg_nombre(&r, "inference_ms", &v) == 0 && fabs(v - 6.818) < 1e-9);
    VERIFIER(msg_texte(&r, "vol") && strcmp(msg_texte(&r, "vol"), "TU701") == 0);
}

static void rejets(void)
{
    printf("[3] Messages invalides rejetes\n");
    static const char *const mauvais[] = {
        "",
        "pas du json",
        "{\"id\":\"x\"}",                                                   /* champs manquants */
        "{\"id\":\"x\",\"type\":\"VOL_FANTOME\",\"origine\":\"SIM\",\"destination\":\"A\","
        "\"t_scenario\":\"10:00:00\",\"t_mono_ns\":1,\"payload\":{}}",       /* type inconnu */
        "{\"id\":\"x\",\"type\":\"EVENT\",\"origine\":\"A\",\"destination\":\"C\","
        "\"t_scenario\":\"10:00:00\",\"t_mono_ns\":1,\"payload\":{\"a\":[1]}}", /* tableau */
        "{\"id\":\"x\",\"type\":\"EVENT\",\"origine\":\"A\",\"destination\":\"C\","
        "\"t_scenario\":\"10:00:00\",\"t_mono_ns\":1.5,\"payload\":{}}",     /* t_mono non entier */
        "{\"id\":\"x\",\"type\":\"EVENT\",\"origine\":\"A\",\"destination\":\"C\","
        "\"t_scenario\":\"10:00:00\",\"t_mono_ns\":1,\"payload\":{}} reste", /* texte en trop */
        "{\"id\":\"x\",\"type\":\"EVENT\",\"origine\":\"A\",\"destination\":\"C\","
        "\"t_scenario\":\"10:00:00\",\"t_mono_ns\":1,\"payload\":{},\"bonus\":1}", /* champ inconnu */
        "{\"id\":\"x\",\"type\":\"EVENT\",\"origine\":\"A\",\"destination\":\"C\","
        "\"t_scenario\":\"10:00:00\",\"t_mono_ns\":1,\"payload\":{\"t\":\"\\u00e9\"}}", /* \\u */
    };
    for (size_t i = 0; i < sizeof mauvais / sizeof mauvais[0]; i++) {
        msg_t r;
        char err[128];
        int rc = msg_depuis_json(mauvais[i], &r, err, sizeof err);
        VERIFIER(rc == -1);
        VERIFIER(err[0] != '\0');
        printf("  rejet %zu : %s\n", i + 1, err);
    }
}

static void limites(void)
{
    printf("[4] Limites : payload plein, ligne trop courte, types\n");
    msg_t m;
    char petit[32];
    msg_init(&m, MSG_DECISION, "dec-1", "C", "J", "10:05:01");
    for (int i = 0; i < MSG_CHAMPS_MAX; i++) {
        char cle[8];
        snprintf(cle, sizeof cle, "c%d", i);
        VERIFIER(msg_ajouter_nombre(&m, cle, i) == 0);
    }
    VERIFIER(msg_ajouter_nombre(&m, "trop", 1) == -1);
    VERIFIER(msg_vers_json(&m, petit, sizeof petit) == -1);
    for (int t = MSG_INCONNU + 1; t < MSG_NB_TYPES; t++)
        VERIFIER((int)msg_type_depuis_nom(msg_type_nom((msg_type_t)t)) == t);
    VERIFIER(msg_type_nom((msg_type_t)99) != NULL);
}

static void horloge_scenario(void)
{
    printf("[5] Horloge du scenario\n");
    char h[16];
    VERIFIER(scenario_secondes("10:05:00") == 36300);
    VERIFIER(scenario_secondes("10:05") == 36300);
    VERIFIER(scenario_secondes("10:61:00") == -1);
    VERIFIER(scenario_secondes("midi") == -1);
    scenario_format(36300 + 7, h, sizeof h);
    VERIFIER(strcmp(h, "10:05:07") == 0);
    int64_t a = mono_ns(), b = mono_ns();
    VERIFIER(b >= a);
}

int main(void)
{
    aller_retour();
    ligne_injecteur();
    reponse_noeud_b();
    rejets();
    limites();
    horloge_scenario();
    printf("\n%s (%d echec(s))\n", echecs ? "TESTS EN ECHEC" : "TOUS LES TESTS PASSENT", echecs);
    return echecs ? 1 : 0;
}

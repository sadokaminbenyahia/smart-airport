## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.181 | 0.096 | 209.293 | 171.626 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.404 | 0.074 | 6.332 | 1.063 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:12 | TU701 | retard | G12 | — | repli (delai IA depasse) | oui | 40 | 200.045 | 200.267 | 200.393 |
| 10:10:12 | TU701 | porte_hs | G15 | — | repli (delai IA depasse) | oui | 40 | 200.059 | 200.203 | 200.310 |
| 10:10:24 | TU701 | file | G15 | — | repli (delai IA depasse) | oui | 40 | 200.100 | 209.279 | 400.479 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 119 | 122 | 0 | 0 | 0 | 0 | 17.5 | 60.2 | 118 | 0.120 | 0.348 | 0.548 |
| D | entrante | 1 | 129 | 128 | 0 | 0 | 0 | 0 | 18.2 | 15.8 | 0 | — | — | — |

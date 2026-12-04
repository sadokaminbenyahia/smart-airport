## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.192 | 0.088 | 8.340 | 4.517 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 41 | 5.000 | 0.505 | 0.031 | 10.727 | 0.879 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:15:01 | TU702 | retard | G10 | 0.167 | IA | non | 33 | 8.052 | 8.312 | 8.475 |
| 10:15:03 | TU703 | retard | G11 | 0.741 | IA | oui | 44 | 7.011 | 7.126 | 27.316 |
| 10:15:05 | TU701 | retard | G12 | 0.839 | IA | oui | 46 | 6.884 | 7.024 | 27.263 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 398 | 402 | 0 | 0 | 0 | 0 | 20.9 | 76.7 | 398 | 0.148 | 0.284 | 1.627 |
| D | entrante | 1 | 406 | 405 | 0 | 0 | 0 | 0 | 18.7 | 18.3 | 0 | — | — | — |

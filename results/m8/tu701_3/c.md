## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.172 | 0.106 | 8.353 | 5.442 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.523 | 0.109 | 7.317 | 1.894 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.538 | IA | oui | 40 | 7.655 | 7.813 | 7.970 |
| 10:10:00 | TU701 | porte_hs | G15 | 0.514 | IA | oui | 40 | 8.125 | 8.330 | 8.489 |
| 10:10:24 | TU701 | file | G15 | 0.844 | IA | oui | 46 | 5.452 | 5.534 | 412.619 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 119 | 122 | 0 | 0 | 0 | 0 | 21.5 | 68.7 | 118 | 0.143 | 0.288 | 0.882 |
| D | entrante | 1 | 128 | 127 | 0 | 0 | 0 | 0 | 21.0 | 20.1 | 0 | — | — | — |

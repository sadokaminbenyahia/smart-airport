## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.168 | 0.112 | 18.860 | 9.594 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.475 | 0.089 | 6.598 | 1.514 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.538 | IA | oui | 40 | 10.914 | 11.042 | 11.222 |
| 10:10:01 | TU701 | porte_hs | G15 | 0.514 | IA | oui | 40 | 18.603 | 18.839 | 19.118 |
| 10:10:25 | TU701 | file | G15 | 0.844 | IA | oui | 46 | 8.288 | 8.408 | 418.517 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 119 | 122 | 0 | 0 | 0 | 0 | 22.0 | 66.7 | 118 | 0.142 | 0.342 | 0.659 |
| D | entrante | 1 | 128 | 127 | 0 | 0 | 0 | 0 | 29.7 | 25.5 | 0 | — | — | — |

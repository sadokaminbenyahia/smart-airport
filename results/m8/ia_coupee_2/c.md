## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.230 | 0.154 | 200.645 | 150.400 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.516 | 0.108 | 7.612 | 1.854 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:12 | TU701 | retard | G12 | — | repli (delai IA depasse) | oui | 40 | 200.243 | 200.498 | 200.635 |
| 10:10:12 | TU701 | porte_hs | G15 | — | repli (delai IA depasse) | oui | 40 | 200.256 | 200.613 | 200.805 |
| 10:10:34 | TU701 | file | G15 | — | repli (delai IA depasse) | oui | 40 | 200.207 | 200.383 | 573.698 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 120 | 123 | 0 | 0 | 0 | 0 | 20.5 | 56.6 | 119 | 0.118 | 0.476 | 0.481 |
| D | entrante | 1 | 129 | 128 | 0 | 0 | 0 | 0 | 24.9 | 21.8 | 0 | — | — | — |

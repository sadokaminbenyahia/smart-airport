## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.209 | 0.132 | 200.493 | 150.237 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.291 | 0.070 | 4.960 | 1.214 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:12 | TU701 | retard | G12 | — | repli (delai IA depasse) | oui | 40 | 200.086 | 200.223 | 200.303 |
| 10:10:12 | TU701 | porte_hs | G15 | — | repli (delai IA depasse) | oui | 40 | 200.153 | 200.458 | 200.623 |
| 10:10:32 | TU701 | file | G15 | — | repli (delai IA depasse) | oui | 40 | 200.050 | 200.171 | 546.635 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 120 | 123 | 0 | 0 | 0 | 0 | 21.4 | 70.0 | 119 | 0.138 | 0.260 | 0.387 |
| D | entrante | 1 | 129 | 128 | 0 | 0 | 0 | 0 | 17.6 | 16.4 | 0 | — | — | — |

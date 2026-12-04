## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.214 | 0.138 | 7.840 | 5.661 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.376 | 0.134 | 7.151 | 2.185 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.849 | IA | oui | 46 | 7.234 | 7.370 | 7.562 |
| 10:08:00 | TU701 | porte_hs | G15 | 0.835 | IA | oui | 46 | 7.521 | 7.811 | 7.968 |
| 10:10:23 | TU701 | file | G15 | 0.958 | IA | oui | 48 | 7.233 | 7.359 | 387.047 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 118 | 121 | 0 | 0 | 0 | 0 | 21.1 | 65.6 | 117 | 0.143 | 0.443 | 1.276 |
| D | entrante | 1 | 128 | 127 | 0 | 0 | 0 | 0 | 26.9 | 19.8 | 0 | — | — | — |

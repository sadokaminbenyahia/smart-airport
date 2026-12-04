## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.139 | 0.075 | 7.360 | 3.664 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 164 | 5.000 | 0.401 | 0.018 | 15.336 | 0.378 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.538 | IA | oui | 40 | 4.078 | 4.190 | 4.253 |
| 10:10:00 | TU701 | porte_hs | G15 | 0.514 | IA | oui | 40 | 6.486 | 6.686 | 6.833 |
| 10:10:15 | TU701 | file | G15 | 0.844 | IA | oui | 46 | 7.183 | 7.334 | 260.057 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 1631 | 1634 | 0 | 0 | 0 | 0 | 11.7 | 14.2 | 1630 | 0.046 | 0.154 | 1.318 |
| D | entrante | 2 | 1622 | 1622 | 0 | 0 | 0 | 0 | 15.1 | 15.5 | 0 | — | — | — |
| X | entrante | 7 | 264607 | 264607 | 0 | 0 | 0 | 253504 | 19.2 | 21.4 | 0 | — | — | — |

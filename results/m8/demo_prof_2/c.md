## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.196 | 0.139 | 8.859 | 6.322 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.385 | 0.125 | 7.059 | 1.942 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.849 | IA | oui | 46 | 8.696 | 8.834 | 9.019 |
| 10:08:00 | TU701 | porte_hs | G15 | 0.835 | IA | oui | 46 | 7.505 | 7.752 | 7.940 |
| 10:10:24 | TU701 | file | G15 | 0.958 | IA | oui | 48 | 8.485 | 8.612 | 408.029 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 119 | 122 | 0 | 0 | 0 | 0 | 22.3 | 65.3 | 118 | 0.144 | 0.245 | 0.640 |
| D | entrante | 1 | 128 | 127 | 0 | 0 | 0 | 0 | 28.8 | 21.6 | 0 | — | — | — |

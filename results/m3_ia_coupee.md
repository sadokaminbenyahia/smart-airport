## Mesures de l'execution

Ordonnancement : SCHED_FIFO, priorites fixes DM, un seul coeur. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 3 | 1.000 | 0.058 | 0.034 | 0.085 | 0.057 | 0 | 1 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 1 | 2.000 | 0.007 | 0.007 | 0.029 | 0.029 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 117 | 5.000 | 0.009 | 0.006 | 0.807 | 0.270 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 1 | 3.000 | 0.005 | 0.005 | 0.009 | 0.009 | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.405 | 0.204 | 200.265 | 150.143 | 0 | 0 |
| T6 | D | Chemin passager | sporadique | 60 | 100 | 300 | 3 | 10.000 | 0.016 | 0.013 | 0.089 | 0.068 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 24 | 20.000 | 0.021 | 0.003 | 0.821 | 0.299 | 0 | 0 |
| T7 | D | Notification du groupe | sporadique | 54 | 100 | 500 | 3 | 2.000 | 0.007 | 0.006 | 0.015 | 0.013 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 12 | 5.000 | 1.735 | 0.229 | 26.259 | 3.386 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|
| 10:05:12 | TU701 | retard | G12 | — | repli (delai IA depasse) | oui | 200.096 | 200.155 | 200.199 |
| 10:10:12 | TU701 | porte_hs | G15 | — | repli (delai IA depasse) | oui | 200.171 | 200.217 | 200.263 |
| 10:10:39 | TU701 | file | G15 | — | repli (delai IA depasse) | oui | 200.045 | 200.083 | 665.625 |

Etat final des portes : G10:TU702 G11:TU703 G12:HS G15:TU701 G18:libre. Bus libres : 4 / 5.

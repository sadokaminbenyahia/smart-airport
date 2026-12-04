## Mesures de l'execution

Ordonnancement : SCHED_FIFO, priorites fixes DM, un seul coeur. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 5 | 1.000 | 0.110 | 0.055 | 0.301 | 0.111 | 0 | 1 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 2 | 2.000 | 0.262 | 0.137 | 0.283 | 0.160 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 217 | 5.000 | 0.114 | 0.006 | 2.435 | 0.566 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 2 | 3.000 | 0.012 | 0.010 | 0.020 | 0.017 | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.249 | 0.168 | 10.812 | 6.741 | 0 | 0 |
| T6 | D | Chemin passager | sporadique | 60 | 100 | 300 | 4 | 10.000 | 0.045 | 0.019 | 0.121 | 0.064 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 44 | 20.000 | 0.011 | 0.002 | 1.098 | 0.421 | 0 | 0 |
| T7 | D | Notification du groupe | sporadique | 54 | 100 | 500 | 4 | 2.000 | 0.006 | 0.005 | 0.045 | 0.019 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 22 | 5.000 | 1.605 | 0.163 | 19.453 | 2.420 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.538 | IA | oui | 10.625 | 10.785 | 10.825 |
| 10:08:00 | TU702 | retard | G10 | 0.025 | IA | non | 6.860 | 6.896 | 6.950 |
| 10:10:00 | TU701 | porte_hs | G15 | 0.514 | IA | oui | 6.757 | 6.876 | 7.155 |
| 10:10:01 | TU702 | porte_hs | G18 | 0.025 | IA | non | 8.992 | 9.034 | 29.319 |

Etat final des portes : G10:HS G11:TU703 G12:libre G15:TU701 G18:TU702. Bus libres : 4 / 5.
Controle du moniteur des portes : coherent.

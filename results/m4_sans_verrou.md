## Mesures de l'execution

Ordonnancement : SCHED_FIFO, priorites fixes DM, un seul coeur. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 5 | 1.000 | 0.095 | 0.065 | 0.111 | 0.086 | 0 | 1 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 2 | 2.000 | 0.011 | 0.010 | 0.058 | 0.041 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 217 | 5.000 | 0.071 | 0.007 | 0.791 | 0.213 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 2 | 3.000 | 0.114 | 0.083 | 0.475 | 0.431 | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.378 | 0.188 | 15.159 | 9.807 | 0 | 0 |
| T6 | D | Chemin passager | sporadique | 60 | 100 | 300 | 4 | 10.000 | 0.030 | 0.016 | 0.085 | 0.056 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 44 | 20.000 | 0.016 | 0.002 | 0.591 | 0.233 | 0 | 0 |
| T7 | D | Notification du groupe | sporadique | 54 | 100 | 500 | 4 | 2.000 | 0.046 | 0.026 | 0.050 | 0.036 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 22 | 5.000 | 1.638 | 0.204 | 18.772 | 2.669 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.538 | IA | oui | 14.450 | 14.546 | 14.616 |
| 10:08:00 | TU702 | retard | G10 | 0.025 | IA | non | 10.698 | 10.736 | 10.783 |
| 10:10:00 | TU701 | porte_hs | G15 | 0.514 | IA | oui | 14.637 | 15.132 | 15.256 |
| 10:10:01 | TU702 | porte_hs | G18 | 0.025 | IA | non | 8.000 | 8.502 | 28.549 |

Etat final des portes : G10:HS G11:TU703 G12:libre G15:TU701 G18:TU702. Bus libres : 4 / 5.
Controle du moniteur des portes : INCOHERENT, semaphore 2, portes libres 1, dette 0.

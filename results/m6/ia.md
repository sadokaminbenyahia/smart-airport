## Mesures de l'execution

Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 4 | 1.000 | 0.063 | 0.054 | 0.248 | 0.141 | 0 | 2 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 0 | 2.000 | — | — | — | — | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 397 | 5.000 | 0.108 | 0.008 | 1.882 | 0.442 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 0 | 3.000 | — | — | — | — | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.249 | 0.123 | 8.847 | 4.828 | 0 | 0 |
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.012 | 0.011 | 0.076 | 0.062 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 80 | 20.000 | 0.037 | 0.005 | 1.620 | 0.408 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.010 | 0.009 | 0.035 | 0.029 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 40 | 5.000 | 2.460 | 0.136 | 36.933 | 2.065 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:15:01 | TU702 | retard | G10 | 0.167 | IA | non | 33 | 8.761 | 8.814 | 8.867 |
| 10:15:03 | TU703 | retard | G11 | 0.741 | IA | oui | 44 | 7.244 | 7.283 | 27.459 |
| 10:15:03 | TU701 | retard | G12 | 0.839 | IA | oui | 46 | 7.599 | 7.889 | 27.846 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU702 | 12 | 0.167 | 33 | à pied | — | — | — | 11:44:36 | 12:07:36 | 12:17:00 | tenue | 10:15:01 | 9.0 |
| TU703 | 28 | 0.741 | 44 | bus B2 | 2 | 10:15:03 | 11:00:44 | 11:08:24 | 11:12:18 | 11:27:00 | tenue | 11:00:44 | 22889.8 |
| TU701 | 35 | 0.839 | 46 | bus B1 | 1 | 10:15:03 | 10:50:44 | 10:47:45 | 10:54:34 | 11:02:00 | tenue | 10:50:44 | 17869.8 |

Correspondances tenues : 75 / 75 passagers.

Etat final des portes : G10:TU702 G11:TU703 G12:TU701 G15:libre G18:libre. Bus libres : 2 / 5.
Controle du moniteur des portes : coherent.

## Mesures de l'execution

Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA en ordre fixe. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 4 | 1.000 | 0.066 | 0.052 | 0.346 | 0.164 | 0 | 2 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 0 | 2.000 | — | — | — | — | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 397 | 5.000 | 0.030 | 0.007 | 1.134 | 0.211 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 0 | 3.000 | — | — | — | — | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.286 | 0.127 | 8.166 | 4.747 | 0 | 0 |
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.014 | 0.012 | 0.113 | 0.079 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 80 | 20.000 | 0.048 | 0.004 | 0.491 | 0.209 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.019 | 0.013 | 0.051 | 0.035 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 40 | 5.000 | 2.244 | 0.117 | 59.963 | 2.370 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:15:00 | TU702 | retard | G10 | 0.167 | IA | non | 40 | 8.088 | 8.134 | 8.181 |
| 10:15:03 | TU703 | retard | G11 | 0.741 | IA | oui | 40 | 7.451 | 7.500 | 27.779 |
| 10:15:03 | TU701 | retard | G12 | 0.839 | IA | oui | 40 | 7.641 | 7.953 | 27.819 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU702 | 12 | 0.167 | 40 | à pied | — | — | — | 11:44:36 | 12:07:36 | 12:17:00 | tenue | 10:15:01 | 8.3 |
| TU703 | 28 | 0.741 | 40 | bus B1 | 1 | 10:15:03 | 10:50:55 | 11:08:24 | 11:12:18 | 11:27:00 | tenue | 10:50:55 | 17974.6 |
| TU701 | 35 | 0.839 | 40 | à pied | — | 10:15:03 | — | 10:47:45 | 11:18:01 | 11:02:00 | manquée | 10:58:10 | 21583.5 |

Correspondances tenues : 40 / 75 passagers.

Etat final des portes : G10:TU702 G11:TU703 G12:TU701 G15:libre G18:libre. Bus libres : 2 / 5.
Controle du moniteur des portes : coherent.

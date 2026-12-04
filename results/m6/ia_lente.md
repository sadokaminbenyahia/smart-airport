## Mesures de l'execution

Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 4 | 1.000 | 0.061 | 0.053 | 0.233 | 0.141 | 0 | 2 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 0 | 2.000 | — | — | — | — | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 397 | 5.000 | 0.028 | 0.007 | 1.073 | 0.208 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 0 | 3.000 | — | — | — | — | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 5 | 2.000 | 0.313 | 0.185 | 220.297 | 128.202 | 0 | 0 |
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.013 | 0.013 | 0.291 | 0.211 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 80 | 20.000 | 0.046 | 0.004 | 0.427 | 0.212 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.014 | 0.011 | 0.036 | 0.030 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 40 | 5.000 | 1.962 | 0.120 | 56.530 | 2.446 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:15:21 | TU702 | retard | G10 | — | repli (delai IA depasse) | non | 40 | 200.275 | 200.336 | 200.385 |
| 10:15:26 | TU703 | retard | G11 | — | repli (delai IA depasse) | oui | 40 | 39.993 | 220.237 | 240.397 |
| 10:15:28 | TU701 | retard | G12 | — | repli (delai IA depasse) | oui | 40 | 19.959 | 220.259 | 240.264 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU702 | 12 | — | 40 | à pied | — | — | — | 11:44:36 | 12:07:36 | 12:17:00 | tenue | 10:15:22 | 200.7 |
| TU703 | 28 | — | 40 | bus B1 | 1 | 10:15:26 | 10:50:49 | 11:08:24 | 11:12:18 | 11:27:00 | tenue | 10:50:49 | 17926.4 |
| TU701 | 35 | — | 40 | à pied | — | 10:15:29 | — | 10:47:45 | 11:18:01 | 11:02:00 | manquée | 10:58:10 | 21583.5 |

Correspondances tenues : 40 / 75 passagers.

Etat final des portes : G10:TU702 G11:TU703 G12:TU701 G15:libre G18:libre. Bus libres : 2 / 5.
Controle du moniteur des portes : coherent.

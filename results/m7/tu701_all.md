## Mesures de l'execution

Noeud(s) : ACD. Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 3 | 1.000 | 0.052 | 0.032 | 0.281 | 0.121 | 0 | 1 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 1 | 2.000 | 0.008 | 0.008 | 0.025 | 0.025 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 117 | 5.000 | 0.008 | 0.005 | 0.379 | 0.128 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 1 | 3.000 | 0.006 | 0.006 | 0.011 | 0.011 | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.401 | 0.173 | 7.716 | 4.613 | 0 | 0 |
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.009 | 0.007 | 0.057 | 0.046 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 24 | 20.000 | 0.025 | 0.003 | 0.354 | 0.138 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.007 | 0.005 | 0.016 | 0.013 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 12 | 5.000 | 1.678 | 0.217 | 27.623 | 4.157 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.538 | IA | oui | 40 | 7.645 | 7.691 | 7.730 |
| 10:10:00 | TU701 | porte_hs | G15 | 0.514 | IA | oui | 40 | 3.743 | 3.773 | 3.817 |
| 10:10:26 | TU701 | file | G15 | 0.844 | IA | oui | 46 | 6.871 | 6.905 | 434.021 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | 0.844 | 46 | bus B1 | 1 | 10:05:00 | 10:05:00 | 10:47:45 | 10:51:15 | 11:02:00 | tenue | 10:05:00 | 7.8 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

Etat final des portes : G10:TU702 G11:TU703 G12:HS G15:TU701 G18:libre.
Controle du moniteur des portes : coherent.

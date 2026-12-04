## Mesures de l'execution

Noeud(s) : ACD. Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 3 | 1.000 | 0.041 | 0.028 | 0.066 | 0.050 | 0 | 0 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 1 | 2.000 | 0.010 | 0.010 | 0.023 | 0.023 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 116 | 5.000 | 0.009 | 0.006 | 0.467 | 0.131 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 1 | 3.000 | 0.008 | 0.008 | 0.011 | 0.011 | 0 | 0 |
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 4 | 2.000 | 0.177 | 0.118 | 6.818 | 4.456 | 0 | 0 |
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.009 | 0.008 | 0.051 | 0.046 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 24 | 20.000 | 0.040 | 0.004 | 0.252 | 0.131 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.007 | 0.006 | 0.014 | 0.013 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 12 | 5.000 | 0.929 | 0.253 | 124.714 | 12.769 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:05:00 | TU701 | retard | G12 | 0.849 | IA | oui | 46 | 6.752 | 6.793 | 6.843 |
| 10:08:00 | TU701 | porte_hs | G15 | 0.835 | IA | oui | 46 | 4.797 | 4.829 | 4.879 |
| 10:10:28 | TU701 | file | G15 | 0.958 | IA | oui | 48 | 6.090 | 6.122 | 469.965 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | 0.958 | 48 | bus B1 | 1 | 10:05:00 | 10:05:00 | 10:52:45 | 10:56:15 | 11:02:00 | tenue | 10:05:00 | 6.9 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

Etat final des portes : G10:TU702 G11:TU703 G12:HS G15:TU701 G18:libre.
Controle du moniteur des portes : coherent.
Tri a l'entree de T0 : 0 mesure(s) de file remplacee(s) par une plus recente, 0 evenement(s) traite(s) avant un plus ancien (aucune attente devant T0, ou --entree fifo).

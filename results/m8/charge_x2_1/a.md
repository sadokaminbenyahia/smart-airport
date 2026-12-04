## Mesures de l'execution

Noeud(s) : A (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 59 | 1.000 | 0.053 | 0.029 | 0.417 | 0.066 | 0 | 5 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 2 | 2.000 | 0.018 | 0.017 | 0.183 | 0.166 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 212 | 5.000 | 0.053 | 0.005 | 1.054 | 0.155 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 2 | 3.000 | 0.020 | 0.020 | 0.064 | 0.060 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 22 | 5.000 | 0.474 | 0.264 | 16.658 | 6.486 | 0 | 0 |

Etat final des portes : G10:TU711 G11:TU712 G12:libre G30:TU714 G31:TU715 G32:TU716 G33:libre G34:TU718 G35:TU719 G36:TU720 G37:TU721 G38:TU722 G15:TU713 G18:TU717.
Controle du moniteur des portes : coherent.
Tri a l'entree de T0 : 0 mesure(s) de file remplacee(s) par une plus recente, 0 evenement(s) traite(s) avant un plus ancien (aucune attente devant T0, ou --entree fifo).

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | entrante | 1 | 233 | 215 | 0 | 0 | 0 | 0 | 40.0 | 27.6 | 0 | — | — | — |
| D | entrante | 1 | 251 | 212 | 0 | 0 | 0 | 0 | 43.8 | 31.1 | 0 | — | — | — |

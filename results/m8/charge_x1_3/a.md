## Mesures de l'execution

Noeud(s) : A (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 29 | 1.000 | 0.045 | 0.027 | 0.247 | 0.058 | 0 | 2 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 1 | 2.000 | 0.016 | 0.016 | 0.184 | 0.184 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 207 | 5.000 | 0.020 | 0.006 | 1.314 | 0.202 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 1 | 3.000 | 0.030 | 0.030 | 0.070 | 0.070 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 21 | 5.000 | 0.777 | 0.226 | 15.860 | 3.961 | 0 | 0 |

Etat final des portes : G10:TU711 G11:TU712 G12:libre G30:TU714 G31:TU715 G32:TU716 G33:TU717 G34:TU718 G35:TU719 G36:TU720 G37:TU721 G38:TU722 G15:TU713 G18:libre.
Controle du moniteur des portes : coherent.
Tri a l'entree de T0 : 0 mesure(s) de file remplacee(s) par une plus recente, 0 evenement(s) traite(s) avant un plus ancien (aucune attente devant T0, ou --entree fifo).

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | entrante | 1 | 219 | 210 | 0 | 0 | 0 | 0 | 41.9 | 27.3 | 0 | — | — | — |
| D | entrante | 1 | 226 | 207 | 0 | 0 | 0 | 0 | 39.5 | 27.6 | 0 | — | — | — |

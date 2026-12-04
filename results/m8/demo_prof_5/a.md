## Mesures de l'execution

Noeud(s) : A (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 3 | 1.000 | 0.034 | 0.021 | 0.062 | 0.038 | 0 | 0 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 1 | 2.000 | 0.007 | 0.007 | 0.054 | 0.054 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 116 | 5.000 | 0.019 | 0.005 | 0.565 | 0.200 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 1 | 3.000 | 0.008 | 0.008 | 0.032 | 0.032 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 12 | 5.000 | 0.430 | 0.085 | 8.086 | 1.864 | 0 | 0 |

Etat final des portes : G10:TU702 G11:TU703 G12:HS G15:TU701 G18:libre.
Controle du moniteur des portes : coherent.
Tri a l'entree de T0 : 0 mesure(s) de file remplacee(s) par une plus recente, 0 evenement(s) traite(s) avant un plus ancien (aucune attente devant T0, ou --entree fifo).

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | entrante | 1 | 122 | 120 | 0 | 0 | 0 | 0 | 38.8 | 32.6 | 0 | — | — | — |
| D | entrante | 1 | 118 | 117 | 0 | 0 | 0 | 0 | 28.7 | 22.7 | 0 | — | — | — |

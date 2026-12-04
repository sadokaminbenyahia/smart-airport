## Mesures de l'execution

Noeud(s) : A (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 3 | 1.000 | 0.041 | 0.034 | 0.073 | 0.060 | 0 | 0 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 1 | 2.000 | 0.018 | 0.018 | 0.159 | 0.159 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 117 | 5.000 | 0.138 | 0.007 | 0.893 | 0.208 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 1 | 3.000 | 0.019 | 0.019 | 0.065 | 0.065 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 12 | 5.000 | 0.253 | 0.064 | 8.111 | 1.954 | 0 | 0 |

Etat final des portes : G10:TU702 G11:TU703 G12:HS G15:TU701 G18:libre.
Controle du moniteur des portes : coherent.
Tri a l'entree de T0 : 0 mesure(s) de file remplacee(s) par une plus recente, 0 evenement(s) traite(s) avant un plus ancien (aucune attente devant T0, ou --entree fifo).

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | entrante | 1 | 122 | 120 | 0 | 0 | 0 | 0 | 39.7 | 25.8 | 0 | — | — | — |
| D | entrante | 1 | 118 | 117 | 0 | 0 | 0 | 0 | 43.4 | 26.3 | 0 | — | — | — |

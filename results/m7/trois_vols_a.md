## Mesures de l'execution

Noeud(s) : A (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 4 | 1.000 | 0.048 | 0.043 | 0.147 | 0.092 | 0 | 2 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 0 | 2.000 | — | — | — | — | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 398 | 5.000 | 0.034 | 0.004 | 1.376 | 0.198 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 0 | 3.000 | — | — | — | — | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 40 | 5.000 | 0.511 | 0.038 | 9.239 | 0.823 | 0 | 0 |

Etat final des portes : G10:TU702 G11:TU703 G12:TU701 G15:libre G18:libre.
Controle du moniteur des portes : coherent.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | entrante | 1 | 402 | 399 | 0 | 0 | 0 | 0 | 38.3 | 24.3 | 0 | — | — | — |
| D | entrante | 1 | 400 | 399 | 0 | 0 | 0 | 0 | 25.6 | 20.2 | 0 | — | — | — |

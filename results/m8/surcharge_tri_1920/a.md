## Mesures de l'execution

Noeud(s) : A (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 85 | 20 | 20 | 32 | 1.000 | 0.037 | 0.025 | 0.240 | 0.132 | 0 | 31 |
| T5 | A | Alerte critique (porte HS) | sporadique | 80 | 200 | 50 | 2 | 2.000 | 0.010 | 0.010 | 0.099 | 0.099 | 0 | 0 |
| T1 | A | Surveillance des vols | périodique | 75 | 100 | 100 | 24 | 5.000 | 0.011 | 0.004 | 0.224 | 0.080 | 0 | 0 |
| T4 (×3) | A | Allocation des portes | sporadique | 74 | 100 | 100 | 2 | 3.000 | 0.022 | 0.017 | 0.049 | 0.043 | 0 | 0 |
| T9 | A | Vidage du journal | périodique | 10 | 1000 | 1000 | 3 | 5.000 | 4.495 | 1.682 | 93.184 | 33.778 | 0 | 0 |

Etat final des portes : G10:TU711 G11:TU712 G12:libre G30:TU714 G31:TU715 G32:TU716 G33:libre G34:TU718 G35:TU719 G36:TU720 G37:TU721 G38:TU722 G15:TU713 G18:TU717.
Controle du moniteur des portes : coherent.
Tri a l'entree de T0 : 27 mesure(s) de file remplacee(s) par une plus recente, 4 evenement(s) traite(s) avant un plus ancien.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | entrante | 1 | 46 | 28 | 0 | 0 | 0 | 0 | 25.7 | 24.8 | 0 | — | — | — |
| D | entrante | 1 | 39 | 27 | 0 | 0 | 0 | 0 | 19.7 | 24.2 | 0 | — | — | — |

## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.016 | 0.012 | 0.092 | 0.066 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 25 | 20.000 | 0.038 | 0.006 | 0.366 | 0.128 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.009 | 0.007 | 0.019 | 0.014 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.360 | 0.071 | 7.239 | 1.449 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | — | 40 | bus B1 | 1 | 10:05:12 | 10:05:12 | 10:47:45 | 10:51:15 | 11:02:00 | tenue | 10:05:12 | 200.4 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 118 | 120 | 0 | 0 | 0 | 0 | 15.2 | 33.0 | 118 | 0.077 | 0.193 | 0.423 |
| C | sortante (je me connecte) | 1 | 127 | 129 | 0 | 0 | 0 | 0 | 11.5 | 15.9 | 125 | 0.049 | 0.146 | 0.400 |

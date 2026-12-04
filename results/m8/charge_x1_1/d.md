## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 77 | 10.000 | 0.110 | 0.015 | 0.260 | 0.097 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 42 | 20.000 | 0.037 | 0.014 | 0.607 | 0.247 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 77 | 2.000 | 0.091 | 0.007 | 0.100 | 0.014 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 21 | 5.000 | 1.884 | 1.055 | 28.855 | 16.440 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.046 | 31 | à pied | — | — | — | 11:02:33 | 11:26:54 | 11:50:00 | tenue | 10:01:16 | 7.7 |
| TU713 | 16 | 0.092 | 32 | à pied | — | — | — | 11:02:48 | 11:27:09 | 11:39:00 | tenue | 10:04:11 | 9.7 |
| TU715 | 37 | 0.034 | 31 | à pied | — | — | — | 11:04:51 | 11:31:46 | 12:16:00 | tenue | 10:07:17 | 8.4 |
| TU717 | 20 | 0.036 | 31 | à pied | — | — | — | 10:55:00 | 11:21:46 | 12:11:00 | tenue | 10:10:15 | 7.3 |
| TU719 | 25 | 0.122 | 32 | à pied | — | — | — | 11:36:15 | 12:06:01 | 12:18:00 | tenue | 10:13:05 | 6.8 |
| TU721 | 14 | 0.966 | 48 | bus B1 | 1 | 10:16:14 | 10:16:14 | 11:36:42 | 11:41:58 | 11:40:00 | manquée | 10:16:14 | 7.7 |

Correspondances tenues : 129 / 143 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 207 | 227 | 0 | 0 | 0 | 0 | 25.2 | 74.6 | 207 | 0.151 | 0.343 | 0.645 |
| C | sortante (je me connecte) | 1 | 233 | 292 | 0 | 0 | 0 | 0 | 18.2 | 24.5 | 214 | 0.069 | 0.616 | 0.786 |

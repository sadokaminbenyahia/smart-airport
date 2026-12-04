## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 68 | 10.000 | 0.072 | 0.015 | 0.298 | 0.090 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 14 | 20.000 | 0.047 | 0.023 | 0.590 | 0.291 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 66 | 2.000 | 0.010 | 0.006 | 0.019 | 0.012 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 7 | 5.000 | 3.832 | 1.944 | 76.626 | 40.176 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.455 | 39 | bus B5 | 5 | 10:17:37 | 10:17:37 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:01:06 | 9.3 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:02:48 | 10:02:48 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:02:48 | 7.7 |
| TU713 | 16 | 0.675 | 43 | bus B4 | 4 | 10:17:13 | 10:17:13 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:04:07 | 8.3 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:10:30 | 12:02:00 | tenue | 10:05:41 | 13.6 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:07:07 | 24.6 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:08:47 | 7.5 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:10:06 | 14.6 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:11:48 | 39.0 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:13:11 | 24.6 |
| TU720 | 32 | 0.228 | 34 | bus B2 | 2 | 10:14:47 | 10:14:47 | 11:04:36 | 11:10:26 | 11:43:00 | tenue | 10:14:47 | 7.6 |
| TU721 | 14 | 0.788 | 45 | bus B3 | 3 | 10:16:22 | 10:16:22 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:16:22 | 6.9 |
| TU722 | 32 | 0.811 | 45 | à pied | — | 10:17:43 | — | 11:25:36 | 11:51:29 | 11:48:00 | manquée | — | — |

Correspondances tenues : 267 / 319 passagers.

Bus libres : 0 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 65 | 105 | 0 | 0 | 0 | 0 | 29.7 | 67.4 | 65 | 0.153 | 0.381 | 0.624 |
| C | sortante (je me connecte) | 1 | 83 | 142 | 0 | 0 | 0 | 0 | 20.3 | 29.2 | 73 | 0.073 | 0.304 | 0.691 |

## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 40 | 10.000 | 0.029 | 0.013 | 0.143 | 0.073 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 7 | 20.000 | 0.067 | 0.020 | 0.359 | 0.218 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 40 | 2.000 | 0.106 | 0.008 | 0.110 | 0.013 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 3.612 | 1.379 | 93.750 | 35.007 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.455 | 39 | bus B5 | 5 | 10:20:05 | 10:20:05 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:01:25 | 21.5 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:02:55 | 10:02:55 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:02:55 | 8.9 |
| TU713 | 16 | 0.675 | 43 | bus B3 | 3 | 10:17:41 | 10:17:41 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:04:25 | 21.0 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:10:30 | 12:02:00 | tenue | 10:05:56 | 18.3 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:07:24 | 24.4 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:08:54 | 9.8 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:10:32 | 27.2 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:11:56 | 17.7 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:13:31 | 25.6 |
| TU720 | 32 | 0.228 | 34 | à pied | — | — | — | 11:04:36 | 11:32:38 | 11:43:00 | tenue | 10:15:07 | 22.9 |
| TU721 | 14 | 0.788 | 45 | bus B2 | 2 | 10:16:44 | 10:16:44 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:16:44 | 25.2 |
| TU722 | 32 | 0.861 | 46 | bus B4 | 4 | 10:18:19 | 10:18:19 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 10:18:19 | 25.2 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 0 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 30 | 67 | 0 | 0 | 0 | 0 | 18.0 | 15.7 | 30 | 0.044 | 0.244 | 0.244 |
| C | sortante (je me connecte) | 1 | 42 | 79 | 0 | 0 | 0 | 0 | 17.5 | 20.2 | 38 | 0.046 | 0.407 | 0.407 |

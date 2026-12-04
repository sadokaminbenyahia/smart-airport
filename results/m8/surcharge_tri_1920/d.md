## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 33 | 10.000 | 0.022 | 0.014 | 0.136 | 0.073 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 6 | 20.000 | 0.024 | 0.014 | 0.226 | 0.149 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 32 | 2.000 | 0.009 | 0.007 | 0.022 | 0.012 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 3 | 5.000 | 3.850 | 1.902 | 80.978 | 42.202 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.455 | 39 | bus B5 | 5 | 10:19:15 | 10:19:15 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:01:57 | 25.4 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:03:52 | 10:03:52 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:03:52 | 25.3 |
| TU713 | 16 | 0.675 | 43 | bus B4 | 4 | 10:18:36 | 10:18:36 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:05:09 | 25.4 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:10:30 | 12:02:00 | tenue | 10:07:06 | 26.3 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:08:22 | 25.7 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:09:39 | 25.6 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:10:55 | 25.3 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:12:51 | 25.8 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:14:45 | 45.2 |
| TU720 | 32 | 0.228 | 34 | bus B2 | 2 | 10:16:40 | 10:16:40 | 11:04:36 | 11:10:26 | 11:43:00 | tenue | 10:16:40 | 45.2 |
| TU721 | 14 | 0.788 | 45 | bus B3 | 3 | 10:17:21 | 10:17:21 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:17:21 | 26.5 |
| TU722 | 32 | 0.886 | 47 | bus B1 | 6 | 10:19:56 | 11:09:27 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 11:09:27 | 1614.4 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 0 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 26 | 39 | 0 | 0 | 0 | 0 | 17.5 | 31.6 | 26 | 0.077 | 0.641 | 0.641 |
| C | sortante (je me connecte) | 1 | 33 | 64 | 0 | 0 | 0 | 0 | 19.4 | 23.1 | 30 | 0.051 | 0.722 | 0.722 |

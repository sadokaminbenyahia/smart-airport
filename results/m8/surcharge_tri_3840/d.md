## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 30 | 10.000 | 0.018 | 0.013 | 0.123 | 0.065 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 5 | 20.000 | 0.018 | 0.014 | 0.224 | 0.157 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 30 | 2.000 | 0.008 | 0.006 | 0.014 | 0.011 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 3 | 5.000 | 2.600 | 1.741 | 63.311 | 33.696 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.455 | 39 | bus B5 | 5 | 10:57:12 | 10:57:12 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:03:25 | 25.4 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:04:36 | 10:04:37 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:04:37 | 24.1 |
| TU713 | 16 | 0.675 | 43 | bus B3 | 3 | 10:26:27 | 10:26:27 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:06:01 | 26.3 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:17:48 | 12:02:00 | tenue | 10:07:08 | 23.7 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:09:51 | 25.9 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:12:22 | 45.2 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:13:38 | 45.2 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:16:12 | 65.1 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:21:23 | 126.1 |
| TU720 | 32 | 0.228 | 34 | à pied | — | — | — | 11:04:36 | 11:32:38 | 11:43:00 | tenue | 10:24:04 | 128.1 |
| TU721 | 14 | 0.788 | 45 | bus B2 | 2 | 10:25:11 | 10:25:11 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:25:11 | 125.5 |
| TU722 | 32 | 0.861 | 46 | bus B4 | 4 | 10:29:01 | 10:29:01 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 10:29:01 | 165.4 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 5 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 22 | 27 | 0 | 0 | 0 | 0 | 23.0 | 53.5 | 22 | 0.112 | 0.334 | 0.334 |
| C | sortante (je me connecte) | 1 | 32 | 60 | 0 | 0 | 0 | 0 | 19.2 | 26.4 | 29 | 0.056 | 0.683 | 0.683 |

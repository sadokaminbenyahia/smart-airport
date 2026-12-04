## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 147 | 10.000 | 0.052 | 0.012 | 0.182 | 0.082 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 43 | 20.000 | 0.054 | 0.018 | 0.685 | 0.304 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 144 | 2.000 | 0.012 | 0.006 | 0.074 | 0.011 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 22 | 5.000 | 2.661 | 1.365 | 40.853 | 24.045 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.342 | 36 | à pied | — | 10:17:54 | — | 11:22:33 | 11:40:18 | 11:50:00 | tenue | 10:01:04 | 6.8 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:02:46 | 10:02:46 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:02:46 | 6.7 |
| TU713 | 16 | 0.675 | 43 | bus B4 | 4 | 10:17:11 | 10:17:11 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:04:05 | 6.6 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:10:30 | 12:02:00 | tenue | 10:05:38 | 7.4 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:07:02 | 11.7 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:08:45 | 6.6 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:10:03 | 5.2 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:11:39 | 7.1 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:13:04 | 6.4 |
| TU720 | 32 | 0.228 | 34 | bus B2 | 2 | 10:14:45 | 10:14:45 | 11:04:36 | 11:10:26 | 11:43:00 | tenue | 10:14:45 | 6.5 |
| TU721 | 14 | 0.788 | 45 | bus B3 | 3 | 10:16:20 | 10:16:20 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:16:20 | 5.8 |
| TU722 | 32 | 0.861 | 46 | bus B5 | 5 | 10:17:41 | 10:17:41 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 10:17:41 | 7.2 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 0 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 211 | 251 | 0 | 0 | 0 | 0 | 26.1 | 72.1 | 211 | 0.154 | 0.372 | 0.960 |
| C | sortante (je me connecte) | 1 | 238 | 366 | 0 | 0 | 0 | 0 | 17.8 | 25.4 | 218 | 0.072 | 0.177 | 1.545 |

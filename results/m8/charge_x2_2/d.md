## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 147 | 10.000 | 0.030 | 0.012 | 0.237 | 0.087 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 43 | 20.000 | 0.044 | 0.017 | 0.719 | 0.277 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 144 | 2.000 | 0.016 | 0.006 | 0.049 | 0.012 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 22 | 5.000 | 2.793 | 1.399 | 43.617 | 21.886 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.342 | 36 | à pied | — | 10:17:56 | — | 11:22:33 | 11:40:18 | 11:50:00 | tenue | 10:01:04 | 6.9 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:02:47 | 10:02:47 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:02:47 | 8.3 |
| TU713 | 16 | 0.675 | 43 | bus B4 | 4 | 10:17:11 | 10:17:11 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:04:06 | 8.1 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:10:30 | 12:02:00 | tenue | 10:05:38 | 7.7 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:07:02 | 10.3 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:08:45 | 7.0 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:10:03 | 4.9 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:11:39 | 4.2 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:13:04 | 5.4 |
| TU720 | 32 | 0.228 | 34 | bus B2 | 2 | 10:14:45 | 10:14:45 | 11:04:36 | 11:10:26 | 11:43:00 | tenue | 10:14:45 | 6.9 |
| TU721 | 14 | 0.788 | 45 | bus B3 | 3 | 10:16:20 | 10:16:20 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:16:20 | 6.6 |
| TU722 | 32 | 0.861 | 46 | bus B5 | 5 | 10:17:42 | 10:17:42 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 10:17:42 | 8.2 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 0 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 211 | 251 | 0 | 0 | 0 | 0 | 23.3 | 64.1 | 211 | 0.141 | 0.343 | 0.701 |
| C | sortante (je me connecte) | 1 | 239 | 367 | 0 | 0 | 0 | 0 | 18.3 | 22.3 | 219 | 0.066 | 0.177 | 0.794 |

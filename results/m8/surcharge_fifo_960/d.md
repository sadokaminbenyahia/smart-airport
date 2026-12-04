## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 39 | 10.000 | 0.017 | 0.013 | 0.123 | 0.071 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 7 | 20.000 | 0.024 | 0.012 | 0.218 | 0.124 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 39 | 2.000 | 0.014 | 0.006 | 0.022 | 0.011 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 4.968 | 1.855 | 72.810 | 29.078 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.455 | 39 | bus B4 | 4 | 10:19:00 | 10:19:00 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:01:26 | 22.6 |
| TU712 | 20 | 0.957 | 48 | bus B1 | 1 | 10:02:55 | 10:02:55 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:02:55 | 9.7 |
| TU713 | 16 | 0.675 | 43 | bus B3 | 3 | 10:18:21 | 10:18:21 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:04:27 | 22.4 |
| TU714 | 21 | 0.041 | 31 | à pied | — | — | — | 10:51:03 | 11:10:30 | 12:02:00 | tenue | 10:05:57 | 19.2 |
| TU715 | 37 | 0.033 | 31 | à pied | — | — | — | 11:04:51 | 11:27:10 | 12:16:00 | tenue | 10:07:24 | 24.3 |
| TU716 | 32 | 0.046 | 31 | à pied | — | — | — | 11:12:36 | 11:32:29 | 12:20:00 | tenue | 10:08:57 | 12.4 |
| TU717 | 20 | 0.042 | 31 | à pied | — | — | — | 11:00:00 | 11:20:10 | 12:11:00 | tenue | 10:10:32 | 26.5 |
| TU718 | 39 | 0.075 | 31 | à pied | — | — | — | 11:13:57 | 11:38:59 | 11:52:00 | tenue | 10:11:57 | 18.1 |
| TU719 | 25 | 0.037 | 31 | à pied | — | — | — | 11:01:15 | 11:26:25 | 12:18:00 | tenue | 10:13:52 | 46.9 |
| TU720 | 32 | 0.228 | 34 | à pied | — | — | — | 11:04:36 | 11:32:38 | 11:43:00 | tenue | 10:15:36 | 36.0 |
| TU721 | 14 | 0.788 | 45 | bus B2 | 2 | 10:17:04 | 10:17:04 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:17:04 | 27.3 |
| TU722 | 32 | 0.861 | 46 | bus B5 | 5 | 10:19:18 | 10:19:18 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 10:19:18 | 87.4 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 0 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 30 | 70 | 0 | 0 | 0 | 0 | 29.0 | 54.8 | 30 | 0.128 | 0.424 | 0.424 |
| C | sortante (je me connecte) | 1 | 40 | 76 | 0 | 0 | 0 | 0 | 21.0 | 30.2 | 36 | 0.063 | 0.774 | 0.774 |

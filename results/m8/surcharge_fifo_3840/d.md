## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 33 | 10.000 | 0.035 | 0.014 | 0.115 | 0.063 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 7 | 20.000 | 0.040 | 0.019 | 0.658 | 0.269 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 33 | 2.000 | 0.008 | 0.006 | 0.059 | 0.012 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 2.095 | 1.093 | 42.679 | 17.514 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.486 | 39 | bus B4 | 4 | 11:08:47 | 11:08:47 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:03:28 | 26.4 |
| TU712 | 20 | 0.946 | 48 | bus B1 | 1 | 10:08:37 | 10:08:37 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:08:37 | 86.7 |
| TU713 | 16 | 0.686 | 43 | bus B3 | 3 | 11:06:10 | 11:06:10 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:13:39 | 145.4 |
| TU714 | 21 | 0.032 | 31 | à pied | — | — | — | 10:51:03 | 11:15:42 | 12:02:00 | tenue | 10:18:52 | 186.8 |
| TU715 | 37 | 0.026 | 31 | à pied | — | — | — | 11:04:51 | 11:24:52 | 12:16:00 | tenue | 10:23:58 | 246.6 |
| TU716 | 32 | 0.045 | 31 | à pied | — | — | — | 11:12:36 | 11:30:11 | 12:20:00 | tenue | 10:29:05 | 306.4 |
| TU717 | 20 | 0.033 | 31 | à pied | — | — | — | 11:00:00 | 11:17:22 | 12:11:00 | tenue | 10:35:30 | 386.9 |
| TU718 | 39 | 0.069 | 31 | à pied | — | — | — | 11:13:57 | 11:36:11 | 11:52:00 | tenue | 10:40:33 | 445.6 |
| TU719 | 25 | 0.039 | 31 | à pied | — | — | — | 11:01:15 | 11:23:37 | 12:18:00 | tenue | 10:48:17 | 546.6 |
| TU720 | 32 | 0.230 | 34 | à pied | — | — | — | 11:04:36 | 11:29:50 | 11:43:00 | tenue | 10:54:40 | 606.2 |
| TU721 | 14 | 0.788 | 45 | bus B2 | 2 | 11:00:52 | 11:00:52 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 11:00:52 | 683.1 |
| TU722 | 32 | 0.859 | 46 | bus B5 | 5 | 11:09:57 | 11:09:57 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 11:09:57 | 805.1 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 5 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 29 | 69 | 0 | 0 | 0 | 0 | 30.9 | 101.9 | 29 | 0.186 | 0.442 | 0.442 |
| C | sortante (je me connecte) | 1 | 40 | 70 | 0 | 0 | 0 | 0 | 20.0 | 37.7 | 36 | 0.073 | 0.678 | 0.678 |

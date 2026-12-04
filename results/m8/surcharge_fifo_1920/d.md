## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 33 | 10.000 | 0.029 | 0.013 | 0.161 | 0.068 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 7 | 20.000 | 0.033 | 0.021 | 0.601 | 0.240 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 33 | 2.000 | 0.008 | 0.006 | 0.017 | 0.012 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 3.422 | 1.559 | 67.569 | 35.283 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.486 | 39 | bus B4 | 4 | 10:34:39 | 10:34:39 | 11:22:33 | 11:26:27 | 11:50:00 | tenue | 10:02:00 | 27.1 |
| TU712 | 20 | 0.946 | 48 | bus B1 | 1 | 10:04:35 | 10:04:35 | 11:15:00 | 11:19:10 | 11:10:00 | manquée | 10:04:35 | 47.5 |
| TU713 | 16 | 0.686 | 43 | bus B3 | 3 | 10:33:22 | 10:33:22 | 11:17:48 | 11:21:42 | 11:39:00 | tenue | 10:07:07 | 86.6 |
| TU714 | 21 | 0.032 | 31 | à pied | — | — | — | 10:51:03 | 11:08:12 | 12:02:00 | tenue | 10:09:38 | 105.0 |
| TU715 | 37 | 0.026 | 31 | à pied | — | — | — | 11:04:51 | 11:24:22 | 12:16:00 | tenue | 10:12:09 | 143.7 |
| TU716 | 32 | 0.045 | 31 | à pied | — | — | — | 11:12:36 | 11:29:41 | 12:20:00 | tenue | 10:14:48 | 186.5 |
| TU717 | 20 | 0.033 | 31 | à pied | — | — | — | 11:00:00 | 11:17:22 | 12:11:00 | tenue | 10:17:58 | 245.7 |
| TU718 | 39 | 0.069 | 31 | à pied | — | — | — | 11:13:57 | 11:36:11 | 11:52:00 | tenue | 10:20:33 | 266.2 |
| TU719 | 25 | 0.039 | 31 | à pied | — | — | — | 11:01:15 | 11:23:37 | 12:18:00 | tenue | 10:24:25 | 347.3 |
| TU720 | 32 | 0.230 | 34 | à pied | — | — | — | 11:04:36 | 11:29:50 | 11:43:00 | tenue | 10:27:34 | 385.7 |
| TU721 | 14 | 0.788 | 45 | bus B2 | 2 | 10:30:41 | 10:30:41 | 11:16:42 | 11:21:58 | 11:40:00 | tenue | 10:30:41 | 443.4 |
| TU722 | 32 | 0.859 | 46 | bus B5 | 5 | 10:35:19 | 10:35:19 | 11:25:36 | 11:31:24 | 11:48:00 | tenue | 10:35:19 | 547.7 |

Correspondances tenues : 299 / 319 passagers.

Bus libres : 3 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 29 | 69 | 0 | 0 | 0 | 0 | 30.9 | 63.5 | 29 | 0.149 | 0.492 | 0.492 |
| C | sortante (je me connecte) | 1 | 40 | 70 | 0 | 0 | 0 | 0 | 20.1 | 28.9 | 36 | 0.075 | 0.689 | 0.689 |

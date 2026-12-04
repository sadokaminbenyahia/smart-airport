## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 74 | 10.000 | 0.023 | 0.013 | 0.195 | 0.087 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 43 | 20.000 | 0.039 | 0.017 | 0.777 | 0.290 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 74 | 2.000 | 0.009 | 0.006 | 0.021 | 0.012 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 22 | 5.000 | 1.946 | 0.890 | 44.103 | 13.595 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU711 | 31 | 0.046 | 31 | à pied | — | — | — | 11:02:33 | 11:26:54 | 11:50:00 | tenue | 10:01:16 | 6.2 |
| TU713 | 16 | 0.092 | 32 | à pied | — | — | — | 11:02:48 | 11:27:09 | 11:39:00 | tenue | 10:04:10 | 7.1 |
| TU715 | 37 | 0.034 | 31 | à pied | — | — | — | 11:04:51 | 11:31:46 | 12:16:00 | tenue | 10:07:17 | 7.9 |
| TU717 | 20 | 0.036 | 31 | à pied | — | — | — | 10:55:00 | 11:21:46 | 12:11:00 | tenue | 10:10:15 | 4.2 |
| TU719 | 25 | 0.122 | 32 | à pied | — | — | — | 11:36:15 | 12:06:01 | 12:18:00 | tenue | 10:13:05 | 7.7 |
| TU721 | 14 | 0.966 | 48 | bus B1 | 1 | 10:16:15 | 10:16:15 | 11:36:42 | 11:41:58 | 11:40:00 | manquée | 10:16:15 | 15.6 |

Correspondances tenues : 129 / 143 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 208 | 228 | 0 | 0 | 0 | 0 | 23.2 | 67.1 | 208 | 0.142 | 0.225 | 0.437 |
| C | sortante (je me connecte) | 1 | 233 | 289 | 0 | 0 | 0 | 0 | 16.9 | 22.3 | 214 | 0.068 | 0.147 | 0.850 |

## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.014 | 0.013 | 0.073 | 0.061 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 81 | 20.000 | 0.033 | 0.006 | 1.152 | 0.232 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.009 | 0.007 | 0.024 | 0.018 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 41 | 5.000 | 0.612 | 0.059 | 10.240 | 1.214 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU702 | 12 | 0.167 | 33 | à pied | — | — | — | 11:44:36 | 12:07:36 | 12:17:00 | tenue | 10:15:01 | 8.6 |
| TU703 | 28 | 0.741 | 44 | bus B2 | 2 | 10:15:03 | 11:00:46 | 11:08:24 | 11:12:18 | 11:27:00 | tenue | 11:00:46 | 22881.1 |
| TU701 | 35 | 0.839 | 46 | bus B1 | 1 | 10:15:06 | 10:50:46 | 10:47:45 | 10:54:36 | 11:02:00 | tenue | 10:50:46 | 17861.1 |

Correspondances tenues : 75 / 75 passagers.

Bus libres : 2 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 398 | 400 | 0 | 0 | 0 | 0 | 17.4 | 36.9 | 398 | 0.094 | 0.204 | 0.674 |
| C | sortante (je me connecte) | 1 | 404 | 406 | 0 | 0 | 0 | 0 | 12.8 | 16.4 | 402 | 0.057 | 0.162 | 0.373 |

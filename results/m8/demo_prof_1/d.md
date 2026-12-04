## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.011 | 0.011 | 0.057 | 0.054 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 25 | 20.000 | 0.039 | 0.008 | 4.942 | 0.375 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.007 | 0.006 | 0.014 | 0.013 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.469 | 0.129 | 25.564 | 3.963 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | 0.958 | 48 | bus B1 | 1 | 10:05:00 | 10:05:00 | 10:52:45 | 10:56:15 | 11:02:00 | tenue | 10:05:00 | 6.1 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 118 | 120 | 0 | 0 | 0 | 0 | 29.2 | 83.8 | 118 | 0.157 | 0.412 | 0.848 |
| C | sortante (je me connecte) | 1 | 127 | 129 | 0 | 0 | 0 | 0 | 20.1 | 20.7 | 125 | 0.074 | 0.269 | 1.046 |

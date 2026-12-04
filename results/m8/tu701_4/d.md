## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.012 | 0.012 | 0.065 | 0.060 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 24 | 20.000 | 0.037 | 0.007 | 0.358 | 0.135 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.007 | 0.007 | 0.016 | 0.015 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 12 | 5.000 | 0.967 | 0.143 | 16.942 | 2.192 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | 0.844 | 46 | bus B1 | 1 | 10:05:00 | 10:05:00 | 10:47:45 | 10:51:15 | 11:02:00 | tenue | 10:05:00 | 7.3 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 116 | 118 | 0 | 0 | 0 | 0 | 25.1 | 56.7 | 116 | 0.119 | 0.299 | 0.854 |
| C | sortante (je me connecte) | 1 | 126 | 128 | 0 | 0 | 0 | 0 | 13.2 | 17.7 | 124 | 0.064 | 0.400 | 0.463 |

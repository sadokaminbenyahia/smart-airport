## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.014 | 0.013 | 0.074 | 0.065 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 25 | 20.000 | 0.048 | 0.009 | 0.494 | 0.154 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.008 | 0.007 | 0.016 | 0.015 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.645 | 0.110 | 11.475 | 1.845 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | 0.844 | 46 | bus B1 | 1 | 10:05:00 | 10:05:00 | 10:47:45 | 10:51:15 | 11:02:00 | tenue | 10:05:00 | 7.3 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 119 | 121 | 0 | 0 | 0 | 0 | 22.0 | 70.9 | 119 | 0.148 | 0.387 | 0.543 |
| C | sortante (je me connecte) | 1 | 127 | 129 | 0 | 0 | 0 | 0 | 14.7 | 22.1 | 125 | 0.070 | 0.288 | 0.472 |

## Mesures de l'execution

Noeud(s) : D (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T6 (×4) | D | Chemin du groupe (bande IA) | sporadique | 40 | 100 | 300 | 3 | 10.000 | 0.015 | 0.014 | 0.082 | 0.076 | 0 | 0 |
| T2 | D | Files de sécurité | périodique | 55 | 500 | 500 | 25 | 20.000 | 0.037 | 0.006 | 0.472 | 0.157 | 0 | 0 |
| T7 | D | Notification (bande IA) | sporadique | 40 | 100 | 500 | 3 | 2.000 | 0.009 | 0.008 | 0.019 | 0.018 | 0 | 0 |
| T9 | D | Vidage du journal | périodique | 10 | 1000 | 1000 | 13 | 5.000 | 0.501 | 0.089 | 10.931 | 1.960 | 0 | 0 |

### Groupes en correspondance

| Vol | Passagers | Risque | Bande IA | Transport | Rang bus | Demande du bus | Bus obtenu | Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance | Notification | Événement → notification (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TU701 | 35 | — | 40 | bus B1 | 1 | 10:05:12 | 10:05:12 | 10:47:45 | 10:51:15 | 11:02:00 | tenue | 10:05:12 | 200.7 |

Correspondances tenues : 35 / 35 passagers.

Bus libres : 4 / 5.

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 117 | 119 | 0 | 0 | 0 | 0 | 22.0 | 69.6 | 117 | 0.147 | 0.371 | 0.504 |
| C | sortante (je me connecte) | 1 | 127 | 129 | 0 | 0 | 0 | 0 | 13.5 | 19.6 | 125 | 0.069 | 0.559 | 0.927 |

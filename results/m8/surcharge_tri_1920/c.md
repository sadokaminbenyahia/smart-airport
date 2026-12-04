## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 21 | 2.000 | 1.116 | 0.157 | 75.721 | 12.655 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 3 | 5.000 | 3.038 | 1.130 | 65.180 | 23.429 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:01:52 | TU711 | retard | G10 | 0.052 | IA | non | 31 | 5.175 | 5.252 | 25.283 |
| 10:03:47 | TU712 | retard | G11 | 0.434 | IA | oui | 38 | 5.042 | 5.121 | 25.271 |
| 10:05:04 | TU713 | retard | G12 | 0.037 | IA | non | 31 | 5.280 | 5.368 | 25.369 |
| 10:05:36 | TU711 | file | G10 | 0.068 | IA | non | 31 | 5.136 | 5.218 | 59.584 |
| 10:05:49 | TU712 | file | G11 | 0.835 | IA | oui | 46 | 6.598 | 11.906 | 66.272 |
| 10:06:01 | TU713 | file | G12 | 0.066 | IA | non | 31 | 6.473 | 18.465 | 72.831 |
| 10:07:05 | TU714 | retard | G30 | 0.047 | IA | non | 31 | 5.919 | 6.018 | 26.189 |
| 10:08:21 | TU715 | retard | G31 | 0.031 | IA | non | 31 | 5.414 | 5.504 | 25.590 |
| 10:09:37 | TU716 | retard | G32 | 0.069 | IA | non | 31 | 5.419 | 5.509 | 25.568 |
| 10:10:17 | TU713 | porte_hs | G15 | 0.050 | IA | non | 31 | 5.788 | 6.029 | 26.217 |
| 10:10:54 | TU717 | retard | G33 | 0.033 | IA | non | 31 | 5.113 | 5.187 | 25.250 |
| 10:12:50 | TU718 | retard | G34 | 0.185 | IA | non | 34 | 5.455 | 5.544 | 25.696 |
| 10:13:28 | TU712 | retard | G11 | 0.955 | IA | oui | 48 | 5.324 | 5.403 | 25.405 |
| 10:14:07 | TU717 | porte_hs | G18 | 0.050 | IA | non | 31 | 5.640 | 5.795 | 25.837 |
| 10:14:44 | TU719 | retard | G35 | 0.039 | IA | non | 31 | 5.028 | 5.109 | 45.105 |
| 10:15:24 | TU718 | retard | G34 | 0.126 | IA | non | 32 | 5.866 | 5.955 | 65.954 |
| 10:16:39 | TU720 | retard | G36 | 0.342 | IA | oui | 36 | 4.910 | 4.981 | 45.139 |
| 10:17:20 | TU721 | retard | G37 | 0.825 | IA | oui | 46 | 6.286 | 6.397 | 26.479 |
| 10:18:34 | TU713 | retard | G15 | 0.734 | IA | oui | 44 | 5.088 | 5.168 | 25.156 |
| 10:19:14 | TU711 | retard | G10 | 0.545 | IA | oui | 40 | 5.470 | 5.588 | 45.609 |
| 10:19:54 | TU722 | retard | G38 | 0.886 | IA | oui | 47 | 6.792 | 6.901 | 66.824 |
| 10:21:37 | TU711 | file | G10 | 0.455 | IA | oui | 39 | 6.024 | 6.114 | 60.582 |
| 10:21:53 | TU712 | file | G11 | 0.957 | IA | oui | 48 | 7.775 | 14.002 | 68.470 |
| 10:22:07 | TU713 | file | G15 | 0.675 | IA | oui | 43 | 7.597 | 21.706 | 76.174 |
| 10:22:22 | TU714 | file | G30 | 0.041 | IA | non | 31 | 7.238 | 29.066 | 83.534 |
| 10:22:30 | TU715 | file | G31 | 0.033 | IA | non | 31 | 4.404 | 33.570 | 88.039 |
| 10:22:43 | TU716 | file | G32 | 0.046 | IA | non | 31 | 6.544 | 40.242 | 94.710 |
| 10:22:54 | TU717 | file | G18 | 0.042 | IA | non | 31 | 5.697 | 46.021 | 100.490 |
| 10:23:04 | TU718 | file | G34 | 0.075 | IA | non | 31 | 4.939 | 51.043 | 105.511 |
| 10:23:14 | TU719 | file | G35 | 0.037 | IA | non | 31 | 5.190 | 56.337 | 110.805 |
| 10:23:24 | TU720 | file | G36 | 0.228 | IA | non | 34 | 5.202 | 61.606 | 116.075 |
| 10:23:33 | TU721 | file | G37 | 0.788 | IA | oui | 45 | 4.412 | 66.087 | 120.555 |
| 10:23:41 | TU722 | file | G38 | 0.861 | IA | oui | 46 | 4.170 | 70.309 | 124.777 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 27 | 46 | 0 | 0 | 0 | 0 | 19.1 | 48.1 | 25 | 0.108 | 0.540 | 0.540 |
| D | entrante | 1 | 64 | 34 | 0 | 0 | 0 | 0 | 20.4 | 27.5 | 0 | — | — | — |

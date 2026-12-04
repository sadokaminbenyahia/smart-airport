## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 22 | 2.000 | 0.858 | 0.187 | 65.212 | 11.072 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 3.553 | 1.450 | 37.849 | 16.351 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:01:25 | TU711 | retard | G10 | 0.052 | IA | non | 31 | 6.500 | 6.607 | 22.525 |
| 10:02:54 | TU712 | retard | G11 | 0.434 | IA | oui | 38 | 5.796 | 5.915 | 9.588 |
| 10:04:26 | TU713 | retard | G12 | 0.037 | IA | non | 31 | 7.103 | 7.223 | 22.350 |
| 10:05:56 | TU714 | retard | G30 | 0.030 | IA | non | 31 | 7.141 | 7.272 | 19.170 |
| 10:07:24 | TU715 | retard | G31 | 0.025 | IA | non | 30 | 4.840 | 4.917 | 24.238 |
| 10:08:56 | TU716 | retard | G32 | 0.038 | IA | non | 31 | 7.571 | 7.694 | 12.369 |
| 10:09:14 | TU713 | porte_hs | G15 | 0.019 | IA | non | 30 | 6.479 | 6.686 | 15.547 |
| 10:10:31 | TU717 | retard | G33 | 0.024 | IA | non | 30 | 6.332 | 6.444 | 26.437 |
| 10:11:56 | TU718 | retard | G34 | 0.086 | IA | non | 32 | 6.873 | 6.999 | 17.992 |
| 10:12:34 | TU712 | retard | G11 | 0.953 | IA | oui | 48 | 6.780 | 6.900 | 26.872 |
| 10:13:13 | TU717 | porte_hs | G18 | 0.027 | IA | non | 31 | 6.728 | 6.921 | 13.605 |
| 10:13:51 | TU719 | retard | G35 | 0.037 | IA | non | 31 | 6.675 | 6.868 | 46.819 |
| 10:14:09 | TU718 | retard | G34 | 0.053 | IA | non | 31 | 5.644 | 5.738 | 45.707 |
| 10:14:51 | TU711 | file | G10 | 0.064 | IA | non | 31 | 6.554 | 6.678 | 49.715 |
| 10:14:57 | TU712 | file | G11 | 0.957 | IA | oui | 48 | 6.429 | 13.210 | 56.247 |
| 10:15:04 | TU713 | file | G15 | 0.048 | IA | non | 31 | 7.236 | 20.543 | 63.580 |
| 10:15:09 | TU714 | file | G30 | 0.043 | IA | non | 31 | 5.234 | 25.860 | 68.897 |
| 10:15:14 | TU715 | file | G31 | 0.025 | IA | non | 30 | 4.504 | 30.439 | 73.476 |
| 10:15:18 | TU716 | file | G32 | 0.062 | IA | non | 31 | 4.239 | 34.738 | 77.775 |
| 10:15:22 | TU717 | file | G18 | 0.045 | IA | non | 31 | 4.534 | 39.330 | 82.367 |
| 10:15:26 | TU718 | file | G34 | 0.114 | IA | non | 32 | 3.367 | 42.758 | 85.795 |
| 10:15:29 | TU719 | file | G35 | 0.037 | IA | non | 31 | 3.797 | 46.606 | 89.644 |
| 10:15:35 | TU720 | retard | G36 | 0.288 | IA | non | 35 | 6.223 | 15.974 | 35.974 |
| 10:17:03 | TU721 | retard | G37 | 0.818 | IA | oui | 46 | 6.806 | 6.940 | 27.196 |
| 10:18:20 | TU713 | retard | G15 | 0.736 | IA | oui | 44 | 7.291 | 7.391 | 67.399 |
| 10:18:59 | TU711 | retard | G10 | 0.529 | IA | oui | 40 | 7.496 | 7.634 | 87.752 |
| 10:19:18 | TU722 | retard | G38 | 0.879 | IA | oui | 47 | 7.058 | 7.184 | 87.312 |
| 10:22:50 | TU711 | file | G10 | 0.455 | IA | oui | 39 | 5.150 | 5.238 | 208.189 |
| 10:22:56 | TU712 | file | G11 | 0.957 | IA | oui | 48 | 6.270 | 11.598 | 214.550 |
| 10:23:02 | TU713 | file | G15 | 0.675 | IA | oui | 43 | 6.724 | 18.408 | 221.359 |
| 10:23:08 | TU714 | file | G30 | 0.041 | IA | non | 31 | 6.168 | 24.640 | 227.591 |
| 10:23:13 | TU715 | file | G31 | 0.033 | IA | non | 31 | 4.483 | 29.203 | 232.154 |
| 10:23:19 | TU716 | file | G32 | 0.046 | IA | non | 31 | 6.252 | 35.533 | 238.485 |
| 10:23:25 | TU717 | file | G18 | 0.042 | IA | non | 31 | 6.247 | 41.842 | 244.794 |
| 10:23:31 | TU718 | file | G34 | 0.075 | IA | non | 31 | 6.832 | 48.738 | 251.690 |
| 10:23:35 | TU719 | file | G35 | 0.037 | IA | non | 31 | 3.829 | 52.621 | 255.572 |
| 10:23:39 | TU720 | file | G36 | 0.228 | IA | non | 34 | 4.006 | 56.684 | 259.635 |
| 10:23:43 | TU721 | file | G37 | 0.788 | IA | oui | 45 | 4.396 | 61.141 | 264.092 |
| 10:23:47 | TU722 | file | G38 | 0.861 | IA | oui | 46 | 3.997 | 65.198 | 268.150 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 32 | 51 | 0 | 0 | 0 | 0 | 28.3 | 56.9 | 30 | 0.129 | 0.772 | 0.772 |
| D | entrante | 1 | 76 | 41 | 0 | 0 | 0 | 0 | 25.7 | 28.5 | 0 | — | — | — |

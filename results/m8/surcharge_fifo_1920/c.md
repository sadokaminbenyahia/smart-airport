## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 22 | 2.000 | 0.746 | 0.161 | 53.783 | 9.105 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 2.545 | 1.242 | 31.632 | 13.508 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:01:55 | TU711 | retard | G10 | 0.052 | IA | non | 31 | 6.791 | 6.906 | 27.016 |
| 10:04:30 | TU712 | retard | G11 | 0.434 | IA | oui | 38 | 7.133 | 7.265 | 47.409 |
| 10:07:02 | TU713 | retard | G12 | 0.037 | IA | non | 31 | 6.528 | 6.636 | 86.548 |
| 10:09:32 | TU714 | retard | G30 | 0.030 | IA | non | 31 | 4.878 | 4.966 | 104.953 |
| 10:12:03 | TU715 | retard | G31 | 0.030 | IA | non | 31 | 3.684 | 3.743 | 143.609 |
| 10:13:03 | TU711 | file | G10 | 0.051 | IA | non | 31 | 6.232 | 6.341 | 172.242 |
| 10:13:16 | TU712 | file | G11 | 0.755 | IA | oui | 44 | 6.767 | 13.202 | 179.103 |
| 10:13:29 | TU713 | file | G12 | 0.040 | IA | non | 31 | 6.342 | 19.639 | 185.540 |
| 10:13:44 | TU714 | file | G30 | 0.032 | IA | non | 31 | 8.078 | 27.838 | 193.739 |
| 10:13:56 | TU715 | file | G31 | 0.028 | IA | non | 31 | 6.057 | 33.960 | 199.861 |
| 10:14:47 | TU716 | retard | G32 | 0.038 | IA | non | 31 | 6.310 | 6.407 | 186.424 |
| 10:15:25 | TU713 | porte_hs | G15 | 0.028 | IA | non | 31 | 6.153 | 6.358 | 186.415 |
| 10:17:57 | TU717 | retard | G33 | 0.030 | IA | non | 31 | 5.332 | 5.430 | 245.611 |
| 10:20:32 | TU718 | retard | G34 | 0.137 | IA | non | 33 | 5.922 | 6.032 | 266.141 |
| 10:21:51 | TU712 | retard | G11 | 0.967 | IA | oui | 48 | 7.182 | 7.297 | 287.397 |
| 10:23:07 | TU717 | porte_hs | G18 | 0.032 | IA | non | 31 | 6.702 | 6.919 | 307.070 |
| 10:24:24 | TU719 | retard | G35 | 0.042 | IA | non | 31 | 6.817 | 6.949 | 347.233 |
| 10:25:03 | TU718 | retard | G34 | 0.071 | IA | non | 31 | 6.923 | 7.029 | 367.148 |
| 10:27:33 | TU720 | retard | G36 | 0.215 | IA | non | 34 | 5.526 | 5.610 | 385.625 |
| 10:29:00 | TU711 | file | G10 | 0.049 | IA | non | 31 | 4.874 | 4.950 | 430.655 |
| 10:29:11 | TU712 | file | G11 | 0.946 | IA | oui | 48 | 5.952 | 10.976 | 436.681 |
| 10:29:34 | TU713 | file | G15 | 0.031 | IA | non | 31 | 11.715 | 22.824 | 448.530 |
| 10:29:48 | TU714 | file | G30 | 0.032 | IA | non | 31 | 7.256 | 30.166 | 455.871 |
| 10:29:57 | TU715 | file | G31 | 0.026 | IA | non | 31 | 4.420 | 34.650 | 460.356 |
| 10:30:04 | TU716 | file | G32 | 0.045 | IA | non | 31 | 3.473 | 38.185 | 463.891 |
| 10:30:10 | TU717 | file | G18 | 0.033 | IA | non | 31 | 3.359 | 41.605 | 467.311 |
| 10:30:17 | TU718 | file | G34 | 0.069 | IA | non | 31 | 3.580 | 45.255 | 470.961 |
| 10:30:24 | TU719 | file | G35 | 0.039 | IA | non | 31 | 3.348 | 48.660 | 474.365 |
| 10:30:33 | TU720 | file | G36 | 0.230 | IA | non | 34 | 5.054 | 53.770 | 479.476 |
| 10:30:41 | TU721 | retard | G37 | 0.788 | IA | oui | 45 | 3.316 | 3.358 | 443.323 |
| 10:33:21 | TU713 | retard | G15 | 0.686 | IA | oui | 43 | 6.834 | 6.948 | 486.934 |
| 10:34:39 | TU711 | retard | G10 | 0.486 | IA | oui | 39 | 6.777 | 6.901 | 527.159 |
| 10:35:18 | TU722 | retard | G38 | 0.859 | IA | oui | 46 | 7.226 | 7.334 | 547.620 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 31 | 50 | 0 | 0 | 0 | 0 | 28.6 | 52.5 | 29 | 0.121 | 0.518 | 0.518 |
| D | entrante | 1 | 70 | 41 | 0 | 0 | 0 | 0 | 31.0 | 30.2 | 0 | — | — | — |

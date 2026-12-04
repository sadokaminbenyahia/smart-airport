## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 22 | 2.000 | 0.963 | 0.178 | 69.367 | 10.818 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 3.262 | 1.226 | 77.828 | 26.007 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:01:24 | TU711 | retard | G10 | 0.052 | IA | non | 31 | 5.313 | 5.405 | 21.470 |
| 10:02:54 | TU712 | retard | G11 | 0.434 | IA | oui | 38 | 5.236 | 5.461 | 8.856 |
| 10:04:05 | TU711 | file | G10 | 0.068 | IA | non | 31 | 6.189 | 6.300 | 37.030 |
| 10:04:12 | TU712 | file | G11 | 0.835 | IA | oui | 46 | 7.610 | 14.025 | 44.754 |
| 10:04:24 | TU713 | retard | G12 | 0.066 | IA | non | 31 | 6.041 | 6.136 | 20.956 |
| 10:05:55 | TU714 | retard | G30 | 0.047 | IA | non | 31 | 6.070 | 6.184 | 18.121 |
| 10:07:24 | TU715 | retard | G31 | 0.031 | IA | non | 31 | 4.948 | 5.033 | 24.325 |
| 10:08:54 | TU716 | retard | G32 | 0.069 | IA | non | 31 | 5.017 | 5.105 | 9.772 |
| 10:09:13 | TU713 | porte_hs | G15 | 0.050 | IA | non | 31 | 5.229 | 5.374 | 14.213 |
| 10:10:31 | TU717 | retard | G33 | 0.033 | IA | non | 31 | 6.851 | 6.977 | 27.113 |
| 10:11:55 | TU718 | retard | G34 | 0.185 | IA | non | 34 | 6.544 | 6.660 | 17.583 |
| 10:12:08 | TU711 | file | G10 | 0.043 | IA | non | 31 | 9.452 | 9.509 | 40.161 |
| 10:12:15 | TU712 | file | G11 | 0.520 | IA | oui | 40 | 7.008 | 16.586 | 47.239 |
| 10:12:19 | TU713 | file | G15 | 0.019 | IA | non | 30 | 4.161 | 20.804 | 51.456 |
| 10:12:23 | TU714 | file | G30 | 0.019 | IA | non | 30 | 4.025 | 24.888 | 55.540 |
| 10:12:27 | TU715 | file | G31 | 0.021 | IA | non | 30 | 4.017 | 28.958 | 59.611 |
| 10:12:31 | TU716 | file | G32 | 0.035 | IA | non | 31 | 4.039 | 33.053 | 63.705 |
| 10:12:34 | TU717 | file | G33 | 0.023 | IA | non | 30 | 3.806 | 36.927 | 67.580 |
| 10:12:38 | TU718 | file | G34 | 0.077 | IA | non | 31 | 4.137 | 41.123 | 71.775 |
| 10:12:42 | TU712 | retard | G11 | 0.952 | IA | oui | 48 | 3.894 | 15.657 | 35.665 |
| 10:13:11 | TU717 | porte_hs | G18 | 0.026 | IA | non | 31 | 5.165 | 5.314 | 11.958 |
| 10:13:30 | TU719 | retard | G35 | 0.032 | IA | non | 31 | 5.330 | 5.419 | 25.502 |
| 10:13:49 | TU718 | retard | G34 | 0.044 | IA | non | 31 | 5.311 | 5.393 | 25.509 |
| 10:15:06 | TU720 | retard | G36 | 0.107 | IA | non | 32 | 5.547 | 5.641 | 22.827 |
| 10:16:43 | TU721 | retard | G37 | 0.610 | IA | oui | 42 | 6.708 | 6.808 | 25.134 |
| 10:17:40 | TU713 | retard | G15 | 0.473 | IA | oui | 39 | 5.778 | 5.871 | 25.908 |
| 10:17:59 | TU711 | retard | G10 | 0.269 | IA | non | 35 | 5.254 | 5.336 | 25.451 |
| 10:18:18 | TU722 | retard | G38 | 0.767 | IA | oui | 45 | 5.076 | 5.152 | 25.131 |
| 10:20:04 | TU711 | file | G10 | 0.455 | IA | oui | 39 | 5.759 | 5.837 | 36.536 |
| 10:20:12 | TU712 | file | G11 | 0.957 | IA | oui | 48 | 7.559 | 13.480 | 44.179 |
| 10:20:19 | TU713 | file | G15 | 0.675 | IA | oui | 43 | 7.354 | 20.931 | 51.629 |
| 10:20:26 | TU714 | file | G30 | 0.041 | IA | non | 31 | 6.834 | 27.873 | 58.572 |
| 10:20:31 | TU715 | file | G31 | 0.033 | IA | non | 31 | 5.867 | 33.821 | 64.520 |
| 10:20:37 | TU716 | file | G32 | 0.046 | IA | non | 31 | 6.009 | 39.917 | 70.615 |
| 10:20:43 | TU717 | file | G18 | 0.042 | IA | non | 31 | 5.807 | 45.792 | 76.491 |
| 10:20:48 | TU718 | file | G34 | 0.075 | IA | non | 31 | 4.915 | 50.768 | 81.467 |
| 10:20:52 | TU719 | file | G35 | 0.037 | IA | non | 31 | 4.115 | 54.942 | 85.641 |
| 10:20:57 | TU720 | file | G36 | 0.228 | IA | non | 34 | 5.102 | 60.109 | 90.808 |
| 10:21:01 | TU721 | file | G37 | 0.788 | IA | oui | 45 | 4.854 | 65.016 | 95.715 |
| 10:21:05 | TU722 | file | G38 | 0.861 | IA | oui | 46 | 4.281 | 69.353 | 100.052 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 33 | 52 | 0 | 0 | 0 | 0 | 19.8 | 45.1 | 31 | 0.100 | 0.315 | 0.315 |
| D | entrante | 1 | 79 | 43 | 0 | 0 | 0 | 0 | 15.2 | 23.1 | 0 | — | — | — |

## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 21 | 2.000 | 0.979 | 0.141 | 60.247 | 7.731 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 3 | 5.000 | 2.130 | 1.374 | 49.269 | 23.717 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:02:40 | TU711 | retard | G10 | 0.052 | IA | non | 31 | 5.160 | 5.265 | 25.321 |
| 10:04:18 | TU712 | retard | G11 | 0.434 | IA | oui | 38 | 4.010 | 4.094 | 24.049 |
| 10:05:45 | TU713 | retard | G12 | 0.037 | IA | non | 31 | 5.929 | 6.033 | 26.192 |
| 10:07:08 | TU714 | retard | G30 | 0.030 | IA | non | 31 | 3.332 | 3.466 | 23.629 |
| 10:09:50 | TU715 | retard | G31 | 0.030 | IA | non | 31 | 5.609 | 5.709 | 25.793 |
| 10:11:08 | TU713 | porte_hs | G15 | 0.028 | IA | non | 31 | 5.967 | 6.121 | 26.150 |
| 10:12:21 | TU716 | retard | G32 | 0.046 | IA | non | 31 | 5.072 | 5.145 | 45.189 |
| 10:13:38 | TU717 | retard | G33 | 0.027 | IA | non | 31 | 4.952 | 5.036 | 45.189 |
| 10:14:55 | TU717 | porte_hs | G18 | 0.034 | IA | non | 31 | 5.079 | 5.214 | 25.257 |
| 10:16:11 | TU718 | retard | G34 | 0.088 | IA | non | 32 | 4.867 | 4.941 | 65.090 |
| 10:20:04 | TU712 | retard | G11 | 0.949 | IA | oui | 48 | 5.332 | 5.432 | 105.523 |
| 10:21:22 | TU719 | retard | G35 | 0.032 | IA | non | 31 | 5.869 | 5.977 | 126.018 |
| 10:22:37 | TU718 | retard | G34 | 0.058 | IA | non | 31 | 5.361 | 5.452 | 145.506 |
| 10:24:04 | TU720 | retard | G36 | 0.090 | IA | non | 32 | 7.921 | 8.031 | 128.027 |
| 10:25:10 | TU721 | retard | G37 | 0.519 | IA | oui | 40 | 5.291 | 5.376 | 125.420 |
| 10:26:26 | TU713 | retard | G15 | 0.454 | IA | oui | 39 | 5.050 | 5.132 | 125.223 |
| 10:27:44 | TU711 | retard | G10 | 0.271 | IA | non | 35 | 5.264 | 5.350 | 145.415 |
| 10:29:00 | TU722 | retard | G38 | 0.742 | IA | oui | 44 | 5.159 | 5.254 | 165.363 |
| 10:57:11 | TU711 | file | G10 | 0.455 | IA | oui | 39 | 4.913 | 5.000 | 585.611 |
| 10:57:33 | TU712 | file | G11 | 0.957 | IA | oui | 48 | 5.466 | 10.561 | 591.172 |
| 10:57:49 | TU713 | file | G15 | 0.675 | IA | oui | 43 | 4.331 | 14.955 | 595.566 |
| 10:58:20 | TU714 | file | G30 | 0.041 | IA | non | 31 | 7.782 | 22.827 | 603.438 |
| 10:58:47 | TU715 | file | G31 | 0.033 | IA | non | 31 | 7.026 | 29.944 | 610.555 |
| 10:59:05 | TU716 | file | G32 | 0.046 | IA | non | 31 | 4.564 | 34.604 | 615.215 |
| 10:59:22 | TU717 | file | G18 | 0.042 | IA | non | 31 | 4.497 | 39.168 | 619.779 |
| 10:59:40 | TU718 | file | G34 | 0.075 | IA | non | 31 | 4.393 | 43.634 | 624.245 |
| 10:59:54 | TU719 | file | G35 | 0.037 | IA | non | 31 | 3.741 | 47.435 | 628.046 |
| 11:00:11 | TU720 | file | G36 | 0.228 | IA | non | 34 | 4.176 | 51.671 | 632.282 |
| 11:00:26 | TU721 | file | G37 | 0.788 | IA | oui | 45 | 3.929 | 55.717 | 636.328 |
| 11:00:43 | TU722 | file | G38 | 0.861 | IA | oui | 46 | 4.451 | 60.232 | 640.843 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 25 | 44 | 0 | 0 | 0 | 0 | 23.1 | 45.7 | 23 | 0.094 | 0.486 | 0.486 |
| D | entrante | 1 | 60 | 33 | 0 | 0 | 0 | 0 | 23.5 | 28.6 | 0 | — | — | — |

## Mesures de l'execution

Noeud(s) : C (processus separe, liaisons TCP). Ordonnancement : SCHED_FIFO, bande haute DM, un seul coeur, bande IA guidee par le risque. Journal : 0 entree(s) perdue(s).

### Taches

| Tâche | Nœud | Rôle | Type | Prio | P ou Tmin (ms) | D (ms) | Activations | C estimé (ms) | C max mesuré (ms) | C moyen (ms) | R max (ms) | R moyen (ms) | Dépassements | Retardées par Tmin |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T8 | C | Décision (attente IA comprise) | sporadique | 70 | 100 | 250 | 22 | 2.000 | 0.659 | 0.161 | 43.838 | 8.379 | 0 | 0 |
| T9 | C | Vidage du journal | périodique | 10 | 1000 | 1000 | 4 | 5.000 | 2.553 | 1.269 | 42.556 | 18.794 | 0 | 0 |

### Decisions

| Heure | Vol | Cause | Porte | Risque | Source | Prioritaire | Bande IA | Attente IA (ms) | R de T8 (ms) | Bout en bout (ms) |
|---|---|---|---|---|---|---|---|---|---|---|
| 10:02:44 | TU711 | retard | G10 | 0.052 | IA | non | 31 | 6.145 | 6.247 | 26.326 |
| 10:08:18 | TU712 | retard | G11 | 0.434 | IA | oui | 38 | 6.262 | 6.415 | 86.607 |
| 10:13:22 | TU713 | retard | G12 | 0.037 | IA | non | 31 | 5.207 | 5.303 | 145.297 |
| 10:18:35 | TU714 | retard | G30 | 0.030 | IA | non | 31 | 6.437 | 6.543 | 186.722 |
| 10:23:42 | TU715 | retard | G31 | 0.030 | IA | non | 31 | 6.396 | 6.510 | 246.560 |
| 10:25:42 | TU711 | file | G10 | 0.051 | IA | non | 31 | 6.112 | 6.216 | 273.881 |
| 10:26:07 | TU712 | file | G11 | 0.755 | IA | oui | 44 | 6.573 | 12.880 | 280.545 |
| 10:26:32 | TU713 | file | G12 | 0.040 | IA | non | 31 | 6.204 | 19.165 | 286.831 |
| 10:27:00 | TU714 | file | G30 | 0.032 | IA | non | 31 | 7.405 | 26.653 | 294.318 |
| 10:27:22 | TU715 | file | G31 | 0.028 | IA | non | 31 | 5.615 | 32.328 | 299.993 |
| 10:29:03 | TU716 | retard | G32 | 0.038 | IA | non | 31 | 6.246 | 6.343 | 306.334 |
| 10:30:21 | TU713 | porte_hs | G15 | 0.028 | IA | non | 31 | 6.271 | 6.436 | 326.459 |
| 10:35:29 | TU717 | retard | G33 | 0.030 | IA | non | 31 | 6.506 | 6.608 | 386.800 |
| 10:40:31 | TU718 | retard | G34 | 0.137 | IA | non | 33 | 5.371 | 5.469 | 445.556 |
| 10:43:06 | TU712 | retard | G11 | 0.967 | IA | oui | 48 | 5.564 | 5.713 | 465.803 |
| 10:45:42 | TU717 | porte_hs | G18 | 0.032 | IA | non | 31 | 6.262 | 6.437 | 506.516 |
| 10:48:16 | TU719 | retard | G35 | 0.042 | IA | non | 31 | 6.357 | 6.448 | 546.523 |
| 10:49:33 | TU718 | retard | G34 | 0.071 | IA | non | 31 | 6.309 | 6.401 | 566.502 |
| 10:54:38 | TU720 | retard | G36 | 0.215 | IA | non | 34 | 5.998 | 6.093 | 606.091 |
| 10:57:38 | TU711 | file | G10 | 0.049 | IA | non | 31 | 5.396 | 5.475 | 652.903 |
| 10:57:55 | TU712 | file | G11 | 0.946 | IA | oui | 48 | 4.414 | 9.969 | 657.397 |
| 10:58:11 | TU713 | file | G15 | 0.031 | IA | non | 31 | 3.970 | 13.994 | 661.423 |
| 10:58:31 | TU714 | file | G30 | 0.032 | IA | non | 31 | 5.259 | 19.318 | 666.746 |
| 10:58:48 | TU715 | file | G31 | 0.026 | IA | non | 31 | 4.250 | 23.640 | 671.068 |
| 10:59:07 | TU716 | file | G32 | 0.045 | IA | non | 31 | 4.893 | 28.597 | 676.026 |
| 10:59:21 | TU717 | file | G18 | 0.033 | IA | non | 31 | 3.725 | 32.380 | 679.808 |
| 10:59:39 | TU718 | file | G34 | 0.069 | IA | non | 31 | 4.426 | 36.861 | 684.290 |
| 10:59:51 | TU719 | file | G35 | 0.039 | IA | non | 31 | 3.188 | 40.102 | 687.531 |
| 11:00:05 | TU720 | file | G36 | 0.230 | IA | non | 34 | 3.665 | 43.825 | 691.253 |
| 11:00:50 | TU721 | retard | G37 | 0.788 | IA | oui | 45 | 3.013 | 3.075 | 683.033 |
| 11:06:09 | TU713 | retard | G15 | 0.686 | IA | oui | 43 | 5.775 | 5.862 | 745.801 |
| 11:08:46 | TU711 | retard | G10 | 0.486 | IA | oui | 39 | 6.663 | 6.761 | 786.730 |
| 11:09:56 | TU722 | retard | G38 | 0.859 | IA | oui | 46 | 4.989 | 5.056 | 805.023 |

### Liaisons

| Pair | Connexion | Connexions | Envoyés | Reçus | Perdus (file pleine) | Perdus (non connecté) | Erreurs d'envoi | Freinages | C réception (µs/msg) | C envoi (µs/msg) | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | sortante (je me connecte) | 1 | 31 | 50 | 0 | 0 | 0 | 0 | 27.5 | 57.6 | 29 | 0.135 | 0.479 | 0.479 |
| D | entrante | 1 | 70 | 41 | 0 | 0 | 0 | 0 | 29.8 | 29.2 | 0 | — | — | — |

# Validation finale

Généré par `tools/fin_rapport.py` à partir de `scripts/validation.sh` (`sudo make fin`) : compilation depuis zéro, tests, puis la démonstration `demo_prof` répétée sans intervention.

## 1. Compilation et tests

| Étape | Code de sortie | Durée (s) | Résultat |
|---|---|---|---|
| compilation | 0 | 15,5 | `make clean all` : 0 avertissement(s) avec -Wall -Wextra |
| test_protocole | 0 | 0,0 | TOUS LES TESTS PASSENT (0 echec(s)) |
| rt_check | 0 | 4,2 | SCHED_FIFO + epinglage   OK |
| test_gates | 0 | 1,9 | TOUS LES TESTS PASSENT (0 echec(s)) |
| test_bande | 0 | 2,8 | Les deux ordres sont respectes a chaque essai. |

## 2. La démonstration `demo_prof`, 3 fois de suite

Chaque fois : `scripts/run_all.sh demo_prof` lance B, D, C, A, l'injecteur, attend la fin, fusionne les journaux et répond aux questions du jury (`questions.md` du dossier).

| Exécution | Durée (s) | Codes de sortie | Décisions | Retard, porte : max (ms) | File : max (ms) | Dans le budget | Échéances manquées |
|---|---|---|---|---|---|---|---|
| demo_1 | 17,8 | a=0 c=0 d=0 | 3 | 8,6 | 415,4 | 3 / 3 | 0 |
| demo_2 | 19,2 | a=0 c=0 d=0 | 3 | 8,4 | 387,4 | 3 / 3 | 0 |
| demo_3 | 17,8 | a=0 c=0 d=0 | 3 | 8,4 | 347,8 | 3 / 3 | 0 |

Décisions de chaque exécution, sur retard et panne : TU701 (retard) → G12, prioritaire : oui, source IA ; TU701 (porte_hs) → G15, prioritaire : oui, source IA. **Identiques** d'une exécution à l'autre.

Durée des 3 démonstrations enchaînées : **54,8 s**, pour une limite de 600 s (tenue).

## 3. Chaque étape relancée (copie du dépôt)

| Étape | Commande | Code de sortie | Durée (s) | Dernière ligne utile |
|---|---|---|---|---|
| M1 : TU701 de bout en bout | `sudo make m1` | 0 | 15,0 | Correspondances tenues : 35 / 35 passagers. |
| M2 : modèle d'IA et nœud B | `sudo make m2` | 0 | 2,2 | TU701 jugee prioritaire avec un risque eleve : OK |
| M3 : threads POSIX temps réel | `sudo make m3` | 0 | 27,4 | --- code de sortie airport : 0 (0 = aucune deadline manquee, 2 = depassement) |
| M4 : sémaphores et moniteur | `sudo make m4` | 0 | 50,0 | --- code de sortie airport : 0 (0 = aucune deadline manquee, 2 = depassement) |
| M5 : RM, DM, EDF | `sudo make m5` | 0 | 71,0 | rapport : results/m5/m5.md |
| M6 : ordonnancement guidé par l'IA | `sudo make m6` | 0 | 216,3 | rapport : results/m6.md, figure : results/m6/chronologie.png |
| M7 : distribution TCP | `sudo make m7` | 0 | 244,9 | m7_rapport : results/m7.md (mêmes décisions) |
| M8 : intégration et charge | `sudo make m8` | 0 | 459,7 | m8_rapport : results/m8.md (30 executions) |

## Critère de fin

« Démonstration répétée en moins de 10 minutes sans intervention manuelle » : **rempli**. Validation complète en 1167,7 s.


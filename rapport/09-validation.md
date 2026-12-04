# 9. Validation, démonstration et limites (milestone final)

Objectif : livrer ce que l'énoncé demande, vérifier que tout se relance sans intervention, et
savoir répondre aux questions du jury.

## 9.1 Validation

```bash
sudo make fin            # compilation depuis zéro, tests, demo_prof 3 fois de suite (environ 1 min)
sudo make fin-complet    # idem, puis chaque étape M1 à M8 relancée sur une copie (environ 25 min)
```

`scripts/validation.sh` enchaîne tout sans intervention et `tools/fin_rapport.py` écrit
`results/fin.md`. Le critère du plan est vérifié par le programme, pas à l'œil : démonstration
répétée en moins de 10 minutes, mêmes décisions à chaque fois, budget tenu, aucune deadline
manquée.

| Vérification | Résultat |
|---|---|
| Compilation depuis zéro, `-Wall -Wextra` | 0 avertissement |
| `test_protocole` (format des messages) | tous les tests passent |
| `rt_check` (SCHED_FIFO, épinglage, `mlockall`) | OK |
| `test_gates` (course sur les portes, sémaphore, bus) | tous les tests passent |
| `test_bande` (ordre de réveil sur un sémaphore) | 200 / 200 essais conformes, ordre fixe et ordre guidé |
| `demo_prof`, 3 fois de suite | 54 s au total, décisions identiques, 3 / 3 dans le budget à chaque fois, 0 deadline manquée |

**Validation complète** (`sudo make fin-complet`, 19 min 28) : chaque étape relancée sur une
copie du dépôt, avec le code final, tri à l'entrée de T0 compris.

| Étape | Code de sortie | Durée | Ce qui est vérifié |
|---|---|---|---|
| M1 | 0 | 15 s | TU701 reçu de bout en bout ; 35 / 35 correspondances tenues |
| M2 | 0 | 2 s | B répond ; TU701 jugé prioritaire (risque 0,84) ; rafale : file pleine refusée proprement |
| M3 | 0 | 27 s | TU701, puis IA coupée ; 0 deadline manquée |
| M4 | 0 | 50 s | Banc des portes : tous les tests passent ; sans verrou, le contrôle signale l'incohérence, comme prévu |
| M5 | 0 | 71 s | Analyse, simulation et exécutions réelles RM, DM, EDF régénérées |
| M6 | 0 | 216 s | 75 / 75 correspondances avec l'IA, 40 / 75 en ordre fixe, IA coupée et IA lente |
| M7 | 0 | 245 s | Mêmes décisions réparti sur TCP ; reprise après l'arrêt de D |
| M8 | 0 | 460 s | 30 exécutions, surcharge comprise, 0 deadline manquée |

Le changement de T0 au M8 ne modifie donc aucune décision des étapes précédentes.

## 9.2 La démonstration

```bash
sudo make demo           # scénario demo_prof ; sudo make demo SC=tu701 pour un autre
```

C'est la démonstration de l'énoncé : le professeur déclenche un retard de 25 minutes sur
TU701, rend G12 indisponible, puis fait monter la file de sécurité à 150 personnes. Une seule
commande, environ 20 secondes :

1. B (IA), puis D, C et A démarrent **dans le désordre** et se retrouvent seuls ;
2. l'injecteur envoie les trois événements à 10:05, 10:08 et 10:10 (heure du scénario) ;
3. chaque nœud écrit ce qu'il fait : réception, alerte, réservation de porte, décision,
   notification ;
4. à la fin s'affichent :
   - la chronologie fusionnée des quatre processus ;
   - le temps de chaque événement à sa décision ;
   - les codes de sortie (0 : aucune deadline manquée) ;
   - le fichier `questions.md`, les réponses aux questions du jury chiffrées sur cette
     exécution.

![Chronologie de demo_prof](../results/m8/demo_prof_1/chronologie.png)

Ce qui se passe, et ce que le système décide :

| Heure | Événement | Ce que fait le système | Décision | Temps |
|---|---|---|---|---|
| 10:05 | TU701 retardé de 25 min | A le reçoit (T0), C interroge l'IA : risque 0,85 pour les 35 passagers en correspondance | TU701 garde G12, groupe **prioritaire** (bande IA 46), bus B1 | 6 à 11 ms |
| 10:08 | G12 hors service | T5 retire G12 des portes attribuables en 0,04 ms ; T4 réserve G15 sous le moniteur | TU701 → **G15** ; passagers notifiés (nouveau chemin G15 > H > S1 > G22) | 6 à 11 ms |
| 10:10 | File de sécurité : 150 personnes | T2 échantillonne la file, attente passée de 4 à 15 min ; C réévalue : risque 0,96 | TU701 reste prioritaire, bande 48 | 200 à 430 ms (attente de l'échantillon de T2) |

Le risque de 0,85 répond aux 87 % de l'exemple de l'énoncé. Il est calculé par le modèle sur
la situation (25 min de retard, 35 passagers en correspondance, marge avant leur vol suivant), pas fixé à la main.

## 9.3 Les questions du jury

Réponses détaillées, avec les chiffres de chaque exécution : `questions.md` dans le dossier de
la démonstration (`results/run/demo_prof/` après `sudo make demo`, ou
`results/fin/demo_1/questions.md`). En résumé :

| Question | Réponse | Preuve |
|---|---|---|
| **Quelle tâche était critique ?** | T5, l'alerte de porte hors service : une porte en panne encore attribuable donnerait une décision fausse. Chemin critique de la panne : T0 → T5 → T4 → T8 → T7. | Journal de A : T5 à 0,04 ms de la réception, T4 réserve G15 à 0,23 ms, C décide à 7 ms |
| **Quelle était sa deadline ?** | 50 ms, pour un intervalle minimal de 200 ms. R mesuré : 0,26 ms au pire sur 30 exécutions. R garanti par l'analyse, gigue de 4 ms comprise : 7,2 ms. | Tableau des tâches de chaque exécution ; `results/m5/m5.md` section 5 |
| **Pourquoi avant une autre ?** | Bande haute en Deadline Monotonic : T5 (D 50 ms, priorité 80) passe avant T4 (D 100 ms, 74), qui passe avant T8 (D 250 ms, 70). Sous RM, T5 serait derrière T1 et T4 (période 200 ms) : il manque ses échéances dès U = 0,6. Dans la bande IA, le groupe le plus à risque passe d'abord. | `results/m5/m5.md` section 4 ; ch. 6 |
| **Quelle ressource protégeait le sémaphore ?** | Les portes : un moniteur, avec un mutex à héritage de priorité et un sémaphore des portes libres. Les bus : un sémaphore compté de 5, réveil par priorité. | M4 : 7 doubles réservations sur 1000 sans protection, 0 avec ; contrôle « cohérent » à chaque exécution |
| **Quel a été le temps de réponse ?** | Retard ou panne → décision : 7,1 ms en médiane, 10,6 ms au pire sur 5 exécutions de `demo_prof`, pour un budget de 400 ms. File → décision : 427 ms au pire, pour 750. | `CLOCK_MONOTONIC` commune aux processus ; `results/m8.md` |
| **Si le nombre d'événements double ?** | Rien de visible : `charge_x2` (59 événements) donne 7,2 ms en médiane, 12,8 ms au pire, 441 / 441 dans le budget. L'analyse suppose déjà chaque tâche sporadique libérée à son intervalle minimal. Au-delà de 50 événements/s, voir 9.6. | `results/m8.md` sections 2 et 4 |
| **Et si l'IA ne répond pas ?** | C attend 200 ms au plus, puis applique la règle de repli (plus de 20 correspondances et moins de 40 min de marge). Décision à 201 ms, mêmes portes, 0 deadline manquée. Seul l'ordre de la bande IA redevient l'ordre fixe : 40 passagers sur 75 au lieu de 75. | `ia_coupee` ; `results/m6.md` |

## 9.4 Livrables

| L'énoncé demande | Où |
|---|---|
| Rapport technique | `rapport/` : chapitres 0 à 9 ; assemblé en `rapport/rapport.html` et `rapport/rapport.pdf` par `make rapport` |
| Code source documenté | `common/`, `node_a_edge/`, `node_c_decision/`, `node_d_passagers/` (C) ; `node_b_ai/`, `cloud/`, `sim/`, `tools/` (Python) ; chaque fichier commence par ce qu'il fait |
| Données ou générateurs | `cloud/generate_data.py` (données d'entraînement), `sim/generer_charge.py` (aéroport élargi et scénarios de charge), `scenarios/` |
| Modèle IA | `cloud/model.joblib` (forêt aléatoire, seuil 0,30), réentraînable par `make ia` |
| Résultats expérimentaux | `results/` : un rapport par étape, figures, journaux bruts |
| Démonstration complète | `sudo make demo` ; validation `sudo make fin` |
| Choix de modélisation, paramètres des tâches | ch. 1 (tâches, deadlines), ch. 3 (C mesurés) |
| Mécanismes de synchronisation | ch. 4 |
| Étude RM/DM/EDF | ch. 5 |
| IA dans la décision | ch. 2 (modèle), ch. 6 (ordonnancement) |
| Architecture distribuée | ch. 7 |
| Mesures de performance | ch. 3, 5, 7, 8 et `results/` |

`make archive` produit l'archive à remettre : code, données, générateurs, modèle, résultats
et rapport, sans les binaires.

## 9.5 Synthèse des mesures

| Étape | Mesure | Valeur |
|---|---|---|
| E0 | Retard de réveil SCHED_FIFO sous WSL 2 | 2 à 4 ms au pire, compté comme gigue J dans l'analyse |
| M2 | Modèle : rappel, AUC, inférence | rappel 88,6 %, AUC 0,951, 4,2 ms au 99e centile |
| M3 | TU701 de bout en bout, un processus | décisions en moins de 10 ms, repli à 200 ms |
| M4 | Doubles réservations sur 1000 courses | 7 sans protection (1000 avec pause), 0 avec le moniteur |
| M5 | Échéances manquées, nœud A, U de 0,5 à 0,9 | RM : 10 dès U = 0,6 ; DM et EDF : 0 |
| M5 | Au-delà de U = 1 | RM et DM sacrifient les tâches basses (14 à 21 % des jobs) ; EDF : 87 à 93 % |
| M6 | Correspondances tenues, `trois_vols` | ordre fixe 40 / 75, guidé par l'IA 75 / 75, IA coupée 40 / 75 |
| M7 | Aller-retour TCP local ; reprise | 0,05 à 0,16 ms en médiane ; D relancé, mêmes décisions |
| M8 | Injection → décision, 22 exécutions | médiane 7 ms, max 40 ms (201 ms IA coupée), budget 400 ms |
| M8 | Surcharge x128, sans puis avec tri à l'entrée de T0 | 812 ms puis 177 ms, 0 deadline manquée dans les deux cas |
| FIN | Démonstration répétée | 3 fois en 54 s, décisions identiques |

## 9.6 Limites

Annoncées avant que le jury les trouve :

- **WSL 2 est une machine virtuelle.** Windows ajoute de la gigue (E0 : 2 à 4 ms) et vole 1 à
  3 % du temps du cœur (M5). On la mesure et on la met dans l'analyse : jusqu'à U = 0,9, la
  machine réelle manque exactement les mêmes échéances que la simulation. Un noyau
  PREEMPT_RT sur une vraie machine serait l'étape suivante.
- **Une prédiction n'est pas une garantie.** Le modèle se trompe sur environ 11 % des groupes à
  risque (rappel de 88,6 %) et donne environ 18 % de fausses alertes. Ce qui est garanti vient
  du code C : la bande haute, l'attente bornée de l'IA, le repli. Dans `trois_vols`, une règle
  simple (le bus utile le plus proche d'abord) ferait aussi bien que l'IA.
- **Données synthétiques.** Étiquettes produites par une règle causale, plus du bruit et des
  variables cachées. Le modèle apprend ce monde simulé, pas un vrai aéroport. Même chose pour
  les scénarios de charge.
- **Portes simplifiées.** Un créneau par porte, sans chevauchement partiel.
- **Une seule machine, un seul cœur.** Le M7 répartit les nœuds en processus reliés par TCP,
  sur la boucle locale. Un vrai réseau ajouterait propagation et gigue, et demanderait des
  horloges synchronisées (PTP) pour mesurer un aller simple.
- **Pas de reprise d'état.** Un nœud D relancé repart vide (M7).
- **La surcharge d'entrée n'est pas vue par les deadlines.** Les échéances comptent depuis la
  libération de chaque tâche. Au-delà de 50 événements/s, l'attente devant T0 n'apparaît dans
  aucune : seul le temps de bout en bout la montre (M8). Le tri à l'entrée de T0 choisit quoi
  traiter, sans créer de capacité. Si les seuls retards et pannes dépassaient 50 par seconde,
  il faudrait baisser l'intervalle minimal de T0 et refaire l'analyse.
- **Décisions « file » : 750 ms et non 400.** Elles attendent l'échantillon suivant de T2,
  tâche périodique de 500 ms. Ce budget est assumé : la file évolue en minutes, pas en
  millisecondes.
- **Périmètre d'une équipe de quatre.** L'énoncé prévoit six étudiants, ce qui donne :
  - un seul scénario de fond, TU701 ;
  - un seul modèle en production ;
  - pas d'interface graphique, la démonstration se lit dans le terminal et sur les
    chronologies.

## 9.7 Conclusion

Le système fait ce que l'énoncé demande, de bout en bout :
1. un événement arrive ;
2. des threads POSIX à priorités fixes le traitent ;
3. l'IA conseille ;
4. un moniteur protège les portes et un sémaphore les bus ;
5. la décision tombe en quelques millisecondes, dans un budget de 400 ms, sur un ou plusieurs
   processus.

Trois résultats dépassent la simple démonstration :

1. **Deadline Monotonic plutôt que RM ou EDF**, mesuré et pas seulement calculé : quand une
   deadline est plus courte que la période (T5), RM échoue. Au-delà de U = 1, EDF s'effondre là
   où les priorités fixes protègent les tâches critiques.
2. **L'IA a sa place dans l'ordonnancement, mais confinée.** Elle ne réordonne que sa bande et
   ne bloque jamais plus de 200 ms. Sur une ressource rare, elle fait passer les correspondances
   tenues de 40 à 75 sur 75. Quand elle se tait, le système reste correct.
3. **Tenir chaque deadline ne suffit pas.** Sous surcharge, aucune tâche ne manquait son
   échéance alors que des décisions arrivaient deux fois trop tard : l'analyse de temps de
   réponse suppose des arrivées qui respectent l'intervalle minimal. Seule la mesure de bout en
   bout l'a montré, et le tri à l'entrée de T0 l'a corrigé.

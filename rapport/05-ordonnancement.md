# 5. Ordonnancement RM, DM et EDF (M5)

Trois outils, et la même question pour chacun : les échéances sont-elles tenues, et pourquoi ?

1. **L'analyse**, à la main puis dans `tools/simulateur.py` : U, borne de Liu et Layland, temps
   de réponse par itération, test de la demande processeur pour EDF.
2. **La simulation** (`tools/simulateur.py`) : RM, DM et EDF sur un processeur, préemptifs, en
   événements discrets, avec un temps en microsecondes.
3. **L'exécution réelle** (`node_a_edge/sched.c`, `build/sched`) : des threads épinglés sur le
   CPU 0, en SCHED_FIFO, qui exécutent exactement C par job.

Tout est relancé par `sudo make m5`. Les tableaux et les chronogrammes sont dans `results/m5/m5.md`
et `results/m5/*.png`, les mesures brutes dans `results/m5/reel/`.

## 5.1 Analyse à la main

### Exemple de l'énoncé : t1 (C 5, T 20), t2 (10, 50), t3 (20, 100), D = T

U = 5/20 + 10/50 + 20/100 = **0,65**. La borne de Liu et Layland pour 3 tâches vaut
3(2^(1/3) − 1) = 0,780. Comme U ≤ 0,780, RM est ordonnançable. Le test est suffisant ; les
temps de réponse donnent la valeur exacte.

Sous RM, l'ordre des priorités est t1 > t2 > t3. Chaque temps de réponse se calcule par
itération, en partant de la somme des C des tâches concernées :

```
R1 = 5
R2 = 10 + ⌈R2/20⌉·5                 : 15 → 10 + 1·5 = 15                    R2 = 15
R3 = 20 + ⌈R3/20⌉·5 + ⌈R3/50⌉·10    : 35 → 20 + 2·5 + 1·10 = 40
                                      40 → 20 + 2·5 + 1·10 = 40            R3 = 40
```

On retrouve **R = 5, 15, 40 ms**, toutes inférieures à D. Les échéances valent ici les
périodes, donc DM donne le même ordre que RM. EDF est ordonnançable puisque D = T et U ≤ 1.

### Cas du cours : A (C 2, T 5), B (C 4, T 7)

U = 2/5 + 4/7 = **0,971**. C'est au-dessus de la borne RM pour deux tâches (0,828), mais sous 1.

- **RM** : R_B = 4 + ⌈R_B/5⌉·2. L'itération donne 6, puis 4 + 2·2 = 8. On obtient R_B = 8 > 7 :
  **RM échoue**.
- **EDF** : D = T et U ≤ 1, donc **EDF réussit**. Ce cas montre qu'EDF est optimal sur un
  processeur.

### Nœud A, C multipliés par 4 : la borne de Liu et Layland ne suffit pas

Les tâches du nœud A ont, avec les C estimés au M3, U = 0,145. RM range les priorités par
période (T0, T1, T4, T5, T9) et DM par échéance (T0, **T5**, T1, T4, T9). Avec les C nominaux,
les deux politiques tiennent : sous RM, R_T5 = 2 + 1 + 5 + 3 = 11 ms ≤ 50 ms.

Multiplions tous les C par 4. On obtient U = **0,58**, bien sous la borne de 0,743 pour 5 tâches.
Pourtant RM échoue :

```
RM : R_T5 = 8 + ⌈R/20⌉·4 + ⌈R/100⌉·20 + ⌈R/100⌉·12 : 44 → 8 + 12 + 32 = 52 → 52    52 > 50
DM : R_T5 = 8 + ⌈R/20⌉·4                            : 12 → 12                        12 ≤ 50
```

La borne de Liu et Layland suppose D = T. Or T5 a une échéance de 50 ms pour un intervalle
minimal de 200 ms. RM donne à T5 une priorité faible, puisque sa période est longue, alors que
son échéance est courte. C'est exactement le cas où **DM est meilleur que RM**, et c'est
pourquoi `airport` utilise DM depuis le M3.

## 5.2 Simulateur

`tools/simulateur.py` est un simulateur à événements discrets, sur un processeur, préemptif :
- les activations sont synchrones à t = 0, ce qui est l'instant critique ;
- une tâche sporadique est simulée à son intervalle minimal, ce qui est son pire cas ;
- un job en retard n'est pas abandonné, ce qui rend l'effet domino visible ;
- un job compte s'il a son échéance dans la fenêtre simulée.

Il contient aussi l'analyse : U, borne de Liu et Layland, RTA avec gigue J, blocage B et
auto-suspension S, et le test EDF par la demande processeur dbf(L) ≤ L. Ce dernier test est
nécessaire dès que D < T.

`python tools/simulateur.py test` vérifie les trois cas ci-dessus :
- R = 5, 15, 40 en analyse comme en simulation ;
- A/B : RM échoue, EDF passe ;
- nœud A × 4 : R_T5 = 52 ms en RM et 12 ms en DM, avec le même résultat simulé.

## 5.3 Exécution réelle : `build/sched`

Chaque tâche est un thread SCHED_FIFO épinglé sur le CPU 0. Le job k est activé à
t0 + k·T par `clock_nanosleep(TIMER_ABSTIME)`.

- **Travail calibré sur l'horloge.** Le job relit `CLOCK_MONOTONIC` en boucle. Il additionne
  les intervalles de moins de 15 µs entre deux lectures : pendant ces intervalles, il tournait.
  Il s'arrête quand la somme atteint C. Un intervalle plus long est une préemption, par une
  tâche plus prioritaire ou par l'hyperviseur. Cet intervalle ne compte pas, et il sépare deux
  segments du chronogramme réel. La boucle ne dépend donc pas d'un nombre d'itérations
  calibré.
- **RM et DM.** Priorités fixes 80, 79… par période ou par échéance.
- **EDF par priorités dynamiques.** Chaque thread porte l'échéance absolue de son job courant,
  ou de son prochain job s'il dort. Les priorités SCHED_FIFO suivent l'ordre de ces échéances.
  Une échéance ne change qu'à la fin d'un job : c'est le seul moment où l'on reclasse
  (`pthread_setschedprio`). Un thread qui se réveille a donc déjà la bonne priorité. Une
  première version donnait au thread qui se réveille la priorité 90, le temps d'inscrire son
  échéance. Elle manquait des échéances dès U = 0,5 : le réveil ne préemptait pas la tâche en
  cours. Elle a été remplacée.
- **Pourquoi pas SCHED_DEADLINE.** L'E0 a vérifié que le noyau l'accepte. Mais un thread
  SCHED_DEADLINE ne peut pas être restreint à un cœur :
  - `sched_setaffinity` puis `sched_setattr` donne `EPERM` ;
  - l'ordre inverse donne `EBUSY`.

  Il faudrait une partition cpuset isolant le CPU 0, c'est-à-dire modifier la configuration
  du système. Sans cela, SCHED_DEADLINE fait de l'EDF global sur les 20 cœurs, ce qui ne
  répond pas à la question posée, qui porte sur un seul processeur.
- **`--eveil`.** Un thread SCHED_FIFO de priorité 1 occupe le CPU 0 quand aucune tâche n'a de
  travail, pour que le cœur virtuel ne s'endorme jamais. Effet mesuré sur le retard de réveil
  de la tâche la plus prioritaire, sur trois essais de 2 s :
  - en moyenne, de 0,07–0,10 ms à 0,01–0,02 ms ;
  - au pire, de 0,36–0,59 ms à 0,04–0,07 ms en général, avec une pointe isolée à 1 ms.

## 5.4 Résultats

**Exemple de l'énoncé**, 1 000 ms, 80 jobs par politique, 0 échéance manquée partout.

| | t1 | t2 | t3 |
|---|---|---|---|
| R analyse = R simulé | 5 | 15 | 40 |
| R max réel, RM | 5,8 | 18,3 | 48,9 |
| R max réel, DM | 5,9 | 16,3 | 48,1 |
| R max réel, EDF | 5,8 | 16,1 | 47,6 |
| **Analyse avec J = 0,8 ms et C × 1,03** | 6,0 | 16,3 | 47,2 |

**Cas du cours**, 700 ms : 140 jobs de A et 100 de B.

| Jeu | U | RM : manquées (sim. / réel) | EDF : manquées (sim. / réel) |
|---|---|---|---|
| A (2, 5), B (4, 7) | 0,971 | 20 / 90 | 0 / 29 |
| A (1,9 ; 5), B (3,8 ; 7) | 0,923 | 20 / 63 | 0 / 1 |

**Nœud A × 4**, 2 000 ms.

| | T0 | T5 | T1 | T4 | T9 |
|---|---|---|---|---|---|
| RM : R analyse = R simulé | 4 | **52** | 28 | 40 | 76 |
| RM : R max réel | 5,6 | **55,1** | 31,7 | 48,4 | 78,6 |
| RM : manquées (sim. / réel) | 0 / 0 | **10 / 10** | 0 / 0 | 0 / 0 | 0 / 0 |
| DM : R analyse = R simulé | 4 | 12 | 36 | 52 | 76 |
| DM : R max réel | 4,7 | 13,0 | 37,5 | 54,4 | 77,7 |
| DM : manquées | 0 | 0 | 0 | 0 | 0 |

Toutes les activations de T5 sont manquées sous RM, en simulation comme en réel. Aucune ne
l'est sous DM.

**Montée en charge.** Tous les C du nœud A sont multipliés par un même facteur, de U = 0,5 à 1,2.

| U | RM (sim. / réel) | DM (sim. / réel) | EDF (sim. / réel) |
|---|---|---|---|
| 0,5 | 0 / 0 | 0 / 0 | 0 / 0 |
| 0,6 à 0,9 | 10 / 10 (T5) | 0 / 0 | 0 / 0 |
| 1,0 | 12 / 12 | 12 / 18 | 12 / 36 |
| 1,1 | 12 / 32 | 22 / 22 | 124 / 132 |
| 1,2 | 32 / 32 | 22 / 32 | 140 / 142 |

Chaque essai compte 152 jobs. Courbes : `results/m5/charge.png`.

## 5.5 Les écarts entre simulation et exécution réelle

1. **Jusqu'à U = 0,9, la machine réelle donne exactement les mêmes échéances manquées que la
   simulation.** Avec RM, ce sont les 10 activations de T5 à partir de U = 0,6. Avec DM et EDF,
   aucune.
2. **Les temps de réponse réels dépassent ceux de l'analyse, pour deux causes mesurables.**
   - La gigue de réveil et les pointes de la plateforme : J ≈ 0,8 ms avec `--eveil` (une
     pointe à 1 ms a été vue), et jusqu'à 4 ms sans (E0).
   - Le temps volé par l'hyperviseur : environ 1 à 3 % du temps du CPU 0 part en trous de plus
     de 15 µs.

   Remettre J = 0,8 ms et C × 1,03 dans la même équation donne 6,0, 16,3 et 47,2 ms, pour
   5,8, 16,3 et 48,9 ms mesurés. L'analyse reste juste dès qu'on lui donne les bons J et C.
3. **L'effet de falaise.** t3 finit à 40 ms exactement, à l'instant même où t1 est réactivée.
   Le moindre retard ε fait passer t1 avant, et R3 vaut alors 45 + ε et non 40 + ε. Un
   ordonnancement serré sur une activation est fragile. C'est pourquoi l'analyse d'`airport`
   inclut J dès le départ (section 5.6). On voit le même effet pour T4 en RM (40 → 48,4 ms).
4. **Le cas du cours en réel.** U = 0,971, plus 3 % de surcoût, donne une charge effective de
   1,001 : la machine est en surcharge. RM manque 90 échéances au lieu de 20. EDF en manque 29
   au lieu de 0, en effet domino. Avec C × 0,95 (U effectif 0,951), EDF revient à une seule
   échéance manquée, et RM échoue toujours (63). La démonstration du cours tient donc, mais
   seulement avec une marge de quelques pour cent pour la plateforme.
5. **Surcharge : EDF s'effondre, les priorités fixes protègent.** Au-delà de U = 1, sous RM et
   DM, seules les tâches les moins prioritaires manquent leurs échéances (14 à 21 % des jobs).
   Sous EDF, presque tous les jobs finissent en retard (87 à 93 %), en simulation comme en réel :
   - EDF ne sacrifie personne ;
   - chaque job prend un peu de retard ;
   - ce retard se propage aux échéances suivantes.

   EDF est optimal sous U = 1, mais n'offre aucune garantie au-delà. C'est l'argument du M6 :
   le chemin critique reste à priorités fixes, et l'IA ne réordonne qu'une bande basse.
6. **Le noyau, et non la politique.** Le plan citait le piège de `sched_rt_runtime_us`
   (950 ms par seconde). Sur ce noyau (6.18), la limite prend la forme du *fair server* :
   - il réserve 50 ms par seconde (`/sys/kernel/debug/sched/fair_server`) aux tâches non temps
     réel ;
   - il ne le fait que si une telle tâche est prête sur le cœur.

   La première version de `--eveil` utilisait un thread SCHED_IDLE. Elle a provoqué des arrêts
   d'environ 51 ms par seconde à U ≥ 1, et une fois 795 ms. Avec un thread SCHED_FIFO de
   priorité 1, il n'y a plus aucun arrêt, et les échéances manquées à U = 1 retombent à la
   valeur simulée en RM.

   Le noyau WSL est aussi compilé en `PREEMPT_NONE` avec `NO_HZ_IDLE`. Cela explique une partie
   de la gigue : pas de préemption dans le noyau, et un réveil coûteux d'un cœur endormi.

## 5.6 Application au programme `airport`

Toutes les tâches d'`airport` tournent sur le CPU 0, aux priorités DM du M3. Les C sont les
budgets estimés du M3, de 10 à 200 fois les C mesurés. On prend une gigue J = 4 ms (pire cas
de l'E0, sans `--eveil`) et un blocage B = 0,1 ms (M4).

T4 peut attendre une porte 60 ms. Cette auto-suspension compte dans son propre R. Pour les
tâches moins prioritaires, on la compte comme une gigue supplémentaire de T4.

| Tâche | C | T ou Tmin | D | R analyse | R max mesuré (M4) |
|---|---|---|---|---|---|
| C-ia-recep | 0,1 | 100 | 100 | 4,2 | — |
| T0 | 1 | 20 | 20 | 5,2 | 0,30 |
| T5 | 2 | 200 | 50 | 7,2 | 0,28 |
| T1 | 5 | 100 | 100 | 12,2 | 2,4 |
| T4 | 3 | 100 | 100 | 78,2 | 0,02 |
| T6 | 10 | 100 | 300 | 28,2 | 0,12 |
| T2 | 20 | 500 | 500 | 52,2 | 1,1 |
| T7 | 2 | 100 | 500 | 54,2 | 0,05 |
| T9 | 5 | 1000 | 1000 | 59,1 | 19,5 |

U = 0,326. Toutes les tâches vérifient R ≤ D, avec une marge d'au moins 20 ms. La plus
serrée est T4 : 78 ms pour 100.

**T8 se vérifie par segments.** Ses deux attentes, celle de la porte et celle de l'IA, sont
bornées par des dates absolues calculées depuis son échéance (`decision.c`). La dernière
attente se termine au plus tard à D − 30 ms. Il suffit donc que le dernier segment de calcul
tienne en 30 ms. Avec la gigue et l'interférence des tâches plus prioritaires, ce segment a
R = 13,2 ms ≤ 30 ms. La deadline de 250 ms est tenue par construction, ce que confirment les
mesures : R max de T8 = 10,8 à 12,3 ms avec l'IA, 200,3 ms avec l'IA coupée.

**Pour l'intégration (M8) :**
- aucune tâche SCHED_OTHER ne doit être prête sur le CPU 0 quand la charge temps réel est
  forte, sinon le *fair server* l'interrompt ;
- garder le cœur éveillé (`--eveil`) divise le retard moyen de réveil par 5 environ.

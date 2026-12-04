# 3. Modélisation temps réel et threads POSIX (M3)

Les nœuds A, C et D tournent dans un seul processus, `airport --role all`. Ses threads sont
en SCHED_FIFO à priorités fixes, épinglés sur un seul cœur (CPU 0), mémoire verrouillée.
Le nœud B (Python) reste un processus à part, joint par TCP.

## 3.1 Les briques du chapitre 4

| Besoin | Mise en œuvre | Fichier |
|---|---|---|
| Période sans dérive | `clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME)` ; activation k+1 = activation k + P | `common/rt.c`, `common/tache.c` |
| Priorités fixes | `SCHED_FIFO`, `PTHREAD_EXPLICIT_SCHED`, priorité par thread | `common/rt.c` |
| Un seul cœur | `pthread_attr_setaffinity_np` (CPU 0 par défaut, `--cpu N`) | `common/rt.c` |
| Pas de défaut de page | `mlockall(MCL_CURRENT | MCL_FUTURE)`, piles de 256 Ko | `node_a_edge/main.c` |
| Inversion de priorité | mutex `PTHREAD_PRIO_INHERIT` sur toutes les données partagées | `rt_mutex_init` |
| Tâche sporadique | file bornée producteur / consommateur : `sem_t vides`, `sem_t pleins`, mutex | `common/file.c` |
| Intervalle minimal | un événement arrivé trop tôt est libéré à « dernière libération + Tmin » | `tache_liberation` |
| Attente bornée de l'IA | `sem_clockwait(CLOCK_MONOTONIC)` sur une date absolue | `node_c_decision/decision.c` |
| Mesure de C | `CLOCK_THREAD_CPUTIME_ID` : temps CPU du job, préemptions exclues | `tache_job_fin` |
| Mesure de R | fin du job − date de libération, sur `CLOCK_MONOTONIC` | `tache_job_fin` |
| Journal sans entrée-sortie | tampon circulaire en mémoire, vidé par T9 | `common/journal.c` |

**`sem_clockwait` plutôt que `sem_timedwait`.** Le plan prévoyait `sem_timedwait`. Mais
`sem_timedwait` attend une date sur `CLOCK_REALTIME`, qu'un réglage de l'heure peut faire
sauter. `sem_clockwait` (glibc 2.30 et plus) a exactement la même sémantique, mais prend
`CLOCK_MONOTONIC`, l'horloge de toutes nos deadlines.

**Les trois pièges du plan sont évités.**
- Aucune période n'est attendue en durée relative.
- Aucune tâche critique n'écrit sur la sortie : seule T9, de priorité 10, le fait.
- Toutes les attentes de condition sont en boucle : `while (sem_wait(...) != 0)` sur `EINTR`,
  ainsi que la reprise de `clock_nanosleep` et de `sem_clockwait`.

## 3.2 Threads et priorités

Les priorités suivent l'ordre des deadlines (Deadline Monotonic), sur tout le processus, car
tout s'exécute sur un seul cœur. La comparaison RM, DM et EDF est faite au M5.

| Thread | Prio | Tâche | Type | P ou Tmin | D |
|---|---|---|---|---|---|
| `C-ia-recep` | 88 | réception des réponses de B (court, comme une interruption) | — | — | — |
| `A-T0-acquis` | 85 | T0 acquisition | sporadique | 20 ms | 20 ms |
| `A-T5-alerte` | 80 | T5 alerte porte hors service | sporadique | 200 ms | 50 ms |
| `A-T1-vols` | 75 | T1 surveillance des vols | périodique | 100 ms | 100 ms |
| `A-T4-pool1..3` | 74 | T4 allocation des portes (pool de 3) | sporadique | 100 ms | 100 ms |
| `C-T8-decision` | 70 | T8 décision | sporadique | 100 ms | 250 ms |
| `D-T6-chemin` | 60 | T6 chemin passager | sporadique | 100 ms | 300 ms |
| `D-T2-files` | 55 | T2 files de sécurité | périodique | 500 ms | 500 ms |
| `D-T7-notif` | 54 | T7 notification | sporadique | 100 ms | 500 ms |
| `T9-journal` | 10 | T9 vidage du journal | périodique | 1 000 ms | 1 000 ms |

Les messages entre A, C et D gardent le format figé au M1 (`msg_t`). Dans un seul processus,
`routage_envoyer()` les dépose dans la file de la tâche destinataire. Au M7, le même appel les
enverra sur TCP.

## 3.3 TU701 de bout en bout

Commande : `make m3`, en root. Elle lance `scripts/run_m3.sh`, qui fait deux passes : TU701
avec le nœud B, puis `ia_coupee` avec B muet.

Chaîne de 10 h 10 (`results/m3_tu701.log`, temps depuis le lancement) :

| Temps (ms) | Tâche | Ce qui se passe |
|---|---|---|
| 10 097,805 | T0 | reçoit `GATE_DOWN G12` (transit de 0,52 ms depuis l'injecteur) |
| 10 097,956 | T5 | retire G12 des portes attribuables ; TU701 n'a plus de porte → `EVENT porte_hs` vers C |
| 10 098,094 | T4 | un thread du pool réserve **G15**, la porte libre la plus proche de G22 |
| 10 104,257 | T8 | risque 0,514 donné par l'IA → **DECISION** : TU701 prioritaire, porte G15 (6,4 ms après l'événement) |
| 10 104,328 | T6 | chemin G15 > H > S1 > G22, 450 m, bus B1 |
| 10 104,431 | T7 | notification aux 35 passagers |

Les trois décisions du scénario :

| Heure | Cause | Porte | Risque (IA) | Prioritaire | R de T8 | Événement → décision |
|---|---|---|---|---|---|---|
| 10:05:00 | retard de 20 min | G12 | 0,538 | oui | 12,3 ms | 12,3 ms |
| 10:10:00 | G12 hors service | G15 | 0,514 | oui | 6,3 ms | 6,4 ms |
| 10:10:27 | file S1 à 120 personnes | G15 | **0,844** | oui | 6,5 ms | 452 ms |

Le risque suit la situation. À 10 h 05, l'attente à la sécurité est de 4 min : 0,54. Le passage
à G15 rapproche la porte de départ : 0,51. Quand la file atteint 120 personnes (12 min
d'attente), il monte à 0,84, la valeur de l'énoncé.

## 3.4 Temps mesurés

TU701 avec B, SCHED_FIFO, CPU 0 (`results/m3_tu701.md`) :

| Tâche | Activations | C estimé (ms) | C max mesuré (ms) | R max (ms) | D (ms) | Dépassements |
|---|---|---|---|---|---|---|
| T0 | 3 | 1 | 0,120 | 0,266 | 20 | 0 |
| T5 | 1 | 2 | 0,048 | 0,074 | 50 | 0 |
| T1 | 117 | 5 | 0,012 | 2,304 | 100 | 0 |
| T4 (×3) | 1 | 3 | 0,037 | 0,046 | 100 | 0 |
| T8 | 4 | 2 | 0,410 | 12,306 | 250 | 0 |
| T6 | 3 | 10 | 0,086 | 0,193 | 300 | 0 |
| T2 | 24 | 20 | 0,089 | 2,046 | 500 | 0 |
| T7 | 3 | 2 | 0,062 | 0,120 | 500 | 0 |
| T9 | 12 | 5 | 1,312 | 15,790 | 1 000 | 0 |

Avec l'IA coupée (`results/m3_ia_coupee.md`) : **T8 R max = 200,3 ms ≤ 250 ms**, 0 dépassement.

Constats :

1. **Aucune deadline manquée** dans les deux passes.
2. **Les C mesurés sont 10 à 200 fois sous les estimations.** On garde pourtant les C estimés
   comme budgets pour l'analyse du M5. Trois événements ne donnent pas un pire cas : le M5
   mesurera sous charge croissante.
3. **Le R de T8 est fait presque entièrement d'attente.** Son C reste sous 0,5 ms, mais son R
   vaut 6 à 12 ms avec l'IA, et 200 ms sans elle. C'est l'attente de B, pendant laquelle le
   processeur sert les autres tâches.
4. **T1 et T2 ont un R max d'environ 2 ms pour un C de 0,01 ms.** C'est la gigue de réveil de
   WSL2 mesurée à l'E0, pas de l'interférence.
5. **T9 atteint 16 à 26 ms de R**, car elle écrit dans `/mnt/c`. Elle a la priorité la plus
   basse, donc ce coût ne retarde aucune autre tâche. C'est le résultat attendu du journal en
   mémoire (constat du M1).
6. **L'intervalle minimal est appliqué.** `QUEUE_LEVEL` arrive 0,05 ms après `GATE_DOWN` ;
   T0 le libère 20 ms après la libération précédente (« Retardées par Tmin » = 1).
7. **Les priorités sont visibles dans le journal.** Quand T2 publie l'attente de 12 min, la
   ligne de T8 (priorité 70) apparaît *avant* celle de T2 (priorité 55). Le dépôt dans la file
   de T8 a réveillé T8, qui a préempté T2 avant qu'elle écrive au journal.

## 3.5 IA coupée : le repli dans le délai

Avec `ia_coupee`, B reçoit les requêtes mais ne répond jamais (`server.py --muet`). Pour
chaque décision, T8 attend jusqu'à l'échéance de 200 ms (`sem_clockwait`), puis applique la
règle de repli : 35 passagers en correspondance > 20, et marge de 35 min < 40, donc
prioritaire.

| Cause | Source | Attente de l'IA | R de T8 | D de T8 |
|---|---|---|---|---|
| retard | repli (délai IA dépassé) | 200,10 ms | 200,16 ms | 250 ms |
| porte_hs | repli (délai IA dépassé) | 200,17 ms | 200,22 ms | 250 ms |
| file | repli (délai IA dépassé) | 200,05 ms | 200,08 ms | 250 ms |

La porte est réservée de la même façon (G15). L'IA ne fait que conseiller : son absence
retarde la décision d'au plus 200 ms, et ne la change pas pour TU701.

L'attente de l'IA est bornée par la plus proche de deux dates : 200 ms après l'envoi, ou
l'échéance de T8 moins 30 ms. Si la réservation de la porte a déjà pris du temps, l'IA a donc
moins de temps, mais la deadline de 250 ms tient toujours.

## 3.6 Limites et suites

- **Chaîne de la file de sécurité : 452 ms.** `QUEUE_LEVEL` est lu par T2, tâche *périodique*
  de 500 ms : il attend en moyenne une demi-période avant d'être publié. Cette chaîne n'est pas
  sur le chemin critique (le budget de 400 ms porte sur retard et porte → décision), mais elle
  le dépasse. Au M6, on comparera avec une publication sporadique déclenchée par
  `QUEUE_LEVEL`.
- **Trois événements seulement.** Les C max ne sont pas des pires cas. La charge croissante et
  la vérification des temps de réponse calculés sont au M5.
- **Course sur les portes.** Le moniteur des portes est un premier jet, déjà correct (un seul
  mutex). La démonstration de la double réservation sans synchronisation et le sémaphore des
  portes libres sont au M4.
- Sans root, `airport --rt` le signale et tourne en SCHED_OTHER : les mesures sont alors
  indicatives (`Ordonnancement : SCHED_OTHER` dans le bilan).

## 3.7 Commandes

```bash
make                       # 0 avertissement
sudo make m3               # deux passes : tu701 (avec B) et ia_coupee (B muet)
./build/airport --help     # options : --rt, --cpu, --sans-ia, --ia, --mesures...
```

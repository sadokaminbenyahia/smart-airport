# 4. Synchronisation : sémaphores et moniteur (M4)

L'énoncé pose le problème ainsi : deux vols perdent leur porte au même moment et réclament
la même porte libre. Sans synchronisation, chacun peut croire l'avoir obtenue. Ce chapitre
montre la faute, puis le moniteur qui l'empêche, avec des mesures.

## 4.1 Données partagées et protections

| Donnée | Threads qui y accèdent | Protection | Fichier |
|---|---|---|---|
| État des portes | T4 (pool de 3), T5 (panne), T0 (GATE_RELEASE), bilan | **moniteur** : mutex PI + sémaphore `libres` | `node_a_edge/gates.c` |
| Bus (5) | T6 (prend), T2 (rend) | **sémaphore compteur** `sem_init(&bus, 0, 5)` + mutex PI | `node_d_passagers/passagers.c` |
| Table des vols | T0, T1, T4, T5 | mutex PI | `node_a_edge/vols.c` |
| Files des tâches sporadiques | producteur / consommateur | `sem_t vides`, `sem_t pleins` + mutex (M3) | `common/file.c` |

A reste le seul propriétaire des portes : C ne fait que demander (GATE_REQ) et reçoit
une réponse (GATE_ACK). Toute la concurrence sur les portes est donc dans un seul processus.

## 4.2 Le moniteur des portes

Le moniteur regroupe l'état des portes et les opérations qui le modifient. Aucune autre
partie du code ne touche à cet état.

- **Mutex `PTHREAD_PRIO_INHERIT`** : l'exclusion mutuelle. Le choix de la porte (lecture)
  et sa réservation (écriture) se font dans la même section critique. C'est ce qui manque
  à la version fautive.
- **Sémaphore `libres`** : il compte les portes libres. Un thread fait P avant d'entrer.
  - Un vol **non prioritaire** utilise `sem_trywait` : s'il n'y a pas de porte, il
    n'attend pas.
  - Un vol **prioritaire** utilise `sem_clockwait(CLOCK_MONOTONIC)` sur une date absolue,
    au plus `T4_DELAI_PORTE_MS = 60 ms`. Avec la deadline de T4 (100 ms), il reste
    40 ms pour le calcul et la gigue de WSL2 (J ≈ 4 ms, E0).

| Opération | Qui | Effet |
|---|---|---|
| `gates_reserver` | T4 | P (borné), puis sous le mutex : la porte libre la plus proche du départ ; l'ancienne porte du vol est rendue |
| `gates_hors_service` | T5 | sous le mutex : porte HS. Elle renvoie le vol touché, que A signale à C (EVENT `porte_hs`) |
| `gates_liberer` | T0 (GATE_RELEASE) | sous le mutex : porte libre, puis V |
| `gates_verifier` | bilan, tests | contrôle de l'invariant ci-dessous |

**La dette : panne d'une porte dont le jeton est déjà pris.** Un thread peut avoir fait P
(il tient un jeton) sans avoir encore pris le mutex. Si, à ce moment, T5 met en panne la
dernière porte libre, il n'y a plus de jeton à retirer du sémaphore. T5 note alors une
**dette**. Le thread en transit la paie : il trouve zéro porte libre, efface la dette et
échoue proprement. Notons S la valeur du sémaphore, E le nombre de threads entre P et le
mutex, L le nombre de portes libres. Toutes les opérations conservent :

```
S + E = L + dette
```

Au repos (E = 0), S = L et la dette est nulle. `gates_verifier()` le contrôle à la fin de
chaque exécution d'`airport` et du stress.

**Pas d'interblocage.** Le mutex des portes n'est jamais pris en même temps que celui de la
table des vols. T4 appelle `gates_reserver`, puis `vols_maj_porte`, l'un après l'autre. Aucune
attente circulaire n'est possible. Le sémaphore est pris **avant** le mutex, jamais pendant :
un thread qui attend une porte ne bloque pas le moniteur.

## 4.3 Banc d'essai : `tests/test_gates.c`

Les threads sont en SCHED_OTHER, sur plusieurs cœurs, pour que les deux demandeurs
s'exécutent vraiment en parallèle. Tableau complet : `results/m4.md`.

**Course de l'énoncé, 1 000 fois.** G12 est hors service, G15 et G18 sont libres. TU701
(départ G22) et TU702 (départ G24) préfèrent tous deux G15. Les deux threads partent du même
point grâce à une barrière POSIX.

| Mode | Doubles attributions |
|---|---|
| Sans verrou, sans pause | 7 / 1 000 |
| Sans verrou, pause de 200 µs entre lecture et écriture | 1 000 / 1 000 |
| **Moniteur** | **0 / 1 000** |

Sans pause, la fenêtre entre lecture et écriture ne dure que quelques instructions : la faute
est rare (7 fois sur 1 000), donc facile à manquer en test. La pause de 200 µs simule une
préemption dans cette fenêtre, et la faute devient systématique. Dans les deux cas, l'état
final ne contient qu'un des deux vols : l'autre groupe serait envoyé vers une porte occupée.

**Attente bornée sur le sémaphore.** Seule G15 existe, et TU701 la tient.

| Demande | Résultat | Attente |
|---|---|---|
| TU702 prioritaire, délai 300 ms ; G15 libérée à 50 ms | G15 | 50,5 ms |
| TU703 non prioritaire | refus immédiat | 0,001 ms |
| TU703 prioritaire, délai 100 ms, rien ne se libère | refus | 103,5 ms |

Les 3,5 ms au-delà du délai correspondent à la gigue de réveil mesurée à l'E0 sous WSL2
(threads SCHED_OTHER ici).

**Stress.** Quatre threads font 3 000 réservations chacun pendant qu'un cinquième met des
portes en panne et les répare au hasard. Résultat : 10 323 réservations, 1 677 refus,
2 426 portes perdues par panne. Il n'y a jamais eu deux détenteurs d'une même porte
(compteur atomique), et l'invariant est vérifié au repos.

**Bus.** Huit groupes demandent un bus en même temps. Sans sémaphore, jusqu'à 8 transferts ont
lieu en même temps, alors qu'il n'y a que 5 bus. Avec `sem_init(&bus, 0, 5)`, P avant et V
après, il n'y en a jamais plus de 5. Dans `airport`, T6 fait P avec `sem_trywait`. S'il n'y a
aucun bus, le groupe marche : une tâche critique n'attend pas un bus. T2 rend le bus (V) à la
fin du transfert.

## 4.4 Trace dans `airport` : `scenarios/portes_concurrentes.json`

Le scénario :
- 10:05 : TU701 annonce 20 min de retard.
- 10:08 : TU702 annonce 15 min de retard.
- 10:10 : G12 (TU701) et G10 (TU702) tombent en panne au même instant.
- 10:20 : G12, réparée, est rendue.

L'exécution est en SCHED_FIFO sur le CPU 0, avec le nœud B.

```
[10:10:00] T5 ALERTE G12 hors service ; TU701 perd sa porte G12 : réaffectation demandée à C
[10:10:00] T4 [thread 1] porte G15 réservée pour TU701 (la plus proche de G22)
[10:10:00] T8 DECISION TU701 (porte_hs) : porte G15, risque 0.514 [IA], PRIORITAIRE, bout en bout 7.2 ms
[10:10:01] T5 ALERTE G10 hors service ; TU702 perd sa porte G10 : réaffectation demandée à C
[10:10:01] T4 [thread 2] porte G18 réservée pour TU702 (la plus proche de G24)
[10:10:01] T8 DECISION TU702 (porte_hs) : porte G18, risque 0.025 [IA], normal, bout en bout 29.3 ms
[10:20:00] T0 porte G12 libérée
État final : G10:HS G11:TU703 G12:libre G15:TU701 G18:TU702 ; contrôle du moniteur : cohérent
```

TU701 obtient G15, puis TU702 obtient G18. Aucune deadline n'est manquée. Les 29,3 ms de
bout en bout pour TU702 incluent 20 ms d'intervalle minimal : T0 a libéré la seconde panne
à « première libération + Tmin » (une activation « retardée par Tmin » dans le tableau des
tâches).

**Constat : dans cette version, la course n'a pas lieu dans `airport`.** Avec
`airport --sans-verrou 200` (moniteur retiré), on obtient la même trace. Deux raisons :
1. T0 espace les deux pannes de 20 ms.
2. T8 est le seul client des portes, et il attend le GATE_ACK de TU701 avant de traiter
   TU702.

Le pool T4 ne reçoit donc jamais deux GATE_REQ en même temps. Le moniteur reste
indispensable, pour trois raisons :
- T4 et T5 ou T0 sont réellement concurrents : une panne ou une libération peut survenir
  pendant une réservation. C'est le cas couvert par le stress et par la dette.
- Au M7, plusieurs nœuds C ou un opérateur pourront demander des portes en parallèle.
- Une sûreté qui dépend d'un hasard de calendrier (Tmin de T0, T8 séquentiel) n'est pas une
  garantie.

Sans moniteur, le sémaphore n'est plus tenu à jour, et le contrôle final le signale
(« sémaphore 2, portes libres 1 »).

## 4.5 Conséquences pour l'analyse (M5)

- **Blocage par une priorité plus basse (B).** Les sections critiques du moniteur sont un
  parcours d'au plus 16 portes, de l'ordre de 10 µs (C max mesuré de T4 : 0,012 ms). Avec
  l'héritage de priorité, une tâche est bloquée au plus une fois par mutex qu'elle partage
  avec une tâche moins prioritaire. On retiendra B = 0,1 ms par ressource, majoration large.
- **Auto-suspension.** Un thread T4 prioritaire peut attendre jusqu'à 60 ms sur `libres`. Il
  ne consomme alors pas de processeur, donc ce temps ne gêne pas les autres tâches. Mais il
  compte dans le R de T4, et dans celui de T8, qui attend le GATE_ACK. L'analyse du M5
  l'ajoute au temps de réponse de ces deux tâches.

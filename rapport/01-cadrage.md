# 1. Cadrage, scénario et architecture (M1)

## 1.1 Problématique choisie

**Gestion intelligente des correspondances, avec réaffectation des portes.**

Quand un vol arrive en retard ou que sa porte devient indisponible, une partie de ses
passagers risque de manquer leur vol suivant. Le système doit, dans des délais garantis :

1. recevoir et valider l'événement ;
2. estimer le risque de correspondance manquée (modèle d'IA, à titre de conseil) ;
3. attribuer une nouvelle porte sans jamais donner la même porte à deux vols ;
4. organiser le transfert du groupe en correspondance (chemin, bus, notification).

La garantie temporelle vient des nœuds écrits en C (A, C, D). L'IA, en Python, ne fait que
conseiller : si elle ne répond pas dans son délai, une règle déterministe décide à sa place.

## 1.2 Hypothèses de modélisation

| Hypothèse | Pourquoi |
|---|---|
| Un aéroport simulé, une seule aérogare, des portes G12, G15, G18… et une zone de sécurité S1 | Garder un modèle analysable à la main |
| Une porte = un seul créneau à la fois, sans chevauchement partiel | La réservation se réduit à un état libre / réservée / hors service |
| Un vol en retard garde ses passagers ; seuls les passagers en correspondance forment un « groupe » | C'est le groupe qui porte le risque |
| Les temps de marche entre portes sont connus (graphe pondéré) | Calcul du chemin passager déterministe |
| Le temps du scénario est accéléré : 1 min de scénario = 1 s réelle | Rejouer une matinée en quelques secondes, sans toucher aux deadlines |
| Les deadlines sont exprimées en temps réel (ms), pas en temps du scénario | Une deadline de 50 ms reste 50 ms quelle que soit l'accélération |
| Tout tourne sous WSL2 Ubuntu 22.04 (mesures E0 : pire réveil de 2 à 4 ms) | Gigue comptée explicitement dans l'analyse, voir `results/e0.md` |

## 1.3 Entités

| Entité | Champs | Propriétaire (seul à la modifier) |
|---|---|---|
| Vol | id, arrivée prévue, arrivée estimée, retard, passagers, porte, état | A |
| Porte | id, état (libre, réservée, hors service), vol, début et fin de créneau | A |
| Groupe en correspondance | vol d'arrivée, vol suivant, nombre, départ suivant, porte de départ | D |
| Zone de sécurité | id, personnes en file, attente estimée | D |
| Bus | id, état, groupe transporté (5 bus) | D |
| Graphe des portes | arêtes porte à porte, distance en mètres, temps de marche | D (copie en B) |

Chaque entité a **un seul propriétaire**. Les autres nœuds la demandent par message, ce qui
évite de partager un état entre processus au M7.

Données de TU701 (énoncé) : arrivée prévue 10 h 20 à G12, retard annoncé de 20 min donc arrivée
estimée 10 h 40, 240 passagers dont 35 en correspondance pour un départ à 11 h 15.
Choix complémentaires : vol suivant TU890 en porte G22, à 450 m de G15.

## 1.4 Événements, entrées et sorties

| Type | De → vers | Contenu | Nature |
|---|---|---|---|
| `FLIGHT_DELAY` | Simulateur → A | vol, retard, passagers, correspondances | Entrée sporadique |
| `GATE_DOWN` | Simulateur → A | porte, cause | Entrée sporadique, critique |
| `GATE_RELEASE` | Simulateur → A | porte, vol parti | Entrée sporadique |
| `QUEUE_LEVEL` | Simulateur → D | zone, personnes | Entrée sporadique |
| `EVENT` | A → C | événement validé | Interne |
| `PREDICT_REQ` | C → B | variables d'entrée du modèle | Interne |
| `RISK` | B → C | risque, temps d'inférence | Interne |
| `GATE_REQ` | C → A | vol, priorité, porte souhaitée | Interne |
| `GATE_ACK` | A → C | porte attribuée ou refus | Interne |
| `GROUP_REQ` | C → D | groupe, porte, priorité | Interne |
| `DECISION` | C → journal | actions, temps de réponse | Sortie |

**Entrées** : les quatre premiers types, produits par l'injecteur à partir d'un scénario daté.
**Sortie** : `DECISION` (porte attribuée, bus, chemin, notification, temps de réponse mesuré),
écrite au journal puis affichée dans la chronologie.

## 1.5 Ce qui doit être traité immédiatement, et ce qui peut attendre

| Traitement | Délai | Raison |
|---|---|---|
| Porte hors service : la retirer des portes attribuables (T5) | ≤ 50 ms | Toute attribution faite après doit déjà l'exclure |
| Acquisition et validation d'un événement (T0) | ≤ 20 ms | Premier maillon de toutes les chaînes |
| Décision pour un vol en retard, IA comprise (T8) | ≤ 250 ms | Budget événement → décision d'environ 400 ms |
| Réservation d'une porte (pool T4) | ≤ 100 ms | La décision attend la porte |
| Chemin passager, bus, notification (T6, T7) | ≤ 300 à 500 ms | Les passagers ont des minutes, pas des millisecondes |
| Surveillance des vols et des files (T1, T2) | toutes les 100 et 500 ms | Détection d'écarts, pas de réaction instantanée |
| Vidage du journal sur disque (T9) | toutes les 1 000 ms | Jamais d'écriture disque dans une tâche critique |
| Analyse historique, réentraînement du modèle (T10, Cloud) | aucune deadline | Des secondes de calcul, hors ligne |

## 1.6 Architecture

Architecture complète et diagramme : https://claude.ai/artifact/JUTUKKfuPRCq71BQ14d23s

| Nœud | Rôle | Langage | Tâches |
|---|---|---|---|
| A — Vols et portes | Acquisition, surveillance des vols, alerte, moniteur des portes | C, SCHED_FIFO, 1 cœur | T0, T1, T4, T5, T9 |
| C — Décision | Décision avec délai maximal sur l'IA, règle de repli | C | T8 |
| D — Passagers | Files de sécurité, chemin passager, bus, notification | C | T2, T6, T7 |
| B — IA | Risque de correspondance manquée (conseil) | Python, scikit-learn | T3 |
| Cloud simulé | Données, entraînement, simulateur RM/DM/EDF | Python | T10 |

A, C et D forment un seul binaire `airport` : `--role all` (un processus, M1 à M6) ou
`--role a|c|d` (un processus par nœud, M7). L'énoncé propose trois composants (Flight Monitor,
AI Predictor, Decision/Scheduler) : ils correspondent ici à A, B et C ; D ajoute les passagers.

**Chemin critique de TU701** : A·T0 (≤ 20 ms) → C·T8 attend B au plus 200 ms, sinon repli
(≤ 2 ms) → C·T8 décide (≤ 30 ms) → A·T4 réserve G15 sous moniteur (≤ 100 ms) → `DECISION`.
Ensuite, hors budget de décision : D·T6 et T7 (≤ 500 ms).

**Règle de repli** (si l'IA ne répond pas à temps) : un groupe est prioritaire si plus de
20 passagers sont en correspondance **et** si la marge avant le vol suivant est inférieure à
40 minutes. Pour TU701 : 35 > 20 et marge = 11 h 15 − 10 h 40 = 35 min < 40 → prioritaire.

## 1.7 Tâches

Une tâche sporadique est définie par l'**intervalle minimal** entre deux activations (ch. 7).
Les C sont des estimations de départ, remplacées par les mesures du M3.

| Tâche | Rôle | Type | C | P ou intervalle min. | Deadline | Criticité | Nœud |
|---|---|---|---|---|---|---|---|
| T0 | Acquisition des événements | Sporadique | 1 ms | 20 ms | 20 ms | Haute | A |
| T5 | Alerte critique (porte HS) | Sporadique | 2 ms | 200 ms | 50 ms | Très haute | A |
| T1 | Surveillance des vols | Périodique | 5 ms | 100 ms | 100 ms | Haute | A |
| T4 | Allocation des portes (pool de 3) | Sporadique | 3 ms | 100 ms | 100 ms | Haute | A |
| T9 | Vidage du journal | Périodique | 5 ms | 1 000 ms | 1 000 ms | Basse | A, C, D |
| T8 | Décision (attente IA comprise) | Sporadique | 2 ms | 100 ms | 250 ms | Haute | C |
| T3 | Prédiction du risque | Sporadique | 10 à 30 ms | 100 ms | 200 ms | Conseil | B |
| T2 | Files de sécurité | Périodique | 20 ms | 500 ms | 500 ms | Moyenne | D |
| T6 | Chemin passager | Sporadique | 10 ms | 100 ms | 300 ms | Moyenne | D |
| T7 | Notification du groupe | Sporadique | 2 ms | 100 ms | 500 ms | Moyenne | D |
| T10 | Analyse historique, réentraînement | Apériodique | secondes | — | aucune | Basse | Cloud |

**Pourquoi certaines tâches passent avant d'autres.** T5 a la deadline la plus courte après T0 :
une porte hors service encore attribuable produirait une décision fausse. T0 alimente toutes
les chaînes. T10 n'a pas de deadline et reste hors ligne.

**Charge du nœud A sur un cœur** : U = 1/20 + 5/100 + 3/100 + 2/200 + 5/1000 = 0,145, sous la
borne de Liu et Layland pour 5 tâches (0,743). RM ordonne T0, T1, T4, T5, T9 (par période),
DM ordonne T0, T5, T1, T4, T9 (par deadline) : T5 a D = 50 ms ≪ intervalle min. de 200 ms, le
cas où DM est meilleur. Sous RM, R(T5) = 11 ms ≤ 50 ms. L'analyse complète est faite au M5,
avec la gigue J ≈ 4 ms mesurée à l'E0.

## 1.8 Deux horloges

| Horloge | Unité | Sert à | Ne sert jamais à |
|---|---|---|---|
| Scénario (`t_scenario`) | heure de l'aéroport, `hh:mm:ss` | dater les vols, calculer retards et marges, alimenter l'IA | mesurer un temps de réponse, une deadline |
| Système (`t_mono_ns`) | `CLOCK_MONOTONIC`, ns | deadlines, périodes (attente sur date absolue), mesures | dater un vol |

`CLOCK_REALTIME` n'est jamais utilisée : elle peut être réajustée en cours d'exécution.
Sur une même machine, l'injecteur Python (`time.monotonic_ns()`) et le programme C lisent la
même horloge monotone : le temps de transit d'un message se mesure directement. Entre deux
machines (M7), on mesurera des allers-retours.

## 1.9 Format des messages (figé au M1)

Une ligne JSON par message sur TCP, avec `TCP_NODELAY` :

```json
{"id":"evt-0001","type":"FLIGHT_DELAY","origine":"SIM","destination":"A",
 "t_scenario":"10:05:00","t_mono_ns":81234567890123,
 "payload":{"vol":"TU701","retard_min":20,"passagers":240,"correspondances":35}}
```

- Les sept champs sont obligatoires ; un champ inconnu ou un type inconnu est rejeté.
- `payload` n'a qu'un niveau : valeurs texte (47 octets max), nombre ou booléen, 16 champs max.
- Une ligne fait au plus 1 024 octets.
- Implémentation : `common/protocole.h` et `protocole.c`, sans allocation dynamique.
  `tests/test_protocole.c` vérifie l'aller-retour, la lecture des lignes de l'injecteur et
  le rejet de 9 messages invalides.

## 1.10 Scénario TU701

Fichier `scenarios/tu701.json`, début à 10 h 00, accélération ×60 :

| Heure | Événement | Réaction attendue (M8) |
|---|---|---|
| 10:05 | `FLIGHT_DELAY` TU701, +20 min | IA : risque élevé (≈ 0,87) ou repli : prioritaire |
| 10:10 | `GATE_DOWN` G12 | T5 retire G12 en moins de 50 ms ; réaffectation de TU701 |
| 10:10 | `QUEUE_LEVEL` S1 = 120 personnes | T2 met à jour l'attente estimée à la sécurité |
| — | `DECISION` | TU701 → G15, groupe de 35 : chemin G15 → G22, bus, notification |

## 1.11 Démonstration du M1

```bash
make            # compile airport, rt_check, test_protocole (0 avertissement)
make test       # tests du protocole
make m1         # lance airport, rejoue TU701, affiche la trace (scripts/run_m1.sh)
```

Trace obtenue (`results/m1_tu701.txt`, 4 décembre 2026) :

```
[10:05:00] t_mono  +5146.152 ms | transit  0.410 ms | FLIGHT_DELAY SIM -> A  evt-0001  | vol=TU701 retard_min=20 passagers=240 correspondances=35
[10:10:00] t_mono +10152.645 ms | transit  0.379 ms | GATE_DOWN    SIM -> A  evt-0002  | porte=G12 cause=passerelle en panne
[10:10:00] t_mono +10155.892 ms | transit  3.340 ms | QUEUE_LEVEL  SIM -> D  evt-0003  | zone=S1 personnes=120
airport : fin de session - 3 message(s) recu(s), 0 rejete(s), 0 hors ordre, duree 10.0 s, transit moyen 1.376 ms, max 3.340 ms
```

Constats :

- Les trois événements arrivent dans l'ordre, 5 s puis 10 s après le départ : 5 et 10 minutes
  de scénario à ×60.
- Le transit simulateur → airport est de 0,2 à 0,5 ms. Seule exception : le troisième message,
  envoyé juste après le deuxième, montre 2,5 à 3,8 ms. Il attend dans le tampon que le thread
  ait fini d'**écrire la ligne précédente dans `/mnt/c`**, le dossier Windows, lent sous WSL.
  Avec la trace écrite dans `/tmp`, il tombe à 0,17 ms. C'est la preuve mesurée de la règle
  « pas d'entrée-sortie dans une tâche critique » : au M3, les tâches écriront dans un tampon
  circulaire en mémoire, vidé par T9.
- L'injecteur Python se réveille 6 à 26 ms après la date prévue, selon les passes. C'est sans
  conséquence, car chaque message porte son heure d'envoi réelle. Mais cela confirme que
  Python ne sert pas au chemin critique.

## 1.12 Reste à décider plus tard

| Question | Étape |
|---|---|
| Comment A charge l'état initial (vols, portes) : lecture du scénario ou configuration C | M3 |
| Nombre de threads du pool T4 et taille des files producteur / consommateur | M3, M4 |
| Choix final RM ou DM pour la bande haute, et EDF réel via `SCHED_DEADLINE` | M5 |
| Variables exactes du modèle et seuil de décision du risque | M2 |

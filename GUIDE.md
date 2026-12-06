# Guide de compréhension du projet AI Smart Airport

Ce guide sert à comprendre le projet de bout en bout, en vue de la soutenance. Il se lit dans
l'ordre :

1. **Vue globale** : ce que fait le système et comment un événement le traverse.
2. **Une partie par morceau du système** : à chaque fois, *ce qu'il faut savoir du cours*,
   *comment le projet l'applique* et *les fichiers responsables*.
3. **Antisèche** : les chiffres et phrases à retenir.

Le rapport (`rapport/rapport.pdf`) donne les mesures détaillées ; ce guide donne les idées.

---

## 1. Vue globale

### 1.1 Le problème

Un aéroport simulé reçoit des événements :

- un vol est **en retard** (TU701 : +20 min) ;
- une **porte tombe en panne** (G12) ;
- la **file de sécurité** s'allonge (120 personnes).

Le système doit décider, **dans un délai garanti** :

- quelle porte donner au vol (une seule porte par vol, jamais deux vols sur une porte) ;
- dans quel ordre prendre en charge les **passagers en correspondance**, pour qu'ils ne ratent
  pas leur vol suivant (chemin, bus, notification).

Une **IA** estime le risque qu'un groupe rate sa correspondance. Ce risque **conseille** la
décision, mais le système ne l'attend jamais plus de 200 ms : sans réponse, il applique une
règle simple (le *repli*). C'est l'idée centrale du projet :

> **Les deadlines sont tenues par le code temps réel (C/POSIX). L'IA améliore l'ordre, elle
> ne peut jamais faire manquer une deadline.**

### 1.2 Les nœuds

| Nœud | Rôle | Langage | Dossier |
|---|---|---|---|
| **Simulateur** | Rejoue un scénario (JSON) et envoie les événements | Python | `sim/` |
| **A** (Edge) | Reçoit les événements, tient la table des vols et **possède les portes** | C/POSIX | `node_a_edge/` |
| **B** (IA) | Calcule le risque de correspondance manquée | Python + scikit-learn | `node_b_ai/` |
| **C** (Décision) | Décide : demande une porte à A, le risque à B, confie le groupe à D | C/POSIX | `node_c_decision/` |
| **D** (Passagers) | Files de sécurité, chemin des groupes, bus, notification | C/POSIX | `node_d_passagers/` |
| **Cloud simulé** | Génère les données et entraîne le modèle, hors ligne | Python | `cloud/` |

A, C et D forment **un seul programme** : `build/airport`. On peut le lancer en un processus
(`--role all`) ou en trois processus reliés par TCP (`--role a`, `c`, `d`). Le code des tâches
est le même dans les deux cas.

Figure : `rapport/figures/architecture.png`.

### 1.3 Le trajet d'un événement (scénario TU701)

```
Simulateur ──FLIGHT_DELAY──► A/T0 acquisition ──EVENT──► C/T8 décision
                                                          │  ├─GATE_REQ──► A/T4 réserve une porte ──GATE_ACK──► C
                                                          │  ├─PREDICT_REQ──► B/T3 inférence ──RISK──► C  (≤ 200 ms, sinon repli)
                                                          │  └─GROUP_REQ (priorité = 30 + 19 × risque)──► D
                                                          ▼
                                                     DECISION au journal
D/T6 : plus court chemin, attente bornée d'un bus ──► D/T7 : notification du groupe

Simulateur ──GATE_DOWN G12──► A/T0 ──► A/T5 alerte : G12 hors service, TU701 perd sa porte
                                          └─EVENT "porte_hs"──► C/T8 ──► nouvelle porte (T4), etc.
```

Tous les messages ont le **même format** : une ligne JSON sur TCP (voir partie 2).

### 1.4 Les tâches

Toutes les tâches tournent en **SCHED_FIFO** sur **un seul cœur** (le cœur 0). Les priorités
de la bande haute sont fixées par **Deadline Monotonic** : plus la deadline est courte, plus
la priorité est haute.

| Tâche | Nœud | Rôle | Type | P ou Tmin | D | Priorité |
|---|---|---|---|---|---|---|
| T0 | A | Acquisition des événements | sporadique | 20 ms | 20 ms | 85 |
| T5 | A | Alerte porte hors service | sporadique | 200 ms | 50 ms | 80 |
| T1 | A | Surveillance des vols | périodique | 100 ms | 100 ms | 75 |
| T4 (×3) | A | Allocation des portes (pool de 3 threads) | sporadique | 100 ms | 100 ms | 74 |
| T8 | C | Décision (attente de l'IA comprise) | sporadique | 100 ms | 250 ms | 70 |
| T2 | D | Files de sécurité, libération des bus | périodique | 500 ms | 500 ms | 55 |
| T6 (×4) | D | Chemin du groupe | sporadique | 100 ms | 300 ms | bande IA 30–49 |
| T7 | D | Notification du groupe | sporadique | 100 ms | 500 ms | bande IA 30–49 |
| T3 | B | Inférence (Python, pas temps réel) | — | — | conseil | — |
| T9 | tous | Vidage du journal | périodique | 1000 ms | 1000 ms | 10 |

Les priorités sont fixées dans les appels `tache_init(...)` de `node_a_edge/tasks.c`,
`node_c_decision/decision.c`, `node_d_passagers/passagers.c` et `node_a_edge/main.c` (T9).
L'en-tête de `node_a_edge/main.c` récapitule tout l'ordonnancement.

### 1.5 Les deux horloges

À ne jamais confondre (`common/horloge.h`) :

- **Horloge du scénario** : l'heure de l'aéroport (« 10:05:00 »), accélérée (1 min de scénario
  = 1 s réelle). Elle date les vols et alimente l'IA. **Jamais de deadline dessus.**
- **CLOCK_MONOTONIC** : l'horloge du système, en nanosecondes. Elle sert aux périodes,
  deadlines et mesures. Jamais `CLOCK_REALTIME`, qu'un réglage d'heure peut faire sauter.

### 1.6 Organisation du dépôt

| Dossier | Contenu |
|---|---|
| `common/` | Briques partagées : messages, tâches, outils temps réel, files, journal, réseau, graphe |
| `node_a_edge/` | Nœud A, `main.c` du programme `airport`, routage, banc d'ordonnancement `sched.c` |
| `node_b_ai/` | Serveur d'inférence de l'IA |
| `node_c_decision/` | Nœud C |
| `node_d_passagers/` | Nœud D |
| `cloud/` | Génération des données, entraînement, modèle `model.joblib` |
| `sim/` | Injecteur de scénarios, générateur de charge |
| `scenarios/` | Scénarios JSON et données de l'aéroport (vols, portes, zones, graphe) |
| `tests/` | Tests et bancs d'essai en C |
| `scripts/` | Une commande par milestone (`run_m1.sh` … `run_m8.sh`, `run_all.sh`, `validation.sh`) |
| `tools/` | Analyse et rapports (simulateur d'ordonnancement, chronologie, rapports M5–M8, PDF) |
| `results/` | Mesures produites par les scripts |
| `rapport/` | Rapport par chapitre (`00` à `09`), assemblé en HTML et PDF |

Chaque milestone a sa commande (`make m1` … `sudo make m8`, `sudo make fin`). Les commandes
temps réel demandent `sudo` (SCHED_FIFO exige les droits root).

---

## 2. Le format des messages et la communication

**Ce qu'il faut savoir du cours**

- Communication entre tâches et entre machines par **messages** ; un format commun fixé tôt.
- **Horodatage** des messages pour mesurer les temps de transit et de réponse.
- En temps réel, **pas d'allocation dynamique** dans les tâches critiques : tailles fixes.

**Comment le projet l'applique**

- Un message = une ligne JSON terminée par `\n`, avec `id`, `type`, `origine`, `destination`,
  `t_scenario` (heure de l'aéroport), `t_mono_ns` (CLOCK_MONOTONIC à l'envoi) et un `payload`
  à un seul niveau.
- 13 types : entrées (`FLIGHT_DELAY`, `GATE_DOWN`, `GATE_RELEASE`, `QUEUE_LEVEL`), échanges
  internes (`EVENT`, `PREDICT_REQ`, `RISK`, `GATE_REQ`, `GATE_ACK`, `GROUP_REQ`), sortie
  (`DECISION`), et mesure réseau (`PING`, `PONG`).
- Le message C (`msg_t`) a des tableaux de taille fixe : utilisable dans une tâche temps réel.
- Le **routage** choisit le destinataire selon le type. Il remet le message directement à la
  file de la tâche si le nœud est dans le même processus, ou à la liaison TCP sinon.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `common/protocole.h`, `common/protocole.c` | Format, écriture et lecture JSON (sans bibliothèque) |
| `node_b_ai/protocole.py` | Le même format côté Python |
| `node_a_edge/routage.h`, `routage.c` | Qui reçoit quel type de message ; local ou distant |
| `common/net.h`, `net.c` | Sockets TCP, lecture ligne par ligne (lectures partielles) |
| `tests/test_protocole.c` | Tests du format (`make test`) |
| `rapport/01-cadrage.md` | Chapitre 1 du rapport : scénario, tâches, format |

---

## 3. Threads POSIX et tâches temps réel (nœuds A, C, D)

**Ce qu'il faut savoir du cours**

- **Tâche périodique** (période P) et **tâche sporadique** (intervalle minimal Tmin entre deux
  activations), deadline relative D, temps d'exécution C, temps de réponse R.
- `pthread_create` avec attributs : politique **SCHED_FIFO**, priorité fixe (1 à 99),
  `PTHREAD_EXPLICIT_SCHED`.
- **Attente absolue** : `clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, ...)`. Une période
  calculée en date absolue (`t_k+1 = t_k + P`) ne dérive pas.
- **Affinité CPU** (`pthread_attr_setaffinity_np`) et verrouillage mémoire (`mlockall`) pour
  éviter les défauts de page.
- Mesure du temps CPU d'un thread : `CLOCK_THREAD_CPUTIME_ID`.

**Comment le projet l'applique**

- Chaque tâche a un **descripteur** (`tache_t`) : nom, type, priorité, C estimé, P ou Tmin, D,
  et ses mesures (activations, C max, R max, dépassements).
- **Périodique** (`tache_boucle_periodique`) : réveil à `depart + k × P` en date absolue.
- **Sporadique** : la tâche dort sur une **file** (sémaphore) ; `tache_liberation()` impose
  Tmin (un événement arrivé trop tôt est libéré à `dernière + Tmin`). La tâche respecte ainsi
  le modèle utilisé dans l'analyse.
- À la fin de chaque job, `tache_job_fin()` mesure C (temps CPU) et R (fin − libération) ; si
  R > D, le dépassement est compté et écrit au journal.
- **Pools de threads** pour les tâches qui peuvent avoir plusieurs jobs en parallèle (T4 ×3,
  T6 ×4) : ils partagent un descripteur et une file.
- **Journal non bloquant** : une tâche critique n'écrit jamais sur disque. Elle écrit dans un
  tampon circulaire en mémoire, que T9 (priorité 10) vide. Mesure du M1 : une écriture sur
  `/mnt/c` retardait le message suivant de 2,5 à 3,8 ms.
- Sans droits root, le programme bascule en SCHED_OTHER et le signale.

**Les tâches du nœud A (`node_a_edge/tasks.c`)**

- **T0** (`t0_acquisition`) : écoute le simulateur sur TCP (port 5000), horodate chaque ligne
  à l'arrivée, valide le message et le distribue : retard → table des vols puis `EVENT` à C ;
  panne → file de T5 ; libération de porte → moniteur ; file de sécurité → D.
- **T5** (`t5_alerte`) : met la porte hors service ; si un vol l'occupait, il la perd et C est
  prévenu (`EVENT` « porte_hs »).
- **T1** (`vols_surveiller`, dans `vols.c`) : toutes les 100 ms, met à jour le statut des vols
  et alerte si un vol au sol n'a pas de porte.
- **T4** (`t4_allocation`) : réserve une porte pour un vol (via le moniteur) et répond
  `GATE_ACK`.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `common/rt.h`, `rt.c` | SCHED_FIFO, épinglage CPU, `clock_nanosleep` absolu, mutex PI, temps CPU |
| `common/tache.h`, `tache.c` | Descripteur de tâche, périodique / sporadique, mesures C et R |
| `common/file.h`, `file.c` | File bornée qui réveille une tâche sporadique |
| `common/journal.h`, `journal.c` | Journal en mémoire vidé par T9 |
| `common/horloge.h`, `horloge.c` | Les deux horloges |
| `node_a_edge/main.c` | Programme `airport` : options, création des nœuds, T9, bilan |
| `node_a_edge/tasks.c` | T0, T1, T4, T5 |
| `node_a_edge/vols.h`, `vols.c` | Table des vols (seul propriétaire : A) |
| `tests/rt_check.c` | Vérifie que SCHED_FIFO, l'épinglage et le réveil fonctionnent |
| `scripts/run_m3.sh`, `sudo make m3` | Milestone M3 |
| `rapport/03-threads-posix.md` | Chapitre 3 du rapport |

---

## 4. Synchronisation : sémaphores, mutex, moniteur

**Ce qu'il faut savoir du cours**

- **Section critique** et **condition de course** (lecture puis écriture non atomiques).
- **Sémaphore** compteur : `P` (`sem_wait`) et `V` (`sem_post`). Exclusion mutuelle,
  comptage de ressources.
- **Producteur / consommateur** avec tampon borné : `vides` (cases libres), `pleins` (cases
  occupées) et un mutex sur les indices.
- **Moniteur** : un objet dont les données ne sont accessibles qu'à travers des opérations
  exécutées en exclusion mutuelle.
- **Inversion de priorité** (exemple de Mars Pathfinder) et sa solution : **héritage de
  priorité** (`PTHREAD_PRIO_INHERIT`).
- **Interblocage** : on l'évite en ne prenant jamais deux verrous à la fois, ou toujours dans
  le même ordre.
- **Attente bornée** : `sem_timedwait` / `sem_clockwait` (on n'attend jamais indéfiniment).

**Comment le projet l'applique**

1. **Moniteur des portes** (nœud A, seul propriétaire des portes) :
   - un **sémaphore compteur** `libres` : un thread qui passe P est sûr qu'une porte l'attend ;
     s'il n'y en a pas, un vol prioritaire attend au plus 60 ms ;
   - un **mutex à héritage de priorité** : « choisir une porte libre » et « la marquer
     réservée » forment **une seule** section critique ;
   - une **dette** gère le cas où une porte tombe en panne alors qu'un thread a déjà passé P.
     Invariant contrôlé par `gates_verifier()` : `S + E = L + dette`.
   - Démonstration : sans verrou (`--sans-verrou`), la course de l'énoncé donne
     **7 doubles réservations sur 1000** essais, **1000 sur 1000** si on espace lecture et
     écriture de 200 µs ; avec le moniteur, **0 sur 1000**.
2. **Files entre tâches** (`common/file.c`) : producteur / consommateur du cours. Le dépôt ne
   bloque jamais (`sem_trywait`) : une tâche critique n'attend pas qu'une autre libère de la
   place ; une file pleine perd l'événement et le compte.
3. **Table des vols** : mutex à héritage de priorité. Sans héritage, T1 (75) pourrait attendre
   T4 (74) préempté par une tâche de priorité intermédiaire.
4. **Pas d'interblocage** : le mutex des portes et celui des vols ne sont jamais tenus en même
   temps (T4 appelle l'un puis l'autre).
5. **Attente bornée dans C** : C attend la réponse de B ou de A sur un sémaphore avec
   `sem_clockwait(CLOCK_MONOTONIC, date absolue)`. C'est la variante de `sem_timedwait` qui
   prend l'horloge en paramètre, car `sem_timedwait` mesure sur CLOCK_REALTIME.
6. **Bus** (nœud D) : sémaphore compteur initialisé à 5 (`NB_BUS`). Jamais plus de 5 groupes
   transportés à la fois.
7. **Nœud B** (Python) : le même producteur / consommateur avec `threading.Semaphore`.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `node_a_edge/gates.h`, `gates.c` | Moniteur des portes (sémaphore + mutex PI + dette) |
| `common/file.h`, `file.c` | Producteur / consommateur |
| `common/rt.c` (`rt_mutex_init`) | Mutex à héritage de priorité |
| `node_a_edge/vols.c` | Table des vols protégée |
| `node_c_decision/decision.c` (`attente_attendre`) | Attente bornée avec `sem_clockwait` |
| `node_d_passagers/passagers.c` (`attendre_bus`) | Sémaphore des bus |
| `tests/test_gates.c` | 1000 essais de la course, avec et sans moniteur |
| `scenarios/portes_concurrentes.json` | Scénario de concurrence sur les portes |
| `scripts/run_m4.sh`, `sudo make m4` | Milestone M4 |
| `rapport/04-synchronisation.md` | Chapitre 4 du rapport |

---

## 5. Ordonnancement : RM, DM, EDF

**Ce qu'il faut savoir du cours**

- **Facteur d'utilisation** `U = Σ Ci / Ti`.
- **Rate Monotonic (RM)** : priorité fixe, plus la période est courte, plus la priorité est
  haute. Optimal parmi les priorités fixes quand D = T. Test suffisant de Liu et Layland :
  `U ≤ n(2^(1/n) − 1)`.
- **Deadline Monotonic (DM)** : priorité fixe selon la **deadline** relative. Optimal parmi
  les priorités fixes quand D ≤ T.
- **EDF** (Earliest Deadline First) : priorité dynamique, l'échéance absolue la plus proche
  d'abord. Ordonnançable si `U ≤ 1` quand D = T ; sinon test de la demande processeur
  `dbf(L) ≤ L`.
- **Analyse du temps de réponse** (priorités fixes), par itération :
  `R = C + B + Σ_{j plus prioritaires} ⌈(R + Jj) / Tj⌉ Cj`, puis on ajoute la gigue J. B est
  le **blocage** (sections critiques partagées avec des tâches moins prioritaires).
- **Instant critique** : toutes les tâches activées en même temps, pire cas pour les
  priorités fixes.
- **Effet domino** d'EDF en surcharge : toutes les tâches ratent leurs échéances.

**Comment le projet l'applique**

- Le système utilise **DM** : les deadlines des tâches sporadiques sont plus courtes que leur
  Tmin (T5 : D 50 ms pour Tmin 200 ms), donc RM ne convient pas.
- `tools/simulateur.py` fait l'**analyse** (U, Liu et Layland, temps de réponse avec J, B et
  l'auto-suspension S, test EDF) et une **simulation** à événements discrets.
- `build/sched` (`node_a_edge/sched.c`) exécute les **vraies** tâches sur le cœur 0 en RM, DM
  ou EDF et mesure les échéances manquées. EDF est réalisé par des priorités SCHED_FIFO
  dynamiques, reclassées à la fin de chaque job, car SCHED_DEADLINE ne peut pas être épinglé
  sur un cœur sans partition cpuset.
- Résultats : **DM tient jusqu'à U = 0,9** sur le jeu de tâches du nœud A ; **RM manque T5 dès
  U = 0,6** ; **EDF s'effondre au-delà de U = 1** (effet domino).
- Constats WSL : gigue de réveil jusqu'à 2–4 ms (prise en compte comme J dans l'analyse) ; un
  thread FIFO de priorité 1 garde le cœur éveillé (option `--eveil`).

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `tools/simulateur.py` | Analyse (U, Liu et Layland, temps de réponse, dbf) et simulation RM/DM/EDF |
| `node_a_edge/sched.c` | Banc réel : tâches synthétiques SCHED_FIFO en RM, DM, EDF |
| `scripts/run_m5.sh`, `sudo make m5` | Milestone M5 |
| `results/m5/m5.md` | Tableaux, temps de réponse analysés et mesurés |
| `rapport/05-ordonnancement.md` | Chapitre 5 du rapport |

---

## 6. L'IA : données, modèle, nœud B

**Ce qu'il faut savoir**

- **Apprentissage supervisé**, classification binaire : « le groupe rate-t-il sa
  correspondance ? ».
- Découpage **apprentissage / validation / test** ; le test n'est vu qu'une fois, à la fin.
- Métriques : **précision**, **rappel**, F1, **AUC**, matrice de confusion, et **score de
  Brier** (qualité des probabilités).
- **Seuil de décision** : ici, on privilégie le **rappel** (rater un groupe en danger coûte
  plus qu'une fausse alerte).
- Côté temps réel : un modèle Python n'est **pas temps réel** (GIL, pas de priorités) ; il ne
  peut être qu'un **conseil** avec un délai maximal et une **règle de repli** déterministe.

**Comment le projet l'applique**

- **Données** (`cloud/generate_data.py`) : 8 000 situations. Six variables visibles :
  `retard_min`, `correspondances`, `marge_min`, `distance_m`, `attente_securite_min`, `heure`.
  L'étiquette vient d'une simulation **causale avec des variables cachées** (temps de
  débarquement, vitesse de marche, incident…) et 3 % d'erreurs. Le modèle ne peut donc pas
  simplement réapprendre une formule.
- **Entraînement** (`cloud/train.py`) : régression logistique contre forêt aléatoire. La
  **forêt aléatoire** est retenue : la régression logistique donnait un risque de 0,63 pour
  TU701, mal calibré, d'où le choix sur le score de Brier et pas sur l'AUC seule. Seuil
  **0,30** : le plus haut seuil qui garde un rappel ≥ 90 % sur la validation.
- **Nœud B** (`node_b_ai/server.py`) : serveur TCP (port 5001). Un thread récepteur par
  connexion (producteur) dépose les requêtes dans un tampon borné ; un thread d'inférence T3
  (consommateur) répond `RISK` (risque, prioritaire si risque ≥ seuil). Tampon plein : réponse
  d'erreur immédiate, C passe au repli sans attendre.
- Options de test : `--muet` (reçoit sans répondre, scénario `ia_coupee`) et `--lent MS`.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `cloud/generate_data.py` | Génération des situations (`cloud/data/situations.csv`) |
| `cloud/train.py` | Entraînement, choix du modèle et du seuil, `cloud/model.joblib`, `results/ia.md` |
| `node_b_ai/server.py` | Serveur d'inférence (T3), producteur / consommateur |
| `node_b_ai/protocole.py` | Format des messages en Python |
| `node_b_ai/client_test.py` | Client de test du serveur |
| `make ia`, `make m2`, `scripts/run_m2.sh` | Milestone M2 |
| `rapport/02-donnees-ia.md` | Chapitre 2 du rapport |

---

## 7. La décision et le repli (nœud C)

**Ce qu'il faut savoir du cours**

- **Délai de garde** (*timeout*) et **mode dégradé** : un système temps réel doit rester
  correct quand un composant ne répond pas.
- Une deadline de bout en bout se décompose en délais bornés.

**Comment le projet l'applique** (`evaluer()` dans `node_c_decision/decision.c`)

Pour chaque événement sur un vol, T8 (D = 250 ms) :

1. **Porte** : si nécessaire, envoie `GATE_REQ` à A et attend `GATE_ACK` au plus 100 ms (et
   au plus jusqu'à 10 ms avant son échéance).
2. **Risque** : envoie `PREDICT_REQ` à B avec les 6 variables, attend `RISK` au plus 200 ms
   (et au plus jusqu'à 30 ms avant son échéance).
3. **Repli** si B ne répond pas, est injoignable ou renvoie une erreur : le groupe est
   prioritaire si *correspondances > 20 et marge < 40 min*. Règle déterministe, donc
   prouvable.
4. **Priorité du groupe** dans la bande IA : `30 + 19 × risque` (40 pour tous en ordre fixe ou
   en repli).
5. Envoie `GROUP_REQ` à D et écrit la `DECISION` (source : IA ou repli, temps de réponse).

Les réponses portent l'identifiant de la requête : une réponse arrivée après l'échéance est
ignorée et ne peut pas être prise pour celle de la requête suivante.

Mesure : IA coupée → décision à **201 ms**, **mêmes portes** qu'avec l'IA.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `node_c_decision/noeud_c.h` | Délais (`IA_DELAI_MS`, `PORTE_DELAI_MS`) et règle de repli |
| `node_c_decision/decision.c` | T8, attente bornée, connexion à B, bilan des décisions |
| `scenarios/ia_coupee.json` | B muet : le repli doit prendre le relais |

---

## 8. L'IA dans l'ordonnancement : les bandes de priorité (nœud D)

**Ce qu'il faut savoir du cours**

- Priorités fixes SCHED_FIFO ; **à priorité égale, FIFO** (premier arrivé, premier servi).
- Un sémaphore POSIX réveille le thread en attente **le plus prioritaire** (SCHED_FIFO).
- Changer la priorité d'un thread : `pthread_setschedprio`.
- L'**analyse d'ordonnancement** ne reste valable que si les priorités des tâches critiques ne
  changent pas.

**Comment le projet l'applique**

- **Trois bandes** (`common/bandes.h`) :
  - **haute** (50–99) : tâches critiques, priorités DM fixes. **L'IA n'y touche jamais**, donc
    l'analyse du M5 reste valable quoi que réponde l'IA ;
  - **IA** (30–49) : traitement des groupes (T6, T7, attente d'un bus). Priorité =
    `30 + 19 × risque`, bornée à la bande même pour une valeur aberrante ;
  - **basse** (1–29) : journal (T9), sonde réseau.
- Dans D, le thread qui traite un groupe **prend la priorité du groupe**
  (`rt_changer_priorite`). Deux effets :
  - processeur : le groupe le plus à risque calcule le premier ;
  - **bus** : les groupes en attente dorment sur le même sémaphore ; quand T2 rend un bus
    (`sem_post`), le noyau réveille le **plus prioritaire**, donc le plus à risque.
- T6 calcule le **plus court chemin** (Dijkstra) entre porte d'arrivée et porte de départ ;
  au-delà de 400 m, le groupe prend un bus.
- Résultat (scénario `trois_vols`, bus presque tous occupés) : **75 passagers sur 75**
  tiennent leur correspondance avec l'IA, **40 sur 75** en ordre fixe ; IA coupée ou lente :
  repli → ordre fixe, 40 sur 75. 0 deadline critique manquée.
- Constat honnête : l'ordre se joue sur la **ressource rare** (les bus), pas sur le CPU.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `common/bandes.h` | Les trois bandes, calcul et bornage de la priorité |
| `node_d_passagers/noeud_d.h`, `passagers.c` | T2, T6 (pool ×4), T7, bus, bilan des groupes |
| `common/graphe.h`, `graphe.c` | Graphe des portes, Dijkstra |
| `common/config.h`, `config.c` | Lecture des données statiques (vols, portes, zones, graphe) |
| `scenarios/aeroport/*.csv` | Données de l'aéroport |
| `tests/test_bande.c` | Vérifie que le sémaphore réveille par priorité, puis par ordre d'arrivée |
| `scenarios/trois_vols.json` | Scénario des bus rares |
| `scripts/run_m6.sh`, `tools/m6_rapport.py`, `sudo make m6` | Milestone M6 |
| `rapport/06-ordonnancement-ia.md` | Chapitre 6 du rapport |

---

## 9. Distribution : A, C, D en processus séparés (TCP)

**Ce qu'il faut savoir du cours**

- **Systèmes temps réel distribués** : les messages ont un temps de transit ; il faut le
  borner et le mesurer.
- Sockets TCP : connexion, flux d'octets (un `read` peut rendre une ligne partielle),
  **contrôle de flux**.
- **Tolérance aux pannes** : détection de la perte d'un nœud, reconnexion.
- Un thread qui reçoit les messages se comporte comme un **gestionnaire d'interruption** :
  travail très court, priorité haute.

**Comment le projet l'applique**

- Une connexion TCP par paire de nœuds, ouverte par la plus grande lettre (C → A ; D → A et
  D → C). Premier message : `PING` de présentation.
- **Jamais de réseau dans une tâche critique** : la tâche dépose le message dans une file
  sortante sans attendre ; un **thread d'envoi** (priorité 83) l'écrit sur la socket ; un
  **thread de réception** (84) découpe les lignes et remet le message à la file de la tâche.
- Sondes `PING`/`PONG` toutes les 100 ms : **aller-retour ≈ 0,1 ms**. Reconnexion toutes les
  200 ms après une coupure : D tué puis relancé se reconnecte.
- **Plafond de débit** en réception (seau à jetons, GCRA) : 2 000 messages/s par liaison,
  rafale de 50. Sans plafond, un flot de 40 000 messages/s faisait manquer **121 échéances**
  à T1. Au-delà du plafond, le tampon TCP se remplit et TCP freine l'émetteur : 0 perte. Le
  thread de réception devient une tâche sporadique de Tmin = 0,5 ms, que l'analyse sait
  prendre en compte.
- Tous les processus sont épinglés sur le même cœur : les priorités SCHED_FIFO se comparent
  entre processus comme entre threads.
- Résultat : **mêmes décisions** qu'en un processus.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `common/reseau.h`, `reseau.c` | Liaisons, threads d'envoi et de réception, sondes, plafond GCRA |
| `common/net.h`, `net.c` | Sockets, lecture ligne par ligne |
| `node_a_edge/routage.c` | Local ou distant, même code des tâches |
| `tests/banc_reseau.c` | Banc : aller-retour, débit, flot |
| `scripts/run_distrib.sh`, `tools/m7_rapport.py`, `sudo make m7` | Milestone M7 |
| `results/m7_sans_plafond.md` | La mesure qui a motivé le plafond |
| `rapport/07-distribution.md` | Chapitre 7 du rapport |

---

## 10. Simulateur, scénarios et intégration (M8)

**Ce qu'il faut savoir**

- **Temps de réponse de bout en bout** : de l'injection de l'événement à la décision.
- **Test en charge et en surcharge** : un système temps réel doit se dégrader proprement.
- L'injecteur utilise lui aussi des **dates absolues** (pas de dérive).

**Comment le projet l'applique**

- `sim/injecteur.py` rejoue un scénario JSON en temps accéléré (×60) et envoie chaque
  événement à A sur TCP, à la date absolue `départ + écart / accélération`.
- `sim/generer_charge.py` crée les scénarios de charge (`charge_x1`, `charge_x2`) sur un
  aéroport élargi à 12 vols (`scenarios/aeroport_charge/`).
- `tools/chronologie.py` fusionne les journaux de tous les nœuds sur CLOCK_MONOTONIC et
  reconstitue chaque chaîne injection → décision.
- **Découverte du M8** : au-delà de 50 événements/s (Tmin de T0 = 20 ms), les retards
  attendaient derrière des mesures de file : **812 ms** d'attente, **sans qu'aucune deadline
  ne soit manquée**. Correction : **tri à l'entrée de T0** (option `--entree tri`). T0 jette
  les mesures de file remplacées par une plus récente, puis sert les portes, puis les retards,
  puis les files. Résultat : **177 ms** à 189 événements/s, 0 hors budget.
- Budgets : 400 ms pour un retard ou une panne de porte, 750 ms pour une décision liée à la
  file. Mesuré : **7 ms en médiane, 40 ms au pire**.

**Fichiers responsables**

| Fichier | Rôle |
|---|---|
| `sim/injecteur.py` | Rejoue un scénario |
| `sim/generer_charge.py` | Scénarios de charge |
| `scenarios/*.json` | `tu701`, `demo_prof`, `ia_coupee`, `trois_vols`, `charge_x1/x2`… |
| `node_a_edge/tasks.c` (`entree_choisir`) | Tri à l'entrée de T0 |
| `scripts/run_all.sh`, `sudo make demo` | Lance tout (B, airport, injecteur) et produit la chronologie |
| `ui/`, `sudo make ui` | Interface web de la démonstration (voir ci-dessous) |
| `tools/chronologie.py` | Chronologie de bout en bout |
| `tools/questions_jury.py` | Réponses chiffrées aux questions du jury (`questions.md`) |
| `scripts/run_m8.sh`, `tools/m8_rapport.py`, `sudo make m8` | Milestone M8 |
| `rapport/08-integration.md` | Chapitre 8 du rapport |

---

### L'interface de démonstration

L'interface lance la démo, affiche les journaux en direct, puis rejoue l'exécution étape par
étape. Chaque étape vient avec son explication, le temps mesuré et la notion du cours.

**Lancer**

1. Sous WSL, dans le dossier du projet : `sudo make ui`. Laisser ce terminal ouvert.
2. Ouvrir http://localhost:8080.
3. Choisir un scénario, cocher si besoin **IA coupée** ou **Un seul processus**, puis cliquer
   **Lancer la démo**. Compter environ 15 s, ou 45 s pour `trois_vols`.
4. Arrêter avec Ctrl+C dans le terminal.

À l'ouverture, la page charge déjà la dernière exécution du scénario choisi : on peut présenter
sans relancer. Le menu **Rejouer une exécution enregistrée** donne accès à toutes les exécutions
de `results/`.

**Ce que montre l'écran**

| Zone | Ce qu'on y lit |
|---|---|
| Barre du haut | Scénario, ordonnancement (SCHED_FIFO ou SCHED_OTHER), nombre de processus, IA active ou coupée, bilan (décisions dans le budget, deadlines manquées) et **heure de l'aéroport** à l'étape affichée |
| Plan des portes | Les portes (plaque bleu nuit avec le nom), la sécurité S1 avec sa file, le carrefour H. Couleur du cadre : vert libre, bleu réservée, hachures rouges hors service, pointillés porte de départ. **Le trait jaune est le chemin d'un groupe** ; celui de l'étape courante ressort, les autres sont estompés. **Un cadre jaune entoure l'élément que l'étape modifie**, avec la tâche qui l'a modifié (par exemple « T4 (nœud A) » sur G15) |
| Étape | Le cœur de la présentation : nœud et tâche concernés, titre, explication avec les chiffres mesurés, encadré **Notion du cours** |
| Les nœuds en temps réel | Un chronogramme placé sous le plan. Une ligne par nœud : à gauche ses tâches par priorité décroissante, avec leur deadline D (cadre plein) ou leur période P (cadre pointillé), et l'état de ses ressources (portes libres pour A, bus libres pour D). La tâche de l'étape est surlignée en jaune. À droite, une colonne par étape : la tâche qui s'exécute, les messages qu'elle envoie (EVENT, GATE_REQ, PREDICT_REQ, RISK, GROUP_REQ) et, en haut, le temps réel écoulé depuis l'étape précédente. Pour une décision, la boîte de T8 donne son temps de réponse face à D = 250 ms, et celle de B l'attente de l'IA face aux 200 ms. Sans réponse de l'IA, une flèche rouge barrée. L'étiquette jaune nomme ce que la tâche change sur le plan. Cliquer une tâche pour aller à son étape. Au bilan, le pire temps de réponse de chaque tâche face à sa deadline |
| Vols et correspondances | Retard, porte actuelle, correspondance, marge, risque de l'IA (barre magenta, trait au seuil 0,30), priorité dans la bande 30–49, transport du groupe |
| Décisions | Pour chaque décision : vol, porte, risque, délai de l'événement à la décision face à son budget (400 ms ou 750 ms), tenu ou non |
| Onglets du bas | Chronologie complète (cliquer une ligne pour aller à l'étape), tâches avec R max face à D, groupes de passagers, console |

Les couleurs suivent les nœuds partout : **A bleu**, **B (IA) magenta**, **C orange**,
**D vert d'eau**, simulateur gris. Le **jaune** marque ce qui est courant : étape, tâche et colonne
du chronogramme, élément modifié sur le plan, ligne de la chronologie, chemin.

**Naviguer dans le rejeu**

| Commande | Effet |
|---|---|
| ◀ ▶ ou flèches ← → | Étape précédente ou suivante |
| Lecture ou barre d'espace | Défilement automatique (vitesse lente, normale, rapide) |
| ⏮ ⏭ ou touches Début, Fin | Démarrage ou bilan |
| Frise sous les boutons | Une case par étape, colorée selon le nœud : cliquer pour y aller |
| Boîte d'une tâche dans le chronogramme | Aller à l'étape de cette tâche |

**Sans WSL** : ouvrir `ui/demo.html` (double-clic). C'est le rejeu d'une démo enregistrée, sans
serveur et sans Internet. Pour la refaire à partir d'une autre exécution :
`python3 ui/serveur.py --exporter results/fin/demo_1 --sortie ui/demo.html`.

**En cas de problème**

| Symptôme | Cause et solution |
|---|---|
| « Address already in use » | Un serveur tourne déjà : ouvrir directement la page, ou `sudo pkill -f ui/serveur.py` puis relancer |
| « Serveur injoignable » dans la page | Le serveur n'est pas lancé (étape 1) |
| Badge « SCHED_OTHER » | Lancé sans `sudo` : la démo marche, mais sans temps réel |
| « La démo n'a pas pu démarrer », suivi de « une demonstration est deja en cours » | Une autre démo tourne : attendre sa fin |

**Les fichiers**

| Fichier | Rôle |
|---|---|
| `ui/serveur.py` | Serveur local (bibliothèque standard) : lance `run_all.sh`, diffuse les journaux en direct (en ignorant ceux de l'exécution précédente), relit une exécution en JSON, export autonome |
| `ui/app.js` | Rejeu : transforme chaque ligne de journal en étape (explication, notion, messages, effet sur les portes et les groupes), dessine le plan, les messages et la frise |
| `ui/index.html`, `ui/style.css` | Page et style : signalétique d'aéroport (bleu nuit, jaune balisage), police Bahnschrift livrée avec Windows, donc aucune ressource Internet |
| `ui/demo.html` | Page autonome générée (données et code inclus) |

## 11. Validation et livrables

| Commande | Ce qu'elle fait |
|---|---|
| `sudo make fin` | Compile, lance les tests, 3 démonstrations, écrit `results/fin.md` |
| `sudo make fin-complet` | Relance en plus M1 à M8 sur une copie (≈ 19 min) |
| `make rapport` | Assemble `rapport/*.md` en `rapport/rapport.html` et `rapport.pdf` |
| `make archive` | Crée `dist/smart-airport-AAAAMMJJ.zip` |

Fichiers : `scripts/validation.sh`, `tools/fin_rapport.py`, `tools/assembler_rapport.py`,
`tools/figure_architecture.py`, `scripts/archiver.sh`, `rapport/09-validation.md`.

---

## 12. Antisèche pour la soutenance

**Les phrases à savoir dire**

- « L'IA conseille, elle ne décide jamais seule : C l'attend au plus 200 ms, puis applique une
  règle déterministe. »
- « L'IA ne réordonne que la bande 30–49. Les tâches critiques gardent leurs priorités DM
  fixes : l'analyse d'ordonnancement reste valable quoi que réponde l'IA. »
- « A est le seul propriétaire des portes. Réserver une porte est une seule section critique,
  dans un moniteur : sémaphore des portes libres et mutex à héritage de priorité. »
- « Les tâches critiques ne font ni entrée-sortie, ni réseau : journal en mémoire et files non
  bloquantes. »
- « On a choisi DM et pas RM, parce que les deadlines sont plus courtes que les intervalles
  minimaux. »

**Les chiffres**

| Question | Réponse |
|---|---|
| Temps de décision (retard, porte) | 7 ms en médiane, 40 ms au pire, budget 400 ms |
| IA coupée | Décision à 201 ms, mêmes portes |
| Double réservation de porte | 7/1000 sans verrou (1000/1000 avec pause de 200 µs), 0/1000 avec moniteur |
| RM / DM / EDF | DM tient jusqu'à U = 0,9 ; RM manque T5 dès U = 0,6 ; EDF s'effondre au-delà de U = 1 |
| Apport de l'IA | 75/75 passagers sauvés contre 40/75 en ordre fixe (bus rares) |
| Distribution | Aller-retour 0,1 ms, reprise après la perte d'un nœud |
| Surcharge | 812 ms en fifo, 177 ms avec le tri à l'entrée de T0 |
| Deadlines manquées | 0 dans tous les scénarios du système |

**Questions probables et où regarder**

| Question | Où trouver la réponse |
|---|---|
| Quel est le chemin critique d'une panne de porte ? | Partie 1.3 ; `questions.md` d'une démo (`results/fin/demo_1/`) |
| Pourquoi ces priorités ? | Parties 1.4 et 5 ; `node_a_edge/main.c` (en-tête) |
| Comment évitez-vous l'inversion de priorité ? | Partie 4 ; `common/rt.c` (`rt_mutex_init`) |
| Que se passe-t-il si l'IA tombe ? | Partie 7 ; `scenarios/ia_coupee.json` |
| Comment l'IA change-t-elle l'ordre ? | Partie 8 ; `common/bandes.h`, `node_d_passagers/passagers.c` |
| Et si un nœud tombe ? | Partie 9 ; `common/reseau.c` |
| Que se passe-t-il en surcharge ? | Partie 10 ; `results/m8.md` |
| Pouvez-vous nous le montrer ? | Partie 10, « L'interface de démonstration » : `sudo make ui`, ou `ui/demo.html` sans WSL |

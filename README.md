# AI Smart Airport — projet Systèmes Temps Réel

INSAT, classe RT4/2, cours d'Olfa Mosbahi. Réalisé par Sadok Amin Ben Yahia, Mohamed Yassine
Turki, Mariem Kammoun et Omar Babbou.

Système temps réel qui assiste la gestion d'un aéroport simulé : il reçoit des événements
(vol retardé, porte hors service, file de sécurité saturée), prédit le risque de
correspondance manquée avec un modèle d'IA, protège les ressources partagées et prend
une décision dans des délais garantis.

- Architecture : https://claude.ai/artifact/JUTUKKfuPRCq71BQ14d23s
- Plan de réalisation : https://claude.ai/artifact/Pug8BPQGtzcwZKJJsX4VRE

## Démarrage rapide

Sous WSL Ubuntu 22.04, après l'installation décrite plus bas (« Environnement ») :

```bash
make                       # compile build/airport et les bancs d'essai
sudo make demo             # la démonstration demo_prof : retard 25 min, G12 HS, file 150
sudo make fin              # validation : compilation depuis zéro, tests, démo répétée 3 fois
make rapport               # rapport/rapport.html et rapport/rapport.pdf
make archive               # dist/smart-airport-AAAAMMJJ.zip : le livrable
```

La démonstration affiche la chronologie fusionnée des quatre processus, le temps de chaque
événement à sa décision, et écrit `results/run/demo_prof/questions.md` : les réponses aux
questions du jury, chiffrées sur cette exécution.

### Interface de démonstration

```bash
sudo make ui               # puis ouvrir http://localhost:8080 dans le navigateur (Windows ou Linux)
```

La page lance la démo (scénario au choix, IA coupée, un ou trois processus), montre les
journaux en direct, puis rejoue l'exécution étape par étape : plan de l'aéroport (portes,
sécurité, chemin des groupes), messages entre les nœuds, vols et risques, décisions face à
leur budget, tâches face à leur deadline, et à chaque étape la notion du cours qui l'explique.
Elle rejoue aussi une exécution passée (`results/run/`, `results/fin/demo_*`, `results/m8/`).

Sans serveur (soutenance hors ligne) : `python3 ui/serveur.py --exporter results/fin/demo_1
--sortie ui/demo.html` écrit une page autonome de cette exécution.

**Rapport** : [rapport/rapport.pdf](rapport/rapport.pdf), ou les chapitres un par un dans
`rapport/` (00-introduction à 09-validation).

## Organisation

| Dossier | Contenu | Langage |
|---|---|---|
| `common/` | protocole des messages, outils temps réel, journal, réseau | C |
| `node_a_edge/` | nœud A : vols, portes, acquisition, ordonnancement | C |
| `node_c_decision/` | nœud C : décision, délai maximal sur l'IA, repli | C |
| `node_d_passagers/` | nœud D : files, chemin passager, bus, notification | C |
| `node_b_ai/` | nœud B : serveur d'inférence | Python |
| `cloud/` | génération des données, entraînement | Python |
| `sim/` | injecteur de scénarios | Python |
| `tools/` | simulateur RM/DM/EDF, chronologie, rapports, questions du jury | Python |
| `ui/` | interface web de la démonstration (`sudo make ui`) | Python, HTML/JS |
| `tests/` | tests et programmes de vérification | C |
| `scenarios/` | scénarios JSON (TU701, démonstration, charge) | JSON |
| `results/` | mesures et figures | — |
| `rapport/` | rapport, un chapitre par étape, assemblé en HTML et PDF | Markdown |

Les nœuds A, C et D forment un seul programme `airport`, lancé avec `--role all`
(un seul processus) ou `--role a|c|d` (réparti).

## Environnement (étape E0)

Tout se compile et s'exécute sous **WSL Ubuntu 22.04**. Les sources sont dans le
dossier Windows du projet, accessible depuis WSL par `/mnt/c/...`.

```bash
# 1. Outils (une seule fois)
sudo apt update
sudo apt install -y build-essential python3-venv python3-pip

# 2. Environnement Python (une seule fois)
python3 -m venv ~/.venvs/smart-airport
source ~/.venvs/smart-airport/bin/activate
pip install -r requirements.txt

# 3. Vérification du temps réel
make
sudo ./build/rt_check
```

`rt_check` vérifie le verrouillage mémoire, mesure la gigue d'une tâche périodique
de 1 ms (normale, puis SCHED_FIFO épinglée sur un cœur : CPU 0 par défaut, autre cœur
avec `-c N`) et teste si SCHED_DEADLINE est accepté (EDF réel au M5). Les tâches temps
réel exigent les droits root. Résultats obtenus : [results/e0.md](results/e0.md).

L'environnement Python est créé dans le système de fichiers Linux (`~/.venvs`),
plus rapide que `/mnt/c`.

## Étape M1 : TU701 de bout en bout

```bash
make test       # tests du format des messages
make m1         # lance airport, rejoue scenarios/tu701.json, affiche la trace
```

`airport` reçoit les événements sur le port 5000 et les affiche avec l'heure du scénario,
l'instant de réception sur `CLOCK_MONOTONIC` et le temps de transit. L'injecteur
(`sim/injecteur.py`, sans dépendance) rejoue un scénario à ×60 (1 min = 1 s) ;
`--a-blanc` affiche les messages sans les envoyer, `--acceleration N` change la vitesse.

Dossier de cadrage : [rapport/01-cadrage.md](rapport/01-cadrage.md).

## Étape M2 : modèle d'IA et nœud B

```bash
make ia         # 8 000 situations simulées, entraînement, results/ia.md, cloud/model.joblib
make m2         # lance le nœud B (port 5001) et envoie PREDICT_REQ pour TU701
```

Le nœud B (`node_b_ai/server.py`) répond `RISK` avec le risque, la décision, le temps
d'inférence et l'attente dans sa file. Explications : [rapport/02-donnees-ia.md](rapport/02-donnees-ia.md).

## Étape M3 : threads POSIX temps réel

```bash
sudo make m3    # TU701 avec le nœud B, puis ia_coupee (B muet) ; SCHED_FIFO sur le CPU 0
```

`airport --role all` exécute A, C et D dans un processus, avec des threads SCHED_FIFO à
priorités fixes (Deadline Monotonic), et mesure le C et le R de chaque tâche. Données
statiques : [scenarios/aeroport](scenarios/aeroport). Résultats :
`results/m3_tu701.md`, `results/m3_ia_coupee.md`. Explications :
[rapport/03-threads-posix.md](rapport/03-threads-posix.md).

## Étape M4 : sémaphores et moniteur

```bash
sudo make m4    # banc d'essai des portes et des bus, puis portes_concurrentes avec et sans moniteur
```

`tests/test_gates.c` lance 1 000 fois la course de l'énoncé (TU701 et TU702 veulent G15 au
même instant) : sans verrou, des doubles attributions ; avec le moniteur de
`node_a_edge/gates.c`, aucune. Il vérifie aussi l'attente bornée sur le sémaphore des portes
libres, un stress avec pannes et le sémaphore des 5 bus. `airport --sans-verrou 200` retire
le moniteur pour la démonstration. Résultats : `results/m4.md`. Explications :
[rapport/04-synchronisation.md](rapport/04-synchronisation.md).

## Étape M5 : ordonnancement RM, DM et EDF

```bash
sudo make m5    # auto-test du simulateur, exécutions réelles sur le CPU 0, rapport et chronogrammes
```

`tools/simulateur.py` analyse (U, Liu et Layland, temps de réponse, demande processeur) et
simule RM, DM et EDF sur un processeur. Il retrouve R = 5, 15, 40 ms pour l'exemple de
l'énoncé. `build/sched` exécute les mêmes jeux de tâches pour de vrai, threads SCHED_FIFO
épinglés sur un cœur, EDF par priorités dynamiques. Résultats : `results/m5/m5.md` et
`results/m5/*.png`. Explications : [rapport/05-ordonnancement.md](rapport/05-ordonnancement.md).

## Étape M6 : ordonnancement guidé par l'IA

```bash
sudo make m6    # ordre de réveil sur un sémaphore, puis trois_vols en 5 passes (environ 3 min)
```

Trois bandes de priorités SCHED_FIFO (`common/bandes.h`) : haute (T0 à T8, T2, priorités DM
fixes), IA (T6, T7, de 30 à 49) et basse (T9). L'IA ne fixe que la priorité d'un groupe dans
la bande IA (30 + 19 × risque). Quand un bus se libère, le noyau réveille le groupe en
attente le plus prioritaire. Sur le scénario `trois_vols` :

| Passe | Correspondances tenues | Deadlines critiques manquées |
|---|---|---|
| Ordre fixe | 40 / 75 | 0 |
| Ordre guidé par l'IA | 75 / 75 | 0 |
| IA coupée | 40 / 75 | 0 |
| IA lente | 40 / 75 | 0 |

Quand l'IA est coupée ou trop lente, le risque est inconnu et la bande retombe sur l'ordre
fixe. Options d'`airport` : `--bande fixe|ia`, `--bus-occupes 10:50,11:00`. Option du
nœud B : `--lent MS`. Résultats : `results/m6.md`. Explications :
[rapport/06-ordonnancement-ia.md](rapport/06-ordonnancement-ia.md).

## Étape M7 : distribution sur TCP

```bash
sudo make m7    # A, C, D en 3 processus, banc de débit, panne de D (environ 5 min)
```

A, C et D tournent en trois processus (`airport --role a|c|d`), reliés par TCP : une ligne
JSON par message, `TCP_NODELAY`, reconnexion toutes les 200 ms (`common/net.c`,
`common/reseau.c`). A reste le seul propriétaire des portes (`GATE_REQ` → `GATE_ACK`). Les
tâches ne touchent jamais une socket : elles déposent dans une file, des threads d'envoi et
de réception font le reste. TU701 réparti donne les mêmes décisions qu'en un seul processus.
`trois_vols` réparti tient toujours 75 / 75 passagers.

| Mesure | Résultat |
|---|---|
| Aller-retour des sondes entre nœuds | environ 0,1 ms en médiane, 0,3 ms au 99e centile |
| Banc de 10 à 2 000 msg/s | aller-retour sous 0,15 ms en médiane, 0 perte |
| Au-delà de 2 000 msg/s | plafond de réception : TCP freine, la latence monte, 0 perte |
| D tué puis relancé | reconnecté à A et C, mêmes décisions ensuite |
| Deadlines manquées | 0 |

Le plafond de réception (2 000 msg/s par liaison, GCRA) vient d'un essai sans limite :
à 40 000 msg/s, T1 avait manqué 121 échéances (`results/m7_sans_plafond.md`). Résultats :
`results/m7.md`, `results/m7/latence.png`. Explications :
[rapport/07-distribution.md](rapport/07-distribution.md).

## Étape M8 : intégration complète et charge

```bash
sudo make demo                  # démonstration demo_prof d'une commande, chronologie affichée
sudo make demo SC=tu701         # un autre scénario
sudo make m8                    # tous les scénarios, répétés, puis la surcharge (environ 8 min)
```

`scripts/run_all.sh` lance B, puis D, C et A dans le désordre (ils se retrouvent seuls),
l'injecteur, puis `tools/chronologie.py`, qui fusionne les journaux sur `CLOCK_MONOTONIC`
et affiche le temps événement → décision. Options : `--un-processus`, `--ia-coupee`,
`--acceleration X`, `--entree fifo|tri`.

Scénarios : `tu701`, `demo_prof` (retard 25 min, G12 HS, file 150), `ia_coupee`,
`charge_x1` et `charge_x2` (aéroport élargi à 12 vols, `sim/generer_charge.py`).

| Mesure (30 exécutions) | Résultat |
|---|---|
| Retard, porte HS : injection → décision | médiane 7 ms, max 40 ms (IA active), 201 ms (IA coupée, repli), budget 400 ms |
| File de sécurité : injection → décision | max 574 ms, budget 750 ms (période de T2 + deadline de T8) |
| Décisions retard/porte d'une exécution à l'autre | identiques (vol, porte, priorité, source) |
| Surcharge x128 (189 événements/s), entrée en ordre d'arrivée | max 812 ms, 10 décisions hors budget, 0 échéance manquée |
| Surcharge x128, tri à l'entrée de T0 | max 177 ms, 0 hors budget |
| Échéances manquées | 0 |

La surcharge a révélé un défaut que les échéances ne voient pas : au-delà de 50 événements/s
(Tmin de T0), les retards attendaient derrière des mesures de file devant T0. Correction : T0
vide ce qui attend, jette les mesures de file dépassées et sert d'abord portes et retards.

Résultats : `results/m8.md`, `results/m8/surcharge.png`, un dossier par exécution dans
`results/m8/`. Explications : [rapport/08-integration.md](rapport/08-integration.md).

## Milestone final : validation, rapport, démonstration

```bash
sudo make fin              # environ 1 min : compilation depuis zéro, 4 tests, demo_prof 3 fois
sudo make fin-complet      # environ 25 min : idem, puis M1 à M8 relancés sur une copie du dépôt
make rapport               # rapport assemblé, figures incluses (PDF imprimé par Edge ou Chrome)
make archive               # code, données, générateurs, modèle, résultats, rapport
```

`scripts/validation.sh` vérifie le critère de fin sans intervention : démonstration répétée
en moins de 10 minutes, mêmes décisions à chaque fois, budget tenu, 0 deadline manquée.
Résultat : `results/fin.md`.

| Fichier | Rôle |
|---|---|
| `scripts/validation.sh`, `tools/fin_rapport.py` | Validation et son rapport (`results/fin.md`) |
| `tools/questions_jury.py` | Les questions du jury, chiffrées sur une exécution (appelé par `run_all.sh`) |
| `tools/assembler_rapport.py` | `rapport/*.md` → `rapport/rapport.html` et `rapport/rapport.pdf` |
| `tools/figure_architecture.py` | `rapport/figures/architecture.png` |
| `scripts/archiver.sh` | `dist/smart-airport-AAAAMMJJ.zip` |

Explications, questions du jury et limites : [rapport/09-validation.md](rapport/09-validation.md).

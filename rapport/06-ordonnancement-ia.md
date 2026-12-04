# 6. Ordonnancement guidé par l'IA (M6)

Objectif du milestone : montrer que l'IA améliore le traitement des vols à risque **sans faire
manquer une seule deadline critique**. L'IA ne touche qu'une bande de priorités ; tout ce qui
est garanti reste garanti par du code C, avec ou sans elle.

Tout se relance par `sudo make m6` (environ 3 minutes). Le tableau comparatif et la
chronologie sont dans `results/m6.md` et `results/m6/chronologie.png`. Les mesures de chaque
passe sont dans `results/m6/*.md`, les journaux dans `results/m6/*.log`.

## 6.1 Trois bandes de priorités

| Bande | Priorités SCHED_FIFO | Tâches | Qui fixe la priorité | Ce qui est garanti |
|---|---|---|---|---|
| Haute | 50..99 | C-ia-recep 88, T0 85, T5 80, T1 75, T4 74, T8 70, T2 55 | Deadline Monotonic, une fois pour toutes | Analyse du M5 : R ≤ D pour chaque tâche |
| IA | 30..49 | T6 (pool de 4 threads), T7, attente d'un bus | C, pour chaque groupe : 30 + 19 × risque | Rien de strict : deadlines « moyennes », attentes bornées |
| Basse | 1..29 | T9 (journal) | fixe | — |

Les règles sont dans `common/bandes.h` :

- **Ordre fixe** : tous les groupes sont à 40 et servis dans l'ordre d'arrivée.
- **Ordre guidé** : la priorité vaut 30 + 19 × risque. TU701 (0,839) passe à 46, TU703
  (0,741) à 44 et TU702 (0,167) à 33.
- **Risque inconnu** : si l'IA est coupée ou trop lente, C applique sa règle de repli et le
  groupe reste à 40. La bande retombe alors sur l'ordre fixe.
- **Priorité bornée** : D ramène toute priorité reçue dans 30..49
  (`bande_ia_borner(99) = 49`, `NaN` donne 30). Une valeur aberrante ne peut donc pas monter
  dans la bande haute, ce que le plan interdisait.

Pourquoi l'analyse du M5 reste valable :

- Une tâche de la bande IA ne préempte jamais une tâche de la bande haute. Elle ne peut la
  retarder que par les sections critiques qu'elles partagent : journal, file de T7, table des
  bus et des zones, horloge du scénario.
- Ces sections critiques durent quelques microsecondes et sont protégées par des mutex à
  héritage de priorité. C'est le terme B ≤ 0,1 ms déjà compté au M5.
- T6 et T7 étaient à 60 et 54 ; ils sont passés sous T2 (55). Baisser des tâches ne change
  le temps de réponse d'aucune tâche plus prioritaire.
- L'analyse du M5 (`tools/simulateur.py`, liste `AIRPORT`) compte encore T6 au-dessus de T2.
  Pour T2, elle surestime donc l'interférence : c'est une borne supérieure, toujours valable.

## 6.2 Où l'ordre compte : une ressource rare

Le premier constat est honnête : **ici, l'ordre ne se joue pas sur le processeur**.

- T6 calcule un chemin en 0,01 ms au plus.
- T0 espace les trois retards annoncés dans la même seconde par son Tmin de 20 ms.
- Deux groupes ne sont donc jamais prêts à calculer au même instant : une priorité plus haute
  n'y changerait rien.

L'ordre compte là où les groupes se disputent quelque chose : **les bus**. Le mécanisme :

1. Tout groupe prioritaire à plus de 400 m de sa porte de départ demande un bus.
2. Le thread du pool qui le traite prend la priorité du groupe (`pthread_setschedprio`).
3. Il s'endort sur le sémaphore des bus (`sem_clockwait`), comme tous les groupes en attente.
4. Quand T2 rend un bus (`sem_post`), c'est la règle POSIX qui décide. Elle impose, sous
   SCHED_FIFO, de débloquer le thread en attente le plus prioritaire. À priorité égale, c'est
   celui qui attend depuis le plus longtemps.

La priorité du groupe dans la bande devient ainsi l'ordre de service des bus, sans
ordonnanceur à écrire.

`build/test_bande` vérifie ce comportement. Trois threads s'endorment dans l'ordre TU702,
TU703, TU701 ; on rend trois jetons et on note l'ordre de réveil.

| Bande | Priorités | Ordre attendu | Essais conformes |
|---|---|---|---|
| fixe | 40, 40, 40 | TU702, TU703, TU701 | 200 / 200 |
| guidée par le risque | 33, 44, 46 | TU701, TU703, TU702 | 200 / 200 |

L'attente d'un bus est **bornée** par la dernière heure où un bus sert encore : la fermeture
de l'embarquement moins le trajet en bus. Passé cette heure, le groupe marche. Cette attente
n'appartient pas au job de T6, dont la deadline de 300 ms porte sur le calcul ; elle est
mesurée à part.

## 6.3 Le scénario `trois_vols`

Le modèle de transfert reprend les valeurs moyennes du monde simulé du M2
(`cloud/generate_data.py`) :

- débarquement : 6 + 0,05 × n minutes ;
- marche : 70 m/min ;
- bus : 300 m/min, avec la sécurité en coupe-file (2 min) ;
- fermeture de l'embarquement : 13 min avant le départ.

Un groupe part quand il est débarqué **et** qu'il connaît son transport. Un groupe qui a
attendu un bus en vain a donc perdu ce temps à la porte.

| Vol | Retard | Risque (modèle) | Passagers en correspondance | Chemin | Groupe prêt | Fermeture | Dernier bus utile | À pied, au mieux |
|---|---|---|---|---|---|---|---|---|
| TU701 | 20 min | 0,839 | 35 | G12 → H → S1 → G22, 550 m | 10:47:45 | 11:02:00 | 10:58:10 | 11:07:36, **trop tard** |
| TU703 | 36 min | 0,741 | 28 | G11 → G12 → H → S1 → G20, 570 m | 11:08:24 | 11:27:00 | 11:23:06 | 11:28:30, **trop tard** |
| TU702 | 68 min | 0,167 | 12 | G10 → H → S1 → G22 → G24, 770 m | 11:44:36 | 12:17:00 | — | 12:07:36, à temps |

Conditions :

- La file de sécurité S1 compte 120 personnes (12 min d'attente).
- Les trois retards sont annoncés à 10:15, dans l'ordre TU702, TU703, TU701 : le plus à risque
  arrive en dernier.
- Les cinq bus sont en service. Seuls deux se libèrent avant les départs, à 10:50 et 11:00.

Les risques sont ceux que le modèle du M2 répond réellement : 0,839, 0,741 et 0,167. Le plan
annonçait 87 %, 65 % et 20 % à titre d'illustration ; l'ordre est le même.

Le scénario est **construit** pour créer une contention : TU701 et TU703 ont chacun besoin
d'un bus, et un seul bus arrive à temps pour TU701. La passe de contrôle montre ce qui se
passe quand l'ordre d'arrivée est favorable.

## 6.4 Résultats

Cinq passes, chacune avec A, C et D dans un seul processus, en SCHED_FIFO sur le CPU 0, à
×120. Le temps de réponse va de l'annonce du retard à la notification du groupe.

| Exécution | Ordre de la bande | TU701 | TU703 | Correspondances tenues | Deadlines critiques manquées |
|---|---|---|---|---|---|
| Ordre fixe | arrivée | à pied, notifié après 43,2 min, **manquée** (11:18 > 11:02) | bus B1, 35,9 min, tenue | **40 / 75** | 0 |
| Ordre guidé par l'IA | risque | bus B1, 35,7 min, tenue (10:54) | bus B2, 45,7 min, tenue (11:12) | **75 / 75** | 0 |
| IA coupée (B muet) | risque inconnu → 40 | à pied, 43,2 min, **manquée** | bus B1, 35,8 min, tenue | 40 / 75 | 0 |
| IA lente (+300 ms) | risque inconnu → 40 | à pied, 43,2 min, **manquée** | bus B1, 35,8 min, tenue | 40 / 75 | 0 |
| Contrôle : fixe, TU701 annoncé en premier | arrivée | bus B1, 35,7 min, tenue | bus B2, 45,7 min, tenue | 75 / 75 | 0 |

La bande haute, dans les cinq passes :

| Exécution | T0 R max (D 20) | T1 R max (D 100) | T8 R max (D 250) | T2 R max (D 500) | Dépassements |
|---|---|---|---|---|---|
| Ordre fixe | 0,35 | 1,13 | 8,2 | 0,49 | 0 |
| Ordre guidé | 0,25 | 1,88 | 8,8 | 1,62 | 0 |
| IA coupée | 0,34 | 0,95 | 220,2 | 0,80 | 0 |
| IA lente | 0,23 | 1,07 | 220,3 | 0,43 | 0 |
| Contrôle | 0,27 | 0,87 | 8,4 | 0,88 | 0 |

T5 et T4 ne sont pas activés dans ce scénario (aucune porte hors service, aucune demande de
porte). Dans la bande IA, T6 et T7 n'ont aucun dépassement non plus. Le programme sort avec
le code 0 dans les cinq passes.

![Chronologie des trois groupes, ordre fixe contre ordre guidé](../results/m6/chronologie.png)

## 6.5 Lecture

**Ordre fixe.**

- TU703 a demandé un bus 20 ms avant TU701 : il obtient le bus de 10:50, dont il n'a besoin
  qu'à 11:08.
- TU701 n'obtient rien avant sa limite de 10:58:10. Il marche et arrive à 11:18, après la
  fermeture de 11:02 : 35 passagers manquent leur correspondance.
- Le bus de 11:00 se libère alors que plus personne ne l'attend.

**Ordre guidé.**

- À 10:50, le noyau réveille TU701 (46) avant TU703 (44). TU701 arrive à 10:54.
- TU703 prend le bus de 11:00 et arrive à 11:12, avant la fermeture de 11:27.
- Les 75 passagers tiennent leur correspondance.
- Le prix est visible : TU703 est notifié 10 minutes plus tard (45,7 min au lieu de 35,9).
  L'IA a retardé un groupe moins urgent sans le faire échouer.

**Temps de réponse des vols à haut risque.** TU701 reçoit un plan qui marche après 35,7 min
au lieu d'un plan qui échoue après 43,2 min. TU703 passe de 35,9 à 45,7 min, et sa
correspondance tient dans les deux cas.

**IA coupée ou lente : on retombe sur l'ordre fixe, jamais en dessous.**

- Sans risque, C applique sa règle de repli : plus de 20 correspondances et une marge sous
  40 min. TU701 (35 passagers, marge 35 min) et TU703 (28 passagers, marge 39 min) sont
  marqués prioritaires.
- Les deux groupes restent à 40 : c'est exactement l'ordre fixe, d'où 40 / 75.
- Côté échéances, T8 tient sa deadline. Il attend l'IA au plus min(200 ms, échéance − 30 ms),
  donc R max = 220 ms pour D = 250 ms.
- Quand les trois retards arrivent ensemble, le 2e et le 3e n'ont plus que 40 et 20 ms de
  budget IA (colonne « Attente IA » de `results/m6/ia_lente.md`). La date de libération de
  leur job est l'arrivée de l'événement, pas le moment où T8 se libère.
- En mode lent, les trois réponses de B arrivent après 300, 600 et 900 ms. Elles sont
  reconnues par leur identifiant de requête et ignorées : « arrivée trop tard ».

**Contrôle.** En ordre fixe avec TU701 annoncé le premier, le résultat est identique à
l'ordre guidé (75 / 75). Le gain de l'IA ne vient pas d'un bus de plus. Il vient de ce que
l'ordre de service ne dépend plus de l'ordre, arbitraire, dans lequel les compagnies
annoncent leurs retards.

**Reproductibilité.** Deux campagnes complètes donnent les mêmes issues. Les heures
d'obtention des bus varient de moins d'une minute de scénario (10:50:37 à 10:50:55), car T2
ne regarde les bus que toutes les 500 ms, soit 1 min de scénario à ×120.

## 6.6 Limites

- **L'IA ne garantit rien.** Si elle se trompe, par exemple en donnant à TU703 un risque
  plus fort que TU701, la bande sert le mauvais groupe en premier. Ce qui reste garanti
  vient du code C, pas de l'IA :
  - la bande haute et ses deadlines ;
  - l'attente bornée de l'IA, puis le repli ;
  - la priorité ramenée dans la bande ;
  - l'attente bornée d'un bus.
- **Une règle sans IA ferait aussi bien ici.** Servir d'abord le groupe dont le dernier bus
  utile est le plus proche, comme EDF sur la ressource, donne TU701 (10:58) avant TU703
  (11:23). Le risque est corrélé à cette urgence dans ce scénario. L'IA apporte quelque chose
  quand l'urgence dépend de variables que la règle ne voit pas : file réelle à la sécurité,
  passagers à mobilité réduite, heure de pointe. Combiner les deux (risque et marge) serait
  une suite naturelle.
- **Famine.** Un groupe à 30–33 peut être doublé sans fin par des groupes plus à risque. La
  borne de son attente évite qu'il attende un bus indéfiniment : il marche à sa dernière
  heure utile. Le serveur sporadique du chapitre 7 reste l'option plus avancée pour
  réserver une part de la ressource à la bande basse.
- **Pool de 4 threads.** Au-delà de 4 groupes en attente de bus, les suivants attendent dans
  la file de la bande, servie elle aussi par priorité décroissante.
- **Une passe par configuration**, scénario construit pour la contention, modèle de
  transfert déterministe : les chiffres de correspondances illustrent le mécanisme, ce ne
  sont pas des statistiques.
- **Accélération ×120**, au lieu de ×60 aux autres étapes, pour ramener chaque passe à 37 s.
  Les deadlines sont en temps réel, pas en temps de scénario : cela ne change rien pour la
  bande haute.

## 6.7 Fichiers

| Fichier | Rôle |
|---|---|
| `common/bandes.h` | Bandes, correspondance risque → priorité, bornage |
| `node_c_decision/decision.c` | Calcule la priorité du groupe et l'envoie dans `GROUP_REQ` (champ `bande`) |
| `node_d_passagers/passagers.c` | File de la bande, pool T6, attente bornée d'un bus, modèle de transfert, bilan des groupes |
| `node_a_edge/main.c` | Options `--bande fixe\|ia` et `--bus-occupes` |
| `node_b_ai/server.py` | Option `--lent MS` (IA lente) |
| `tests/test_bande.c` | Ordre de réveil sur un sémaphore, fixe contre guidé |
| `scenarios/trois_vols.json`, `scenarios/trois_vols_tu701_premier.json` | Scénario et contrôle |
| `scripts/run_m6.sh`, `tools/m6_rapport.py` | Campagne et rapport (`results/m6.md`) |

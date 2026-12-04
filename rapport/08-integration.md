# 8. Intégration complète et scénarios de charge (M8)

Objectif du milestone : faire tourner tout le système **d'une seule commande**, en charge
normale et en surcharge, puis observer, corriger et mesurer.

Tout se relance par `sudo make m8` (environ 8 minutes) :
- le rapport est `results/m8.md` ;
- chaque exécution a son dossier `results/m8/<nom>_<k>/` : journaux, mesures, `chronologie.md`
  et `chronologie.png`.

La démonstration seule se lance par `sudo make demo`, ou `sudo make demo SC=tu701`.

## 8.1 Une commande

```bash
sudo scripts/run_all.sh demo_prof                 # A, C, D en 3 processus, IA active
sudo scripts/run_all.sh tu701 --un-processus      # A, C, D dans un seul processus
sudo scripts/run_all.sh ia_coupee --ia-coupee     # B reçoit sans répondre
sudo scripts/run_all.sh charge_x2 --acceleration 1920 --entree fifo   # surcharge, sans tri
```

`scripts/run_all.sh` :

1. lance B (Python) et attend son port : C l'interroge dès sa première décision ;
2. lance D, puis C, puis A, **dans le désordre** : D cherche A et C, qui ne sont pas encore
   là. C'est le piège du plan (« connexions refusées au démarrage ») : chaque nœud retente
   toutes les 200 ms (M7), et A n'ouvre le port de l'injecteur qu'une fois relié à C et D ;
3. lance l'injecteur, qui retente lui aussi tant que A n'écoute pas ;
4. attend la fin : A s'arrête après le délai de grâce, C et D quand A s'en va ;
5. fusionne les journaux et affiche la chronologie (`tools/chronologie.py`) ;
6. rend 0 si aucun processus n'a manqué d'échéance, 2 sinon.

Les options propres à un scénario sont lues dans son fichier JSON : accélération, bus
occupés, dossier de données, délai de grâce.

## 8.2 La chronologie

Chaque processus a son propre journal, daté relativement à son démarrage. Pour les fusionner :

- `airport` annonce au démarrage l'instant `CLOCK_MONOTONIC` de son origine
  (« origine du journal ») ;
- l'injecteur écrit l'instant `CLOCK_MONOTONIC` de chaque envoi ;
- `CLOCK_MONOTONIC` est commune aux processus d'une machine : tout se ramène sur un axe.

`tools/chronologie.py` affiche alors, dans l'ordre réel, ce que chaque nœud a fait. Pour chaque
décision de C, il retrouve l'événement qui l'a déclenchée et calcule deux temps :

| Mesure | De | À | Ce qu'elle compte |
|---|---|---|---|
| Événement → décision | réception par A (T0) | décision de C (T8) | ce que mesure la décision elle-même |
| **Injection → décision** | envoi par l'injecteur | décision de C | en plus, l'attente devant T0 quand les événements arrivent trop vite |

Le budget du cadrage (400 ms pour un retard ou une panne de porte) est vérifié sur la seconde.
Pour la file de sécurité, le budget est de 750 ms : D échantillonne la file toutes les 500 ms
(T2), puis C a 250 ms (deadline de T8).

![Chronologie de demo_prof](../results/m8/demo_prof_1/chronologie.png)

## 8.3 Les scénarios

| Scénario | Données | Événements | Ce qu'il montre |
|---|---|---|---|
| `tu701` | aéroport de base, 3 vols | retard 20 min, G12 HS, file 120 | le scénario de l'énoncé |
| `demo_prof` | aéroport de base | retard 25 min, G12 HS, file 150 | la démonstration |
| `ia_coupee` | aéroport de base | ceux de `tu701`, B muet | la règle de repli dans le délai |
| `charge_x1` | aéroport élargi, 12 vols | 6 vols perturbés en 20 min : 8 retards, 1 panne, 1 réparation, file chaque minute | charge normale |
| `charge_x2` | aéroport élargi | les 12 vols : 16 retards, 2 pannes, 2 réparations, file toutes les 30 s | double charge |

L'aéroport élargi (`scenarios/aeroport_charge/`) ajoute une jetée C (G30 à G38) et deux portes
de départ. Il est généré par `sim/generer_charge.py`, avec les scénarios de charge, de façon
déterministe. Les limites du code sont respectées : 16 portes, 16 vols suivis par C,
16 groupes chez D.

**Plusieurs exécutions par scénario.** Le plan met en garde contre des mesures prises sur une
seule exécution. Chaque scénario tourne donc 3 à 5 fois. Les décisions sur retard et panne
doivent être identiques d'une exécution à l'autre (vol, porte, priorité, source), et elles le
sont : voir `results/m8.md`, section 2, et la section suivante pour ce qui varie.

## 8.4 Résultats en charge normale

22 exécutions, 6 configurations, injection → décision :

| Scénario | Exécutions | Retard, porte : médiane | Max | File : max | Dans le budget | Mêmes décisions | Échéances manquées |
|---|---|---|---|---|---|---|---|
| `tu701` | 5 | 7,6 ms | 19,5 ms | 432 ms | 15 / 15 | oui | 0 |
| `demo_prof` | 5 | 7,1 ms | 10,6 ms | 427 ms | 15 / 15 | oui | 0 |
| `ia_coupee` | 3 | 200,7 ms | 201,2 ms | 574 ms | 9 / 9 | oui (repli) | 0 |
| `charge_x1` | 3 | 7,9 ms | 39,7 ms | 435 ms | 228 / 228 | oui | 0 |
| `charge_x2` | 3 | 7,2 ms | 12,8 ms | 498 ms | 441 / 441 | oui | 0 |
| `demo_prof`, un seul processus | 3 | 7,2 ms | 8,0 ms | 470 ms | 9 / 9 | oui | 0 |

- **Le budget est tenu partout**, de très loin quand l'IA répond : 40 ms au pire, pour 400.
  Quand elle se tait, C attend ses 200 ms puis applique la règle de repli ; la décision
  arrive à 201 ms, toujours dans le budget.
- **Les décisions « file » arrivent en 400 à 500 ms** : c'est l'attente de l'échantillon
  suivant de T2 (période 500 ms), pas un délai de calcul. Elles restent sous 750 ms.
- **0 échéance manquée** sur toutes les tâches, toutes les exécutions. T8 a la plus petite
  marge : 40,7 ms, quand B est muet (209 ms de réponse pour 250).

**Ce qui varie d'une exécution à l'autre, et pourquoi.** Deux choses, dans `charge_x1`, qui ont
la même cause : D échantillonne la file toutes les 500 ms (T2), et la phase de cet
échantillonnage par rapport à l'injecteur change à chaque lancement.

- *Le risque* calculé par l'IA tient compte du dernier niveau de file connu. Il varie de
  0,007 au plus (0,971 ou 0,978 pour TU721). La porte et la priorité ne changent pas.
- *Le nombre de décisions « file »* : 77 dans deux exécutions, 74 dans la troisième. Quand une
  nouvelle mesure de file est échantillonnée 3 s de scénario (50 ms réelles) **avant** le
  retard d'un vol, ce vol n'est pas encore suivi par C : il n'a pas de décision « file » pour
  cette mesure, mais il l'a à la suivante. C'est arrivé à TU715, TU717 et TU721.

C'est le comportement attendu d'un échantillonnage périodique : il n'est pas un défaut à
corriger, mais une raison de ne comparer que ce qui doit être déterministe.

## 8.5 Surcharge : observer, corriger, mesurer

**Montée en charge.** `charge_x2` est rejoué 4, 16, 32 et 64 fois plus vite : les mêmes
événements, plus serrés. En multiple de `charge_x1`, cela donne x8, x32, x64 et x128, soit
12 à 189 événements par seconde.

**Observé.** Avec l'entrée de T0 en ordre d'arrivée (le comportement du M3 au M7) :

- aucune tâche ne manque d'échéance ;
- au-delà de 50 événements par seconde, pourtant, des retards et des pannes de porte sont
  décidés jusqu'à 800 ms après leur envoi, deux fois le budget.

L'explication tient en une ligne : T0 est une tâche sporadique d'intervalle minimal 20 ms. Il
ne prend donc qu'un événement toutes les 20 ms, soit 50 par seconde ; les suivants attendent
dans le tampon de la socket.

- Les échéances sont comptées depuis la **libération** de chaque tâche. L'attente *devant* la
  première tâche de la chaîne n'apparaît donc dans aucune échéance. Seul le temps de bout en
  bout la montre.
- Les deux tiers de ce qui attend sont des mesures de file. Chacune rend la précédente
  inutile, et un retard ou une panne attend derrière.

C'est la différence entre « chaque tâche tient sa deadline » et « la chaîne tient son
budget » : l'analyse de temps de réponse du M5 garantit la première, pas la seconde,
puisqu'elle suppose que les événements respectent l'intervalle minimal.

**Corrigé.** Tri à l'entrée de T0 (`node_a_edge/tasks.c`, option `--entree tri`, par
défaut). Avant chaque job, T0 vide sans bloquer ce qui est déjà arrivé sur la socket, dans
un tampon de 64 événements, puis :

- **fusionne** : une mesure de file remplacée par une plus récente de la même zone est jetée.
  C'est un état, pas un événement : seule la dernière valeur compte ;
- **trie** : les événements de porte passent d'abord, puis les retards, puis les mesures de
  file. À urgence égale, l'ordre d'arrivée est gardé, pour qu'une panne puis une réparation
  de la même porte ne s'inversent pas ;
- n'avance l'horloge du scénario que vers l'avant quand il traite un événement avant un plus
  ancien.

Sans surcharge, le tampon ne contient jamais qu'un événement : le comportement est celui
d'avant, et les scénarios M3 à M7 donnent les mêmes décisions.

**Mesuré.**

Retards et pannes de porte, injection → décision :

| Charge | Événements / s | fifo : médiane | fifo : max | fifo : hors budget | tri : médiane | tri : max | tri : hors budget | Mesures de file fusionnées (tri) |
|---|---|---|---|---|---|---|---|---|
| x8 | 12 | 8,6 ms | 39 ms | 0 | 7,3 ms | 29 ms | 0 | 0 |
| x32 | 47 | 24 ms | 102 ms | 0 | 23 ms | 42 ms | 0 | 3 |
| x64 | 94 | 267 ms | **551 ms** | **4 / 33** | 37 ms | 70 ms | 0 | 27 |
| x128 | 189 | 446 ms | **812 ms** | **10 / 33** | 56 ms | 177 ms | 0 | 35 |

- En ordre d'arrivée, le budget casse dès que la charge dépasse la capacité de T0 (x34 environ) :
  14 décisions hors budget, jusqu'à 812 ms.
- Avec le tri, le pire cas reste à 177 ms à x128, sous le budget de 400 ms. Les décisions
  « file », servies en dernier, restent sous 750 ms (644 ms au pire).
- Dans les deux cas : **0 échéance manquée**, sur toutes les tâches. C'est le point du
  paragraphe « Observé » : aucune deadline ne signalait le problème.

![Surcharge : fifo contre tri](../results/m8/surcharge.png)

Le tri ne crée pas de capacité : T0 traite toujours 50 événements par seconde au plus. Il
choisit **quoi** traiter quand il ne peut pas tout traiter. C'est le principe des modes
dégradés : préserver le critique, sacrifier ce qui se remplace.

## 8.6 Limites

- **Le tri ne suffit pas au-delà d'un certain point.** Si les seuls retards et pannes
  dépassent 50 par seconde, ils s'accumulent devant T0 comme avant. Il faudrait alors baisser
  l'intervalle minimal de T0, puisque son C mesuré est de 0,5 ms au pire, et refaire l'analyse
  du M5 avec cette nouvelle charge.
- **Tampon de 64 événements.** Au-delà, le reste attend dans la socket et n'est pas trié.
- **Une file pour la file de sécurité.** Une mesure de file traitée en dernier peut attendre
  jusqu'au bout de la surcharge. Ici, c'est sans conséquence : la suivante la remplace.
- **Charge synthétique.** Les scénarios de charge sont générés, pas tirés d'un vrai
  aéroport. Les chiffres valent pour ce modèle, sur WSL 2, sur un cœur.
- **Une seule machine.** Voir le M7.

## 8.7 Fichiers

| Fichier | Rôle |
|---|---|
| `scripts/run_all.sh` | La démonstration d'une commande |
| `tools/chronologie.py` | Fusion des journaux, chronologie, temps événement → décision |
| `scenarios/demo_prof.json` | Scénario de démonstration |
| `sim/generer_charge.py`, `scenarios/aeroport_charge/`, `scenarios/charge_x1.json`, `scenarios/charge_x2.json` | Aéroport élargi et scénarios de charge |
| `node_a_edge/tasks.c` | Tri à l'entrée de T0 |
| `common/net.c` | `net_ligne_disponible` : test non bloquant |
| `common/journal.c` | `journal_origine` : origine du journal sur `CLOCK_MONOTONIC` |
| `sim/injecteur.py` | Écrit l'instant `CLOCK_MONOTONIC` de chaque envoi |
| `scripts/run_m8.sh`, `tools/m8_rapport.py` | Campagne et rapport (`results/m8.md`) |

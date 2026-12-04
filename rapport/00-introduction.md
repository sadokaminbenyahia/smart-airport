# AI Smart Airport

**Projet de Systèmes Temps Réel, INSAT : rapport technique.**
Scénario TU701 : gestion des correspondances avec réaffectation des portes.

Réalisé par Sadok Amin Ben Yahia, Mohamed Yassine Turki, Mariem Kammoun et Omar Babbou
(classe RT4/2), sous la direction d'Olfa Mosbahi.

## Résumé

Un système temps réel assiste la gestion d'un aéroport simulé. Il reçoit des événements (vol
retardé, porte hors service, file de sécurité qui s'allonge) et décide, dans des délais
garantis, de la porte d'un vol et de l'ordre dans lequel ses passagers en correspondance sont
pris en charge. Un modèle d'IA estime le risque qu'un groupe manque son vol suivant. Ce risque
**conseille** la décision, sans jamais être sur le chemin d'une deadline sans délai maximal.

Ce que montrent les mesures :

| Question | Résultat mesuré | Où |
|---|---|---|
| L'événement est-il décidé à temps ? | Retard ou panne de porte décidé en 7 ms en médiane, 40 ms au pire, pour un budget de 400 ms (22 exécutions) | ch. 8 |
| Et si l'IA ne répond pas ? | Règle de repli après 200 ms : décision à 201 ms, mêmes portes | ch. 3, 8 |
| Une porte peut-elle être donnée deux fois ? | Sans protection, oui : 7 fois sur 1000 essais de la course de l'énoncé, 1000 sur 1000 si la lecture et l'écriture sont espacées de 200 µs. Avec le moniteur, 0 sur 1000 | ch. 4 |
| Quelle politique d'ordonnancement ? | DM tient jusqu'à U = 0,9 sur le nœud A, RM manque T5 dès U = 0,6, EDF s'effondre au-delà de U = 1 | ch. 5 |
| L'IA améliore-t-elle l'ordonnancement ? | Sur une ressource rare (les bus, presque tous occupés) : 75 passagers sur 75 tiennent leur correspondance, contre 40 sur 75 en ordre fixe | ch. 6 |
| Le système se répartit-il ? | 4 processus reliés par TCP : mêmes décisions, aller-retour de 0,1 ms, reprise après la perte d'un nœud | ch. 7 |
| Et en surcharge ? | Au-delà de 50 événements/s, des retards attendaient derrière des mesures de file (812 ms) **sans qu'aucune deadline ne soit manquée**. Corrigé : 177 ms à 189 événements/s | ch. 8 |
| Deadlines manquées | 0 dans tous les scénarios du système. Les dépassements du ch. 5 sont provoqués exprès, en gonflant les temps de calcul | ch. 3 à 9 |

L'énoncé prévoit six étudiants ; le projet a été réalisé à quatre. Le système intégré et la
démarche par étapes sont ceux de l'énoncé, avec un périmètre resserré et annoncé (section 9.6).

## Architecture

![Architecture : quatre nœuds, leurs tâches et les messages](figures/architecture.png)

- **A, C, D** (C/POSIX, SCHED_FIFO) portent toutes les deadlines. Ils forment un seul
  programme, `build/airport`, lancé en un processus (`--role all`) ou en trois, reliés par TCP
  (`--role a|c|d`).
- **B** (Python, scikit-learn) calcule le risque. C l'attend au plus 200 ms, puis décide seul.
- **Le Cloud simulé** génère les données et entraîne le modèle, hors ligne. Seul le fichier
  `model.joblib` redescend vers B.
- **A est le seul propriétaire des portes.** C demande, A attribue sous un moniteur.
- **Trois bandes de priorité** : haute (Deadline Monotonic, tâches critiques), IA (30 à 49,
  ordonnée par le risque) et basse (journal). L'IA ne peut réordonner que sa bande.

## Démarche

Le travail a suivi les milestones de l'énoncé. Chacun a un critère de fin qui s'exécute d'une
seule commande, et ses mesures sont dans `results/`.

| Chapitre | Milestone | Commande | Résultats |
|---|---|---|---|
| 1. Cadrage | M1 : scénario, tâches, architecture | `make m1` | `results/m1_tu701.txt` |
| 2. Données et IA | M2 : données, modèle, nœud B | `make ia`, `make m2` | `results/ia.md` |
| 3. Threads POSIX | M3 : threads temps réel | `sudo make m3` | `results/m3_*.md` |
| 4. Synchronisation | M4 : sémaphores, moniteur | `sudo make m4` | `results/m4.md` |
| 5. Ordonnancement | M5 : RM, DM, EDF | `sudo make m5` | `results/m5/m5.md` |
| 6. Ordonnancement IA | M6 : bande IA | `sudo make m6` | `results/m6.md` |
| 7. Distribution | M7 : TCP | `sudo make m7` | `results/m7.md` |
| 8. Intégration | M8 : démonstration, charge | `sudo make demo`, `sudo make m8` | `results/m8.md` |
| 9. Validation | Milestone final | `sudo make fin` | `results/fin.md` |

Environnement : Windows 11, WSL 2, Ubuntu 22.04, gcc, Python 3.10. Tout s'exécute sur un seul
cœur (le cœur 0), pour que l'ordonnancement soit celui des priorités et non celui du
parallélisme. Le README décrit l'installation.

## Comment lire ce rapport

Chaque chapitre suit le même ordre : ce qu'il fallait faire, comment, ce qui a été mesuré, ce
qui ne marche pas ou pas encore (« Limites »). Les chiffres sont ceux des fichiers de
`results/`, régénérés par les commandes ci-dessus. Le chapitre 9 répond aux questions du jury
avec les chiffres d'une exécution de la démonstration, et rassemble les limites.

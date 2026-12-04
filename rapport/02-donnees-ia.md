# 2. Données et modèle d'IA (M2)

Mesures détaillées, produites automatiquement : [results/ia.md](../results/ia.md).

## 2.1 La question posée au modèle

**Ce groupe de passagers en correspondance va-t-il manquer son vol suivant ?**
Le modèle répond par une probabilité, le *risque*. Le nœud C s'en sert pour décider si le groupe
est prioritaire et pour ordonner les traitements de la bande IA (M6). Le risque est un conseil :
si B ne répond pas dans les 200 ms, la règle de repli décide à sa place (§ 1.6).

| Variable | Sens | Fournie par | TU701 |
|---|---|---|---|
| `retard_min` | retard du vol d'arrivée | A (`FLIGHT_DELAY`) | 20 |
| `correspondances` | passagers du groupe | A / D | 35 |
| `marge_min` | minutes entre l'arrivée estimée et le départ suivant | C (horloge du scénario) | 35 |
| `distance_m` | porte d'arrivée → porte de départ | D (graphe des portes) | 450 |
| `attente_securite_min` | personnes en file ÷ débit (10 par minute) | D (`QUEUE_LEVEL`) | 12 |
| `heure` | heure d'arrivée estimée, en heures décimales | C | 10,67 |

## 2.2 Des données qui ne se réduisent pas à une formule

Si l'étiquette était calculée directement à partir de ces six variables, le modèle la
retrouverait à 100 %, ce qui ne prouverait rien. `cloud/generate_data.py` simule donc la cause
réelle : le groupe manque son vol si le temps dont il a besoin dépasse la marge moins la fermeture
de la porte (13 min avant le départ). Ce temps dépend de **variables cachées**, que le modèle ne
voit jamais :

| Variable cachée | Loi |
|---|---|
| Débarquement du groupe | normale de moyenne 6 + 0,05 × passagers, écart-type 2 min |
| Vitesse de marche | normale, 70 ± 12 m/min |
| Groupe avec assistance (mobilité réduite) | 10 % des groupes, vitesse × 0,6 |
| Attente réelle à la sécurité | estimation × facteur log-normal (σ = 0,35), + 4 ± 2 min aux heures de pointe |
| Incident (bus en retard, contrôle supplémentaire) | 6 % des cas, + 5 à 20 min |
| Erreur de saisie | 3 % des étiquettes inversées |

8 000 situations, 30,6 % de correspondances manquées. Le même simulateur calcule la
**probabilité réelle** de chaque situation par Monte-Carlo. Elle sert de borne : aucun modèle ne
peut faire mieux que cet « oracle ».

La fermeture de la porte (13 min) a été réglée pour que TU701 retrouve le risque de l'exemple de
l'énoncé : probabilité réelle de 0,85.

## 2.3 Entraînement et choix du modèle

Séparation stratifiée : 60 % apprentissage, 20 % validation, 20 % test. Le seuil et le modèle
sont choisis sur la validation ; toutes les mesures publiées viennent du test, jamais vu avant.

**Seuil orienté rappel.** On prend le plus haut seuil qui garde au moins 90 % de rappel sur la
validation. Rater un groupe en danger (faux négatif) coûte une correspondance manquée ; une
fausse alerte (faux positif) coûte au pire une porte ou un bus mobilisé pour rien.

| Sur le test | Seuil | Précision | Rappel | F1 | AUC | Écart à la probabilité réelle | TU701 |
|---|---|---|---|---|---|---|---|
| Régression logistique | 0,430 | 82,2 % | 88,4 % | 0,852 | 0,948 | 0,073 | 0,634 |
| Forêt aléatoire | 0,300 | 82,4 % | 88,6 % | 0,854 | 0,951 | 0,044 | **0,844** |
| Oracle (borne) | 0,254 | 81,5 % | 90,0 % | 0,856 | 0,951 | 0 | 0,850 |

Constats :

1. **Les deux modèles atteignent presque la borne de l'oracle** (F1 de 0,852 et 0,854 contre 0,856).
   L'erreur restante, environ 18 % de fausses alertes pour 90 % de rappel, vient des variables
   cachées et des erreurs de saisie, pas d'un défaut du modèle. C'est la limite à annoncer :
   une prédiction n'est pas une garantie.
2. Le rappel sur le test (88,6 %) est un peu sous les 90 % visés sur la validation. C'est l'écart
   normal entre deux échantillons de 1 600 situations.
3. **Les deux modèles classent aussi bien, mais n'estiment pas aussi bien.** La régression
   logistique donne 0,63 pour TU701 au lieu de 0,85. Elle suppose une relation linéaire, alors que
   l'incertitude grandit avec l'attente à la sécurité et que les heures de pointe ne sont pas
   linéaires. Une première règle de choix fondée sur l'AUC seule avait retenu la régression
   logistique : elle a été corrigée.

**Règle de choix retenue.** Le système se sert de la *valeur* du risque : bande IA, journal,
décision. Parmi les modèles dont le 99e centile d'inférence tient dans 20 ms (10 % de la deadline
de T3), on garde celui dont les probabilités sont les plus justes sur la validation, c'est-à-dire
le plus petit score de Brier. Résultat : **forêt aléatoire** (100 arbres, profondeur 10), score
de Brier 0,0607 contre 0,0666. Le modèle est enregistré dans `cloud/model.joblib` avec ses
variables, son seuil et la version de scikit-learn.

## 2.4 Temps d'inférence

Mesuré sur 1 000 appels **unitaires**, une situation par appel, comme le fera le système.
Mesurer par lot aurait donné un temps par situation trompeur, divisé par la taille du lot.

| | Médiane | 99e centile |
|---|---|---|
| Régression logistique (`predict_proba`) | 0,17 ms | 0,47 ms |
| Forêt aléatoire (`predict_proba`) | 2,9 ms | 4,2 ms |
| Forêt aléatoire dans le serveur B | 3,5 ms | 7,2 ms |
| Aller-retour C → B → C (TCP local, 200 requêtes) | 3,9 ms | 5,8 ms |

La forêt est 17 fois plus lente que la régression logistique, mais son pire cas reste 28 fois
sous la deadline de T3 (200 ms). On paie 4 ms pour une estimation juste de TU701.

## 2.5 Le nœud B : producteur / consommateur (ch. 5)

```
thread récepteur (un par connexion) --déposer--> tampon borné de 16 cases --retirer--> thread d'inférence T3
                                     P(vides) non bloquant              P(pleins)
```

- Le tampon circulaire est protégé comme dans le cours : `vides = Semaphore(16)`,
  `pleins = Semaphore(0)` et un `Lock` sur les indices.
- **Le producteur ne bloque jamais.** Si le tampon est plein, il répond tout de suite `RISK` avec
  `"erreur": "file pleine"`. C applique alors sa règle de repli sans attendre ses 200 ms.
- Taille du tampon : 16 cases × 5 à 7 ms d'inférence ≈ 80 à 110 ms d'attente au pire, sous la
  deadline de 200 ms. Une requête acceptée a donc encore le temps d'être servie.
- La réponse `RISK` contient le risque, la décision `prioritaire`, le seuil, le temps d'inférence
  et le temps d'attente dans la file. C peut ainsi distinguer un modèle lent d'une file encombrée.
- Le serveur reste un conseil : les threads Python n'ont pas de priorité temps réel, et le GIL
  n'exécute qu'un thread à la fois. La garantie reste dans le nœud C.

## 2.6 Démonstration du M2

```bash
make ia     # génère les 8 000 situations, entraîne, écrit results/ia.md et le modèle
make m2     # lance le nœud B et le client de test (scripts/run_m2.sh)
```

Résultat (`make m2`, 4 décembre 2026) :

```
[1] PREDICT_REQ pour TU701
  risk-req-0001 : risque 0.844, prioritaire True (seuil 0.2997), inference 6.818 ms, attente 0.246 ms, aller-retour 8.774 ms
[2] 200 requetes une par une
  aller-retour : mediane 3.892 ms, 99e centile 5.753 ms, max 5.982 ms
  inference    : mediane 3.494 ms, 99e centile 5.275 ms, max 5.432 ms
[3] Rafale de 40 requetes envoyees d'un coup
  23 servies, 17 refusees (file pleine), attente max dans la file 79.211 ms
[4] Requete incomplete
  erreur renvoyee : variable absente : correspondances
TU701 jugee prioritaire avec un risque eleve : OK
```

La rafale montre le tampon borné à l'œuvre. Les 16 premières requêtes, plus celles que
l'inférence a libérées entre-temps, sont servies : 23 au total. Les 17 autres sont refusées
immédiatement au lieu d'attendre. L'attente dans la file ne dépasse pas 80 ms.

Le format `RISK` produit par Python est relu sans erreur par le C (`make test`, cas [2b]).

## 2.7 Limites

- Données synthétiques : les lois de la § 2.2 sont des hypothèses plausibles, pas des mesures
  d'aéroport. Le modèle apprend *ce* monde simulé.
- Seuil bas (0,30) : le système préfère signaler trop de groupes plutôt que d'en oublier.
  Environ 18 % des alertes sont fausses.
- Le modèle n'est pas réentraîné en ligne. Le Cloud simulé (T10) le refait hors ligne, et
  seul le fichier `model.joblib` redescend vers B.

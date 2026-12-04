# Modèle d'IA : risque de correspondance manquée (M2)

Fichier produit par `cloud/train.py` le 2026-12-04 (scikit-learn 1.7.2, graine 7).

## Données

- 8000 situations simulées par `cloud/generate_data.py`, dont 30,6 % de correspondances manquées.
- Séparation stratifiée : 4800 pour l'apprentissage, 1600 pour la validation (choix du seuil et du modèle), 1600 pour le test (mesures ci-dessous).
- Variables : `retard_min`, `correspondances`, `marge_min`, `distance_m`, `attente_securite_min`, `heure`.
- Étiquette : issue d'une simulation causale avec variables cachées (débarquement, vitesse de marche, assistance, attente réelle à la sécurité, incident) et 3 % d'erreurs de saisie.

## Résultats sur le test

Seuil choisi sur la validation : le plus haut qui garde un rappel ≥ 90,0 %.

| Modèle | Seuil | Précision | Rappel | F1 | AUC | Écart moyen à la probabilité réelle |
|---|---|---|---|---|---|---|
| Régression logistique | 0,430 | 82,2 % | 88,4 % | 0,852 | 0,948 | 0,073 |
| Forêt aléatoire | 0,300 | 82,4 % | 88,6 % | 0,854 | 0,951 | 0,044 |
| Oracle (borne) | 0,254 | 81,5 % | 90,0 % | 0,856 | 0,951 | 0 |

Au seuil standard de 0,5 (pour comparaison) :

| Modèle | Précision | Rappel | F1 |
|---|---|---|---|
| Régression logistique | 86,8 % | 85,9 % | 0,864 |
| Forêt aléatoire | 90,5 % | 83,1 % | 0,866 |
| Oracle (borne) | 89,8 % | 84,7 % | 0,872 |

L'oracle utilise la probabilité réelle calculée par le simulateur (Monte-Carlo). Aucun modèle ne peut faire mieux : l'écart restant vient des variables cachées et des erreurs de saisie, pas d'un défaut d'apprentissage. Son seuil est choisi directement sur le test.

### Matrices de confusion (seuil retenu)

| Modèle | Vrais positifs | Faux positifs | Faux négatifs | Vrais négatifs |
|---|---|---|---|---|
| Régression logistique | 434 | 94 | 57 | 1015 |
| Forêt aléatoire | 435 | 93 | 56 | 1016 |

Faux négatif : groupe en danger non signalé (le plus coûteux). Faux positif : porte ou bus mobilisé sans nécessité.

![Courbes précision-rappel et calibration](ia_courbes.png)

## Temps d'inférence (1000 appels unitaires, une situation par appel)

| Modèle | Médiane (ms) | 99e centile (ms) | Maximum (ms) | Apprentissage (s) |
|---|---|---|---|---|
| Régression logistique | 0,169 | 0,467 | 0,754 | 0,04 |
| Forêt aléatoire | 2,989 | 4,216 | 6,650 | 0,52 |

Mesuré sous WSL2, appel `predict_proba` sur un tableau de forme (1, 6). Budget fixé : 99e centile ≤ 20 ms, soit 10 % de la deadline de T3 (200 ms).

## TU701

Situation : retard 20 min, 35 passagers en correspondance, marge 35 min, 450 m, 12 min d'attente à la sécurité, arrivée estimée 10 h 40.

| | Risque |
|---|---|
| Probabilité réelle (simulateur) | 0,850 |
| Régression logistique | 0,634 |
| Forêt aléatoire | 0,844 |

## Modèle retenu

**Forêt aléatoire**, seuil 0,300, enregistré dans `cloud/model.joblib`.

Règle de choix : le système utilise la valeur du risque (ordre de la bande IA, journal, décision), pas seulement le classement des groupes. Parmi les modèles dont le 99e centile d'inférence tient dans 20 ms, on garde celui dont les probabilités sont les plus justes sur la validation (plus petit score de Brier).

| Modèle | AUC validation | Brier validation | Écart moyen à la probabilité réelle (test) |
|---|---|---|---|
| Régression logistique | 0,944 | 0,0666 | 0,073 |
| Forêt aléatoire | 0,948 | 0,0607 | 0,044 |

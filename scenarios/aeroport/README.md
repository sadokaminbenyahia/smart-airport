# Données statiques de l'aéroport

Lues une fois au démarrage par `airport --donnees scenarios/aeroport`.

| Fichier | Contenu | Lu par |
|---|---|---|
| `vols.csv` | programme du jour : arrivée prévue, porte, passagers, correspondances, vol suivant | A, C |
| `portes.csv` | portes d'arrivée attribuables et état initial | A |
| `zones.csv` | zone de sécurité, personnes en file au départ, débit (personnes par minute) | D |
| `graphe.csv` | arêtes du graphe des portes, en mètres | A, C, D |

Plan simplifié : jetée A (G10 à G18) reliée au carrefour H, contrôle de sécurité de
transfert S1, jetée B (G20 à G24). Tout passage d'une jetée à l'autre traverse S1.

```
G10 -100- G11 -100- G12 -150- G15 -150- G18
 \__350__________ H __250__/     |150     |300
                  |____________ /________/
                  H -100- S1 -120- G20 -100- G22 -120- G24
                           \_______200________/
```

Plus courts chemins utiles : G12 → G22 = 550 m, G15 → G22 = 450 m, G18 → G22 = 600 m.

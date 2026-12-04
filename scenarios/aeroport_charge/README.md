# Aéroport élargi (M8)

Généré par `sim/generer_charge.py` ; ne pas modifier à la main.

Même plan que `scenarios/aeroport`, plus une jetée C (G30 à G38, reliée au carrefour H) et deux portes de départ (G26, G28). 12 vols arrivent entre 10:20 et 10:53, chacun avec un groupe en correspondance. G15 et G18 sont libres au départ.

| Fichier | Contenu |
|---|---|
| `vols.csv` | 12 vols, TU711 à TU722 |
| `portes.csv` | 14 portes d'arrivée, 12 réservées |
| `zones.csv` | zone S1, 40 personnes, 10 par minute |
| `graphe.csv` | 25 arêtes, en mètres |

# M7 : essai de surcharge sans plafond de réception

Essai fait une fois, à la main, avant d'ajouter `RESEAU_DEBIT_MAX` à `common/reseau.c`.
Conditions : A, C et D lancés comme dans `scripts/run_distrib.sh` (SCHED_FIFO, cœur 0), puis
`build/banc_reseau` envoie des PING à C à 20 000, 50 000, 100 000 et 200 000 msg/s. Le
scénario TU701 est rejoué ensuite. Le thread de réception lisait la socket sans limite.

## Banc

| Débit visé (msg/s) | Débit tenu (msg/s) | Envoyés | Reçus | Pertes | Aller médian (ms) | Aller 99e c. (ms) | Aller-retour médian (ms) | Aller-retour 99e c. (ms) | Aller-retour max (ms) |
|---|---|---|---|---|---|---|---|---|---|
| 20000 | 20000 | 40000 | 40000 | 0 | 0.007 | 0.029 | 0.022 | 0.107 | 3.224 |
| 50000 | 43220 | 100000 | 100000 | 0 | 0.005 | 0.015 | 0.020 | 7.766 | 45.231 |
| 100000 | 39802 | 200000 | 200000 | 0 | 0.006 | 0.019 | 0.021 | 0.146 | 13.400 |
| 200000 | 39761 | 200000 | 200000 | 0 | 0.006 | 0.018 | 0.021 | 0.663 | 12.286 |

Le cœur sature vers 40 000 messages par seconde (banc, réception et envoi des PONG compris).

## Tâches des nœuds pendant ce temps

| Nœud | Tâche | Prio | D (ms) | R max (ms) | Dépassements |
|---|---|---|---|---|---|
| A | T0 | 85 | 20 | 0.056 | 0 |
| A | T5 | 80 | 50 | 0.103 | 0 |
| A | T1 | 75 | 100 | 5025.468 | 121 |
| A | T9 | 10 | 1000 | 4833.585 | 10 |
| C | T8 | 70 | 250 | 14.422 | 0 |
| C | T9 | 10 | 1000 | 4840.351 | 10 |

Codes de sortie A, C, D : 2, 2, 2 (échéances manquées).

## Lecture

Seul C recevait le flot, mais tout tourne sur un cœur : le thread de réception de C
(SCHED_FIFO 84), le thread d'envoi des PONG (83) et le banc (82) passent devant T1 de A (75).
T1 a manqué 121 échéances, avec un temps de réponse de 5 s. T0 (85) n'a rien vu, ce qui
confirme que c'est bien la priorité qui décide. Aucun message n'est perdu : TCP freine, mais
trop tard pour les tâches critiques.

Correction : chaque thread de réception traite au plus `RESEAU_DEBIT_MAX` = 2 000 messages
par seconde, avec une rafale de 50 (algorithme GCRA). Au-delà, il dort au lieu de lire. Voir
`results/m7.md`, section 4 et section 6, pour le même banc rejoué avec le plafond.

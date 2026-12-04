# Chronologie : ia_coupee_2

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -5126,0 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -5126,0 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:05:00 | SIM | INJ | envoie evt-0001 FLIGHT_DELAY |
| 0,5 | 10:05:00 | A | T0 | recu evt-0001 FLIGHT_DELAY (transit 0.495 ms) vol=TU701 retard_min=20 passagers=240 correspondances=35 |
| 201,2 | 10:05:12 | C | T8 | DECISION TU701 (retard) : porte G12, risque — [repli (delai IA depasse)], PRIORITAIRE, bande IA 40, T8 200.498 ms, bout en bout 200.635 ms |
| 201,2 | 10:05:12 | D | T6 | TU701 attend un bus (bande 40), dernier bus utile a 10:58:10 |
| 201,2 | 10:05:12 | D | T6 | TU701 : bus B1 obtenu a 10:05:12 apres 0.0 min d'attente |
| 201,2 | 10:05:12 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G12, bus B1 vers G22 par G12>H>S1>G22 (7.9 min de marc |
| 5000,5 | 10:10:00 | SIM | INJ | envoie evt-0002 GATE_DOWN |
| 5000,8 | 10:10:00 | SIM | INJ | envoie evt-0003 QUEUE_LEVEL |
| 5000,9 | 10:10:00 | A | T0 | recu evt-0002 GATE_DOWN (transit 0.362 ms) porte=G12 cause=passerelle en panne |
| 5001,0 | 10:10:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 5001,0 | 10:10:00 | A | T5 | TU701 perd sa porte G12 : reaffectation demandee a C |
| 5001,2 | 10:10:00 | A | T4 | [thread 1] porte G15 reservee pour TU701 (la plus proche de G22) |
| 5021,2 | 10:10:01 | A | T0 | recu evt-0003 QUEUE_LEVEL (transit 0.081 ms) zone=S1 personnes=120 |
| 5201,7 | 10:10:12 | C | T8 | DECISION TU701 (porte_hs) : porte G15, risque — [repli (delai IA depasse)], PRIORITAIRE, bande IA 40, T8 200.613 ms, bout en bout 200.805 ms |
| 5201,8 | 10:10:12 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 5374,2 | 10:10:22 | C | T8 | attente a la securite : 12.0 min |
| 5374,4 | 10:10:22 | D | T2 | zone S1 : 120 personnes, attente 12.0 min publiee |
| 5574,6 | 10:10:34 | C | T8 | DECISION TU701 (file) : porte G15, risque — [repli (delai IA depasse)], PRIORITAIRE, bande IA 40, T8 200.383 ms, bout en bout 573.698 ms |
| 5574,7 | 10:10:34 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 6558,5 | 10:11:33 | C | NET | liaison avec A perdue |
| 6559,4 | 10:11:33 | D | NET | liaison avec A perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0001 | FLIGHT_DELAY | vol=TU701 retard_min=20 passagers=240 correspond | TU701 (retard) → G12, risque —, prioritaire | repli (delai IA depasse) | 200,6 | 201,2 | 200,7 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=120 | TU701 (porte_hs) → G15, risque —, prioritaire | repli (delai IA depasse) | 200,8 | 200,9 | 200,9 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=120 | TU701 (file) → G15, risque —, prioritaire | repli (delai IA depasse) | 573,7 | 573,8 | 573,8 | 750 | oui |

**3 / 3 décisions dans leur budget.**

![Chronologie](chronologie.png)


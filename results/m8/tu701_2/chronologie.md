# Chronologie : tu701_2

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -5291,4 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| -5208,5 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| 0,0 | 10:05:00 | SIM | INJ | envoie evt-0001 FLIGHT_DELAY |
| 0,4 | 10:05:00 | A | T0 | recu evt-0001 FLIGHT_DELAY (transit 0.360 ms) vol=TU701 retard_min=20 passagers=240 correspondances=35 |
| 7,6 | 10:05:00 | C | T8 | DECISION TU701 (retard) : porte G12, risque 0.538 [IA], PRIORITAIRE, bande IA 40, T8 7.081 ms, bout en bout 7.218 ms |
| 7,6 | 10:05:00 | D | T6 | TU701 attend un bus (bande 40), dernier bus utile a 10:58:10 |
| 7,6 | 10:05:00 | D | T6 | TU701 : bus B1 obtenu a 10:05:00 apres 0.0 min d'attente |
| 7,6 | 10:05:00 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G12, bus B1 vers G22 par G12>H>S1>G22 (7.9 min de marc |
| 5000,1 | 10:10:00 | SIM | INJ | envoie evt-0002 GATE_DOWN |
| 5000,4 | 10:10:00 | SIM | INJ | envoie evt-0003 QUEUE_LEVEL |
| 5000,5 | 10:10:00 | A | T0 | recu evt-0002 GATE_DOWN (transit 0.342 ms) porte=G12 cause=passerelle en panne |
| 5000,5 | 10:10:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 5000,5 | 10:10:00 | A | T5 | TU701 perd sa porte G12 : reaffectation demandee a C |
| 5000,7 | 10:10:00 | A | T4 | [thread 1] porte G15 reservee pour TU701 (la plus proche de G22) |
| 5007,8 | 10:10:00 | C | T8 | DECISION TU701 (porte_hs) : porte G15, risque 0.514 [IA], PRIORITAIRE, bande IA 40, T8 7.179 ms, bout en bout 7.339 ms |
| 5007,9 | 10:10:00 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 5020,7 | 10:10:01 | A | T0 | recu evt-0003 QUEUE_LEVEL (transit 0.071 ms) zone=S1 personnes=120 |
| 5208,8 | 10:10:12 | C | T8 | attente a la securite : 12.0 min |
| 5209,0 | 10:10:12 | D | T2 | zone S1 : 120 personnes, attente 12.0 min publiee |
| 5218,0 | 10:10:13 | C | T8 | DECISION TU701 (file) : porte G15, risque 0.844 [IA], PRIORITAIRE, bande IA 46, T8 9.201 ms, bout en bout 217.542 ms |
| 5218,1 | 10:10:13 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 6538,5 | 10:11:32 | C | NET | liaison avec A perdue |
| 6538,6 | 10:11:32 | D | NET | liaison avec A perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0001 | FLIGHT_DELAY | vol=TU701 retard_min=20 passagers=240 correspond | TU701 (retard) → G12, risque 0,538, prioritaire | IA | 7,2 | 7,6 | 7,3 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=120 | TU701 (porte_hs) → G15, risque 0,514, prioritaire | IA | 7,3 | 7,4 | 7,4 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=120 | TU701 (file) → G15, risque 0,844, prioritaire | IA | 217,5 | 217,6 | 217,6 | 750 | oui |

**3 / 3 décisions dans leur budget.**

![Chronologie](chronologie.png)


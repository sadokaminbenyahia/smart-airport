# Chronologie : tu701_4

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -5078,7 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -5078,6 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:05:00 | SIM | INJ | envoie evt-0001 FLIGHT_DELAY |
| 0,3 | 10:05:00 | A | T0 | recu evt-0001 FLIGHT_DELAY (transit 0.247 ms) vol=TU701 retard_min=20 passagers=240 correspondances=35 |
| 7,5 | 10:05:00 | C | T8 | DECISION TU701 (retard) : porte G12, risque 0.538 [IA], PRIORITAIRE, bande IA 40, T8 7.068 ms, bout en bout 7.269 ms |
| 7,6 | 10:05:00 | D | T6 | TU701 attend un bus (bande 40), dernier bus utile a 10:58:10 |
| 7,6 | 10:05:00 | D | T6 | TU701 : bus B1 obtenu a 10:05:00 apres 0.0 min d'attente |
| 7,6 | 10:05:00 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G12, bus B1 vers G22 par G12>H>S1>G22 (7.9 min de marc |
| 4995,8 | 10:10:00 | SIM | INJ | envoie evt-0002 GATE_DOWN |
| 4996,0 | 10:10:00 | SIM | INJ | envoie evt-0003 QUEUE_LEVEL |
| 4996,1 | 10:10:00 | A | T0 | recu evt-0002 GATE_DOWN (transit 0.269 ms) porte=G12 cause=passerelle en panne |
| 4996,2 | 10:10:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 4996,2 | 10:10:00 | A | T5 | TU701 perd sa porte G12 : reaffectation demandee a C |
| 4996,3 | 10:10:00 | A | T4 | [thread 1] porte G15 reservee pour TU701 (la plus proche de G22) |
| 5002,6 | 10:10:00 | C | T8 | DECISION TU701 (porte_hs) : porte G15, risque 0.514 [IA], PRIORITAIRE, bande IA 40, T8 6.295 ms, bout en bout 6.430 ms |
| 5002,6 | 10:10:00 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 5016,2 | 10:10:01 | A | T0 | recu evt-0003 QUEUE_LEVEL (transit 0.087 ms) zone=S1 personnes=120 |
| 5421,5 | 10:10:25 | C | T8 | attente a la securite : 12.0 min |
| 5421,6 | 10:10:25 | D | T2 | zone S1 : 120 personnes, attente 12.0 min publiee |
| 5428,3 | 10:10:25 | C | T8 | DECISION TU701 (file) : porte G15, risque 0.844 [IA], PRIORITAIRE, bande IA 46, T8 6.816 ms, bout en bout 432.176 ms |
| 5428,4 | 10:10:25 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 6550,1 | 10:11:33 | C | NET | liaison avec A perdue |
| 6550,2 | 10:11:32 | D | NET | liaison avec A perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0001 | FLIGHT_DELAY | vol=TU701 retard_min=20 passagers=240 correspond | TU701 (retard) → G12, risque 0,538, prioritaire | IA | 7,3 | 7,5 | 7,3 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=120 | TU701 (porte_hs) → G15, risque 0,514, prioritaire | IA | 6,4 | 6,5 | 6,5 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=120 | TU701 (file) → G15, risque 0,844, prioritaire | IA | 432,2 | 432,3 | 432,2 | 750 | oui |

**3 / 3 décisions dans leur budget.**

![Chronologie](chronologie.png)


# Chronologie : demo_prof_4

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -5099,0 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -5099,0 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:05:00 | SIM | INJ | envoie evt-0001 FLIGHT_DELAY |
| 0,5 | 10:05:00 | A | T0 | recu evt-0001 FLIGHT_DELAY (transit 0.500 ms) vol=TU701 retard_min=25 passagers=240 correspondances=35 |
| 10,1 | 10:05:00 | C | T8 | DECISION TU701 (retard) : porte G12, risque 0.849 [IA], PRIORITAIRE, bande IA 46, T8 9.429 ms, bout en bout 9.596 ms |
| 10,1 | 10:05:00 | D | T6 | TU701 attend un bus (bande 46), dernier bus utile a 10:58:10 |
| 10,1 | 10:05:00 | D | T6 | TU701 : bus B1 obtenu a 10:05:00 apres 0.0 min d'attente |
| 10,2 | 10:05:00 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G12, bus B1 vers G22 par G12>H>S1>G22 (7.9 min de marc |
| 2996,5 | 10:08:00 | SIM | INJ | envoie evt-0002 GATE_DOWN |
| 2996,9 | 10:08:00 | A | T0 | recu evt-0002 GATE_DOWN (transit 0.347 ms) porte=G12 cause=passerelle en panne |
| 2996,9 | 10:08:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 2996,9 | 10:08:00 | A | T5 | TU701 perd sa porte G12 : reaffectation demandee a C |
| 2997,1 | 10:08:00 | A | T4 | [thread 1] porte G15 reservee pour TU701 (la plus proche de G22) |
| 3003,6 | 10:08:00 | C | T8 | DECISION TU701 (porte_hs) : porte G15, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 6.620 ms, bout en bout 6.762 ms |
| 3003,7 | 10:08:00 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 4997,4 | 10:10:00 | SIM | INJ | envoie evt-0003 QUEUE_LEVEL |
| 4997,8 | 10:10:00 | A | T0 | recu evt-0003 QUEUE_LEVEL (transit 0.418 ms) zone=S1 personnes=150 |
| 5401,4 | 10:10:24 | C | T8 | attente a la securite : 15.0 min |
| 5401,5 | 10:10:24 | D | T2 | zone S1 : 150 personnes, attente 15.0 min publiee |
| 5409,8 | 10:10:24 | C | T8 | DECISION TU701 (file) : porte G15, risque 0.958 [IA], PRIORITAIRE, bande IA 48, T8 8.410 ms, bout en bout 411.990 ms |
| 5409,8 | 10:10:24 | D | T7 | NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G15, bus B1 vers G22 par G15>H>S1>G22 (6.4 min de marc |
| 6530,6 | 10:11:32 | C | NET | liaison avec A perdue |
| 6530,8 | 10:11:31 | D | NET | liaison avec A perdue |
| 6842,0 | 10:11:50 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0001 | FLIGHT_DELAY | vol=TU701 retard_min=25 passagers=240 correspond | TU701 (retard) → G12, risque 0,849, prioritaire | IA | 9,6 | 10,1 | 9,7 | 400 | oui |
| evt-0002 | GATE_DOWN | porte=G12 cause=passerelle en panne | TU701 (porte_hs) → G15, risque 0,835, prioritaire | IA | 6,8 | 7,1 | 6,8 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=150 | TU701 (file) → G15, risque 0,958, prioritaire | IA | 412,0 | 412,4 | 412,1 | 750 | oui |

**3 / 3 décisions dans leur budget.**

![Chronologie](chronologie.png)


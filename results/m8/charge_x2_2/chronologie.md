# Chronologie : charge_x2_2

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -575,5 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -575,5 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,4 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.362 ms) zone=S1 personnes=41 |
| 499,7 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 500,1 | 10:01:00 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.396 ms) zone=S1 personnes=41 |
| 566,3 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 566,6 | 10:01:04 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 0.296 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 573,5 | 10:01:04 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 6.703 ms, bout en bout 6.853 ms |
| 573,5 | 10:01:04 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 1000,0 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 1000,3 | 10:01:30 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 0.307 ms) zone=S1 personnes=69 |
| 1424,5 | 10:01:55 | C | T8 | attente a la securite : 6.9 min |
| 1424,5 | 10:01:55 | D | T2 | zone S1 : 69 personnes, attente 6.9 min publiee |
| 1428,9 | 10:01:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 4.441 ms, bout en bout 428.613 ms |
| 1429,0 | 10:01:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.9 min de |
| 1499,8 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 1500,0 | 10:02:00 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 0.176 ms) zone=S1 personnes=75 |
| 2000,4 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 2000,8 | 10:02:30 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 0.338 ms) zone=S1 personnes=111 |
| 2266,6 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 2266,9 | 10:02:46 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 0.259 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 2275,1 | 10:02:46 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.576 [IA], PRIORITAIRE, bande IA 41, T8 8.046 ms, bout en bout 8.202 ms |
| 2275,1 | 10:02:46 | D | T6 | TU712 attend un bus (bande 41), dernier bus utile a 11:05:50 |
| 2275,1 | 10:02:46 | D | T6 | TU712 : bus B1 obtenu a 10:02:47 apres 0.0 min d'attente |
| 2275,1 | 10:02:46 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2424,6 | 10:02:55 | C | T8 | attente a la securite : 11.1 min |
| 2424,7 | 10:02:55 | D | T2 | zone S1 : 111 personnes, attente 11.1 min publiee |
| 2430,7 | 10:02:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 6.114 ms, bout en bout 429.999 ms |
| 2430,8 | 10:02:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 11.1 min d |
| 2438,7 | 10:02:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.787 [IA], PRIORITAIRE, bande IA 45, T8 14.034 ms, bout en bout 437.919 ms |
| 2438,7 | 10:02:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2499,9 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 2500,4 | 10:03:00 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 0.373 ms) zone=S1 personnes=115 |
| 3000,4 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 3000,9 | 10:03:30 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 0.456 ms) zone=S1 personnes=149 |
| 3424,6 | 10:03:55 | C | T8 | attente a la securite : 14.9 min |
| 3424,7 | 10:03:55 | D | T2 | zone S1 : 149 personnes, attente 14.9 min publiee |
| 3431,9 | 10:03:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.068 [IA], normal, bande IA 31, T8 7.300 ms, bout en bout 431.019 ms |
| 3432,0 | 10:03:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.9 min d |
| 3440,4 | 10:03:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 15.829 ms, bout en bout 439.549 ms |
| 3440,5 | 10:03:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3500,1 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 3500,4 | 10:04:00 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 0.276 ms) zone=S1 personnes=145 |
| 3583,2 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 3583,7 | 10:04:05 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 0.458 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 3591,7 | 10:04:05 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.066 [IA], normal, bande IA 31, T8 7.783 ms, bout en bout 7.974 ms |
| 3591,7 | 10:04:05 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 4000,2 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 4000,5 | 10:04:30 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 0.274 ms) zone=S1 personnes=130 |
| 4424,5 | 10:04:55 | C | T8 | attente a la securite : 13.0 min |
| 4424,6 | 10:04:55 | D | T2 | zone S1 : 130 personnes, attente 13.0 min publiee |
| 4500,3 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 4500,8 | 10:05:00 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 0.385 ms) zone=S1 personnes=129 |
| 5000,2 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 5000,6 | 10:05:30 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 0.325 ms) zone=S1 personnes=86 |
| 5133,0 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 5133,3 | 10:05:38 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.244 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 5140,9 | 10:05:38 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 7.469 ms, bout en bout 7.619 ms |
| 5141,0 | 10:05:38 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 5424,8 | 10:05:55 | C | T8 | attente a la securite : 8.6 min |
| 5424,9 | 10:05:55 | D | T2 | zone S1 : 86 personnes, attente 8.6 min publiee |
| 5432,7 | 10:05:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 7.925 ms, bout en bout 432.139 ms |
| 5432,8 | 10:05:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 8.6 min de |
| 5441,8 | 10:05:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.669 [IA], PRIORITAIRE, bande IA 43, T8 17.077 ms, bout en bout 441.291 ms |
| 5442,0 | 10:05:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 5449,7 | 10:05:56 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.035 [IA], normal, bande IA 31, T8 24.953 ms, bout en bout 449.166 ms |
| 5449,8 | 10:05:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 8.6 mi |
| 5457,8 | 10:05:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 33.057 ms, bout en bout 457.270 ms |
| 5457,9 | 10:05:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 5500,1 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 5500,4 | 10:06:00 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 0.336 ms) zone=S1 personnes=88 |
| 5999,9 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 6000,1 | 10:06:30 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 0.180 ms) zone=S1 personnes=59 |
| 6424,6 | 10:06:55 | C | T8 | attente a la securite : 5.9 min |
| 6424,7 | 10:06:55 | D | T2 | zone S1 : 59 personnes, attente 5.9 min publiee |
| 6431,3 | 10:06:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 6.635 ms, bout en bout 431.120 ms |
| 6431,4 | 10:06:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 5.9 min de |
| 6438,8 | 10:06:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.477 [IA], PRIORITAIRE, bande IA 39, T8 14.187 ms, bout en bout 438.671 ms |
| 6438,9 | 10:06:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 6445,5 | 10:06:56 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 20.851 ms, bout en bout 445.335 ms |
| 6445,6 | 10:06:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 5.9 mi |
| 6452,0 | 10:06:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.020 [IA], normal, bande IA 30, T8 27.414 ms, bout en bout 451.899 ms |
| 6452,1 | 10:06:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 5.9 min de |
| 6499,8 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 6500,0 | 10:07:00 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 0.162 ms) zone=S1 personnes=55 |
| 6516,1 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 6520,1 | 10:07:01 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 0.263 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 6526,6 | 10:07:01 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.025 [IA], normal, bande IA 30, T8 6.314 ms, bout en bout 10.151 ms |
| 6526,7 | 10:07:01 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 6999,9 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 7000,4 | 10:07:30 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 0.368 ms) zone=S1 personnes=98 |
| 7424,5 | 10:07:55 | C | T8 | attente a la securite : 9.8 min |
| 7424,6 | 10:07:55 | D | T2 | zone S1 : 98 personnes, attente 9.8 min publiee |
| 7431,0 | 10:07:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 6.501 ms, bout en bout 430.722 ms |
| 7431,1 | 10:07:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.8 min de |
| 7437,9 | 10:07:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.755 [IA], PRIORITAIRE, bande IA 44, T8 13.380 ms, bout en bout 437.602 ms |
| 7438,0 | 10:07:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 7441,5 | 10:07:56 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.040 [IA], normal, bande IA 31, T8 16.948 ms, bout en bout 441.170 ms |
| 7441,6 | 10:07:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 9.8 mi |
| 7446,4 | 10:07:56 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 21.816 ms, bout en bout 446.037 ms |
| 7446,4 | 10:07:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.8 min de |
| 7455,1 | 10:07:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.028 [IA], normal, bande IA 31, T8 30.562 ms, bout en bout 454.784 ms |
| 7455,1 | 10:07:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 7500,1 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 7500,4 | 10:08:00 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 0.233 ms) zone=S1 personnes=95 |
| 8000,0 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 8000,4 | 10:08:30 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 0.317 ms) zone=S1 personnes=160 |
| 8249,5 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 8249,8 | 10:08:45 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 0.217 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 8256,7 | 10:08:45 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 6.806 ms, bout en bout 6.948 ms |
| 8256,8 | 10:08:45 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 8424,6 | 10:08:55 | C | T8 | attente a la securite : 16.0 min |
| 8424,7 | 10:08:55 | D | T2 | zone S1 : 160 personnes, attente 16.0 min publiee |
| 8430,9 | 10:08:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 6.321 ms, bout en bout 430.566 ms |
| 8431,0 | 10:08:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 16.0 min d |
| 8435,9 | 10:08:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.843 [IA], PRIORITAIRE, bande IA 46, T8 11.321 ms, bout en bout 435.565 ms |
| 8436,0 | 10:08:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 8439,8 | 10:08:56 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.055 [IA], normal, bande IA 31, T8 15.174 ms, bout en bout 439.418 ms |
| 8439,8 | 10:08:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 16.0 m |
| 8444,6 | 10:08:56 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 20.046 ms, bout en bout 444.290 ms |
| 8444,7 | 10:08:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 16.0 min d |
| 8448,5 | 10:08:56 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.034 [IA], normal, bande IA 31, T8 23.960 ms, bout en bout 448.204 ms |
| 8448,6 | 10:08:56 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 8452,4 | 10:08:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 27.777 ms, bout en bout 452.021 ms |
| 8452,4 | 10:08:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 8499,6 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 8499,8 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 8499,8 | 10:09:00 | A | T0 | recu evt-0024 GATE_DOWN (transit 0.186 ms) porte=G12 cause=panne |
| 8499,8 | 10:09:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 8499,8 | 10:09:00 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 8500,0 | 10:09:00 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 8505,5 | 10:09:00 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 5.635 ms, bout en bout 5.772 ms |
| 8505,6 | 10:09:00 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 8520,0 | 10:09:01 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 0.045 ms) zone=S1 personnes=156 |
| 8999,7 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 8999,8 | 10:09:30 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 0.146 ms) zone=S1 personnes=125 |
| 9424,7 | 10:09:55 | C | T8 | attente a la securite : 12.5 min |
| 9424,8 | 10:09:55 | D | T2 | zone S1 : 125 personnes, attente 12.5 min publiee |
| 9434,3 | 10:09:56 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 9.534 ms, bout en bout 434.396 ms |
| 9434,4 | 10:09:56 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 12.5 min d |
| 9442,8 | 10:09:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.811 [IA], PRIORITAIRE, bande IA 45, T8 18.054 ms, bout en bout 442.916 ms |
| 9442,9 | 10:09:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 9449,2 | 10:09:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 24.470 ms, bout en bout 449.331 ms |
| 9449,2 | 10:09:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.5 m |
| 9454,1 | 10:09:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.033 [IA], normal, bande IA 31, T8 29.395 ms, bout en bout 454.257 ms |
| 9454,2 | 10:09:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.5 min d |
| 9465,7 | 10:09:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 40.971 ms, bout en bout 465.833 ms |
| 9465,7 | 10:09:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 9470,5 | 10:09:58 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 45.784 ms, bout en bout 470.645 ms |
| 9470,5 | 10:09:58 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 9499,9 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 9500,3 | 10:10:00 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 0.284 ms) zone=S1 personnes=116 |
| 9549,5 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 9549,9 | 10:10:03 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 0.316 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 9554,7 | 10:10:03 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.031 [IA], normal, bande IA 31, T8 4.743 ms, bout en bout 4.873 ms |
| 9554,8 | 10:10:03 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 10000,1 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 10000,5 | 10:10:30 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 0.361 ms) zone=S1 personnes=44 |
| 10424,8 | 10:10:55 | C | T8 | attente a la securite : 4.4 min |
| 10424,9 | 10:10:55 | D | T2 | zone S1 : 44 personnes, attente 4.4 min publiee |
| 10432,0 | 10:10:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.048 [IA], normal, bande IA 31, T8 7.274 ms, bout en bout 431.559 ms |
| 10432,1 | 10:10:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.4 min de |
| 10438,7 | 10:10:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.439 [IA], PRIORITAIRE, bande IA 38, T8 13.949 ms, bout en bout 438.233 ms |
| 10438,8 | 10:10:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 10443,2 | 10:10:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.024 [IA], normal, bande IA 30, T8 18.489 ms, bout en bout 442.774 ms |
| 10443,3 | 10:10:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 4.4 mi |
| 10449,3 | 10:10:56 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 24.513 ms, bout en bout 448.797 ms |
| 10449,3 | 10:10:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 4.4 min de |
| 10453,7 | 10:10:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.026 [IA], normal, bande IA 30, T8 28.960 ms, bout en bout 453.244 ms |
| 10453,8 | 10:10:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 4 |
| 10458,8 | 10:10:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.043 [IA], normal, bande IA 31, T8 34.009 ms, bout en bout 458.293 ms |
| 10458,8 | 10:10:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 4. |
| 10464,1 | 10:10:57 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 39.306 ms, bout en bout 463.591 ms |
| 10464,1 | 10:10:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 10500,1 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 10500,5 | 10:11:00 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 0.389 ms) zone=S1 personnes=40 |
| 11000,4 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 11000,8 | 10:11:30 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 0.411 ms) zone=S1 personnes=65 |
| 11149,8 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 11150,0 | 10:11:39 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 0.176 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 11154,1 | 10:11:39 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.087 [IA], normal, bande IA 32, T8 4.096 ms, bout en bout 4.186 ms |
| 11154,2 | 10:11:39 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 11425,0 | 10:11:55 | C | T8 | attente a la securite : 6.5 min |
| 11425,1 | 10:11:55 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 11432,5 | 10:11:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 7.545 ms, bout en bout 431.738 ms |
| 11432,6 | 10:11:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 11439,5 | 10:11:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.520 [IA], PRIORITAIRE, bande IA 40, T8 14.576 ms, bout en bout 438.769 ms |
| 11439,6 | 10:11:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 11445,7 | 10:11:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 20.753 ms, bout en bout 444.947 ms |
| 11445,8 | 10:11:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 6.5 mi |
| 11450,2 | 10:11:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 25.251 ms, bout en bout 449.445 ms |
| 11450,3 | 10:11:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 6.5 min de |
| 11455,0 | 10:11:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 30.069 ms, bout en bout 454.262 ms |
| 11455,1 | 10:11:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 6 |
| 11460,4 | 10:11:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 35.419 ms, bout en bout 459.613 ms |
| 11460,5 | 10:11:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 6. |
| 11465,0 | 10:11:57 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 40.066 ms, bout en bout 464.260 ms |
| 11465,1 | 10:11:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 11471,5 | 10:11:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.077 [IA], normal, bande IA 31, T8 46.522 ms, bout en bout 470.715 ms |
| 11471,5 | 10:11:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 11499,8 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 11500,0 | 10:12:00 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.173 ms) zone=S1 personnes=71 |
| 11616,4 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 11616,8 | 10:12:07 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 0.324 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 11623,9 | 10:12:07 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 7.035 ms, bout en bout 7.153 ms |
| 11624,0 | 10:12:07 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 12000,0 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 12000,3 | 10:12:30 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 0.332 ms) zone=S1 personnes=115 |
| 12424,8 | 10:12:55 | C | T8 | attente a la securite : 11.5 min |
| 12424,9 | 10:12:55 | D | T2 | zone S1 : 115 personnes, attente 11.5 min publiee |
| 12432,5 | 10:12:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.054 [IA], normal, bande IA 31, T8 7.723 ms, bout en bout 432.165 ms |
| 12432,6 | 10:12:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 11.5 min d |
| 12440,0 | 10:12:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.955 [IA], PRIORITAIRE, bande IA 48, T8 15.277 ms, bout en bout 439.719 ms |
| 12440,2 | 10:12:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 12446,6 | 10:12:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.033 [IA], normal, bande IA 31, T8 21.854 ms, bout en bout 446.296 ms |
| 12446,7 | 10:12:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 11.5 m |
| 12450,7 | 10:12:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.034 [IA], normal, bande IA 31, T8 25.981 ms, bout en bout 450.423 ms |
| 12450,8 | 10:12:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.5 min d |
| 12454,9 | 10:12:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 30.177 ms, bout en bout 454.619 ms |
| 12455,0 | 10:12:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 12458,8 | 10:12:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.039 [IA], normal, bande IA 31, T8 34.054 ms, bout en bout 458.496 ms |
| 12458,9 | 10:12:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 12463,2 | 10:12:57 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.035 [IA], normal, bande IA 31, T8 38.393 ms, bout en bout 462.835 ms |
| 12463,2 | 10:12:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 12467,3 | 10:12:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.138 [IA], normal, bande IA 33, T8 42.554 ms, bout en bout 466.996 ms |
| 12467,3 | 10:12:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 12500,1 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 12500,3 | 10:13:00 | A | T0 | recu evt-0036 GATE_DOWN (transit 0.241 ms) porte=G33 cause=panne |
| 12500,3 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 12500,4 | 10:13:00 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 12500,4 | 10:13:00 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 12500,6 | 10:13:00 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 12507,1 | 10:13:00 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.035 [IA], normal, bande IA 31, T8 6.557 ms, bout en bout 6.806 ms |
| 12507,2 | 10:13:00 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 12520,5 | 10:13:01 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 0.074 ms) zone=S1 personnes=114 |
| 12566,2 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 12566,5 | 10:13:04 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 0.276 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 12571,8 | 10:13:04 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.040 [IA], normal, bande IA 31, T8 5.226 ms, bout en bout 5.327 ms |
| 12571,9 | 10:13:04 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 12666,2 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 12666,6 | 10:13:10 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 0.326 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 12672,9 | 10:13:10 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 6.134 ms, bout en bout 6.288 ms |
| 12672,9 | 10:13:10 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 12999,9 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 13000,2 | 10:13:30 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 0.252 ms) zone=S1 personnes=151 |
| 13424,7 | 10:13:55 | C | T8 | attente a la securite : 15.1 min |
| 13424,8 | 10:13:55 | D | T2 | zone S1 : 151 personnes, attente 15.1 min publiee |
| 13432,8 | 10:13:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.067 [IA], normal, bande IA 31, T8 8.139 ms, bout en bout 432.670 ms |
| 13433,0 | 10:13:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 15.1 min d |
| 13440,4 | 10:13:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.945 [IA], PRIORITAIRE, bande IA 48, T8 15.710 ms, bout en bout 440.241 ms |
| 13440,5 | 10:13:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 13447,2 | 10:13:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.049 [IA], normal, bande IA 31, T8 22.568 ms, bout en bout 447.099 ms |
| 13447,3 | 10:13:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 15.1 m |
| 13452,9 | 10:13:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 28.267 ms, bout en bout 452.798 ms |
| 13453,0 | 10:13:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 15.1 min d |
| 13457,4 | 10:13:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 32.697 ms, bout en bout 457.228 ms |
| 13457,4 | 10:13:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 13463,3 | 10:13:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.074 [IA], normal, bande IA 31, T8 38.658 ms, bout en bout 463.189 ms |
| 13463,4 | 10:13:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 15 |
| 13467,9 | 10:13:58 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.050 [IA], normal, bande IA 31, T8 43.193 ms, bout en bout 467.724 ms |
| 13467,9 | 10:13:58 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 15.1 min d |
| 13472,7 | 10:13:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.129 [IA], normal, bande IA 32, T8 48.033 ms, bout en bout 472.564 ms |
| 13472,8 | 10:13:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 13477,3 | 10:13:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.041 [IA], normal, bande IA 31, T8 52.637 ms, bout en bout 477.168 ms |
| 13477,3 | 10:13:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 13500,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 13500,2 | 10:14:00 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 0.213 ms) zone=S1 personnes=145 |
| 14000,1 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 14000,4 | 10:14:30 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 0.236 ms) zone=S1 personnes=129 |
| 14249,7 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 14250,0 | 10:14:45 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 0.234 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 14256,9 | 10:14:45 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.340 [IA], PRIORITAIRE, bande IA 36, T8 6.763 ms, bout en bout 6.885 ms |
| 14256,9 | 10:14:45 | D | T6 | TU720 attend un bus (bande 36), dernier bus utile a 11:37:10 |
| 14256,9 | 10:14:45 | D | T6 | TU720 : bus B2 obtenu a 10:14:45 apres 0.0 min d'attente |
| 14256,9 | 10:14:45 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 14424,7 | 10:14:55 | C | T8 | attente a la securite : 12.9 min |
| 14424,8 | 10:14:55 | D | T2 | zone S1 : 129 personnes, attente 12.9 min publiee |
| 14432,4 | 10:14:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.049 [IA], normal, bande IA 31, T8 7.764 ms, bout en bout 432.098 ms |
| 14432,5 | 10:14:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 12.9 min d |
| 14439,2 | 10:14:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.949 [IA], PRIORITAIRE, bande IA 48, T8 14.558 ms, bout en bout 438.891 ms |
| 14439,3 | 10:14:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 14445,7 | 10:14:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 21.014 ms, bout en bout 445.348 ms |
| 14445,8 | 10:14:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.9 m |
| 14450,4 | 10:14:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 25.732 ms, bout en bout 450.065 ms |
| 14450,5 | 10:14:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.9 min d |
| 14454,4 | 10:14:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.026 [IA], normal, bande IA 31, T8 29.718 ms, bout en bout 454.052 ms |
| 14454,5 | 10:14:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 14458,8 | 10:14:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.045 [IA], normal, bande IA 31, T8 34.090 ms, bout en bout 458.424 ms |
| 14458,8 | 10:14:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 14462,8 | 10:14:57 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.033 [IA], normal, bande IA 31, T8 38.165 ms, bout en bout 462.498 ms |
| 14462,9 | 10:14:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 12.9 min d |
| 14466,5 | 10:14:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.069 [IA], normal, bande IA 31, T8 41.851 ms, bout en bout 466.185 ms |
| 14466,6 | 10:14:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 14470,0 | 10:14:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 45.285 ms, bout en bout 469.618 ms |
| 14470,0 | 10:14:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 14474,8 | 10:14:58 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.230 [IA], normal, bande IA 34, T8 50.149 ms, bout en bout 474.483 ms |
| 14474,8 | 10:14:58 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 14499,7 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 14499,9 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 14500,0 | 10:15:00 | A | T0 | recu evt-0044 GATE_RELEASE (transit 0.294 ms) porte=G12 cause=reparee |
| 14500,0 | 10:15:00 | A | T0 | porte G12 liberee |
| 14520,0 | 10:15:01 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 0.082 ms) zone=S1 personnes=130 |
| 14999,9 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 15000,1 | 10:15:30 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 0.171 ms) zone=S1 personnes=93 |
| 15424,6 | 10:15:55 | C | T8 | attente a la securite : 9.3 min |
| 15424,6 | 10:15:55 | D | T2 | zone S1 : 93 personnes, attente 9.3 min publiee |
| 15430,6 | 10:15:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.048 [IA], normal, bande IA 31, T8 6.094 ms, bout en bout 430.554 ms |
| 15430,7 | 10:15:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.3 min de |
| 15438,2 | 10:15:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.969 [IA], PRIORITAIRE, bande IA 48, T8 13.686 ms, bout en bout 438.147 ms |
| 15438,3 | 10:15:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 15444,7 | 10:15:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.025 [IA], normal, bande IA 30, T8 20.108 ms, bout en bout 444.568 ms |
| 15444,7 | 10:15:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.3 mi |
| 15449,7 | 10:15:56 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.029 [IA], normal, bande IA 31, T8 25.102 ms, bout en bout 449.563 ms |
| 15449,7 | 10:15:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.3 min de |
| 15454,0 | 10:15:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.022 [IA], normal, bande IA 30, T8 29.432 ms, bout en bout 453.893 ms |
| 15454,0 | 10:15:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 15457,8 | 10:15:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.033 [IA], normal, bande IA 31, T8 33.251 ms, bout en bout 457.711 ms |
| 15457,9 | 10:15:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 15461,5 | 10:15:57 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 36.974 ms, bout en bout 461.435 ms |
| 15461,6 | 10:15:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 9.3 min de |
| 15465,6 | 10:15:57 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.058 [IA], normal, bande IA 31, T8 41.028 ms, bout en bout 465.488 ms |
| 15465,6 | 10:15:57 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 15469,9 | 10:15:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.034 [IA], normal, bande IA 31, T8 45.329 ms, bout en bout 469.790 ms |
| 15469,9 | 10:15:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 15473,7 | 10:15:58 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.181 [IA], normal, bande IA 33, T8 49.113 ms, bout en bout 473.573 ms |
| 15473,7 | 10:15:58 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 15500,0 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 15500,4 | 10:16:00 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 0.374 ms) zone=S1 personnes=88 |
| 15833,3 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 15833,6 | 10:16:20 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 0.277 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 15840,1 | 10:16:20 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.690 [IA], PRIORITAIRE, bande IA 43, T8 6.340 ms, bout en bout 6.458 ms |
| 15840,1 | 10:16:20 | D | T6 | TU721 attend un bus (bande 43), dernier bus utile a 11:34:44 |
| 15840,1 | 10:16:20 | D | T6 | TU721 : bus B3 obtenu a 10:16:20 apres 0.0 min d'attente |
| 15840,1 | 10:16:20 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 15999,5 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 15999,7 | 10:16:30 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 0.156 ms) zone=S1 personnes=65 |
| 16424,5 | 10:16:55 | C | T8 | attente a la securite : 6.5 min |
| 16424,6 | 10:16:55 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 16430,9 | 10:16:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 6.368 ms, bout en bout 431.193 ms |
| 16431,0 | 10:16:55 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 16439,5 | 10:16:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 14.947 ms, bout en bout 439.772 ms |
| 16439,6 | 10:16:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 16444,1 | 10:16:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 19.529 ms, bout en bout 444.354 ms |
| 16444,1 | 10:16:56 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 6.5 mi |
| 16448,4 | 10:16:56 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 23.851 ms, bout en bout 448.676 ms |
| 16448,5 | 10:16:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 6.5 min de |
| 16452,3 | 10:16:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 27.814 ms, bout en bout 452.639 ms |
| 16452,4 | 10:16:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 6 |
| 16456,5 | 10:16:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 31.965 ms, bout en bout 456.790 ms |
| 16456,6 | 10:16:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 6. |
| 16460,5 | 10:16:57 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.026 [IA], normal, bande IA 31, T8 35.994 ms, bout en bout 460.819 ms |
| 16460,6 | 10:16:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 6.5 min de |
| 16464,6 | 10:16:57 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.044 [IA], normal, bande IA 31, T8 40.051 ms, bout en bout 464.876 ms |
| 16464,6 | 10:16:57 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 16468,8 | 10:16:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.032 [IA], normal, bande IA 31, T8 44.248 ms, bout en bout 469.073 ms |
| 16468,9 | 10:16:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 16473,5 | 10:16:58 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.107 [IA], normal, bande IA 32, T8 48.943 ms, bout en bout 473.768 ms |
| 16473,6 | 10:16:58 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 16478,5 | 10:16:58 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.610 [IA], PRIORITAIRE, bande IA 42, T8 54.009 ms, bout en bout 478.834 ms |
| 16478,6 | 10:16:58 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 16499,7 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 16499,9 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 16499,9 | 10:17:00 | A | T0 | recu evt-0050 GATE_RELEASE (transit 0.180 ms) porte=G33 cause=reparee |
| 16499,9 | 10:17:00 | A | T0 | porte G33 liberee |
| 16520,0 | 10:17:01 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 0.046 ms) zone=S1 personnes=65 |
| 16682,8 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 16683,1 | 10:17:11 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 0.234 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 16690,1 | 10:17:11 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.473 [IA], PRIORITAIRE, bande IA 39, T8 6.859 ms, bout en bout 6.978 ms |
| 16690,1 | 10:17:11 | D | T6 | TU713 attend un bus (bande 39), dernier bus utile a 11:35:06 |
| 16690,1 | 10:17:11 | D | T6 | TU713 : bus B4 obtenu a 10:17:11 apres 0.0 min d'attente |
| 16690,1 | 10:17:11 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 16999,4 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 16999,7 | 10:17:30 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 0.269 ms) zone=S1 personnes=96 |
| 17049,5 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 17049,8 | 10:17:33 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 0.258 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 17057,3 | 10:17:33 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.269 [IA], normal, bande IA 35, T8 7.437 ms, bout en bout 7.565 ms |
| 17057,4 | 10:17:33 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.6 min de |
| 17183,2 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 17183,7 | 10:17:41 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 0.430 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 17191,8 | 10:17:41 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.767 [IA], PRIORITAIRE, bande IA 45, T8 7.975 ms, bout en bout 8.150 ms |
| 17191,8 | 10:17:41 | D | T6 | TU722 attend un bus (bande 45), dernier bus utile a 11:42:12 |
| 17191,8 | 10:17:41 | D | T6 | TU722 : bus B5 obtenu a 10:17:42 apres 0.0 min d'attente |
| 17191,8 | 10:17:41 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 17424,7 | 10:17:55 | C | T8 | attente a la securite : 9.6 min |
| 17424,9 | 10:17:55 | D | T2 | zone S1 : 96 personnes, attente 9.6 min publiee |
| 17432,6 | 10:17:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.342 [IA], PRIORITAIRE, bande IA 36, T8 7.843 ms, bout en bout 432.854 ms |
| 17432,7 | 10:17:55 | D | T6 | TU711 attend un bus (bande 36), dernier bus utile a 11:46:06 |
| 17441,4 | 10:17:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.971 [IA], PRIORITAIRE, bande IA 48, T8 16.661 ms, bout en bout 441.672 ms |
| 17441,5 | 10:17:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 17448,1 | 10:17:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.614 [IA], PRIORITAIRE, bande IA 42, T8 23.412 ms, bout en bout 448.423 ms |
| 17448,3 | 10:17:56 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 17453,1 | 10:17:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 28.390 ms, bout en bout 453.401 ms |
| 17453,2 | 10:17:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.6 min de |
| 17457,6 | 10:17:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.025 [IA], normal, bande IA 30, T8 32.908 ms, bout en bout 457.920 ms |
| 17457,7 | 10:17:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 17461,8 | 10:17:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.033 [IA], normal, bande IA 31, T8 37.026 ms, bout en bout 462.037 ms |
| 17461,8 | 10:17:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 17465,9 | 10:17:57 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 41.119 ms, bout en bout 466.130 ms |
| 17465,9 | 10:17:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 9.6 min de |
| 17469,4 | 10:17:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.061 [IA], normal, bande IA 31, T8 44.679 ms, bout en bout 469.690 ms |
| 17469,5 | 10:17:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 17472,9 | 10:17:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.038 [IA], normal, bande IA 31, T8 48.166 ms, bout en bout 473.177 ms |
| 17472,9 | 10:17:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 17476,4 | 10:17:58 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.198 [IA], normal, bande IA 34, T8 51.641 ms, bout en bout 476.652 ms |
| 17476,5 | 10:17:58 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 17480,6 | 10:17:58 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.706 [IA], PRIORITAIRE, bande IA 43, T8 55.896 ms, bout en bout 480.907 ms |
| 17480,7 | 10:17:58 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 17484,4 | 10:17:59 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.828 [IA], PRIORITAIRE, bande IA 46, T8 59.708 ms, bout en bout 484.719 ms |
| 17484,5 | 10:17:59 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 17499,9 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 17500,4 | 10:18:00 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 0.442 ms) zone=S1 personnes=102 |
| 18000,1 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 18000,3 | 10:18:30 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 0.253 ms) zone=S1 personnes=161 |
| 18424,7 | 10:18:55 | C | T8 | attente a la securite : 16.1 min |
| 18424,8 | 10:18:55 | D | T2 | zone S1 : 161 personnes, attente 16.1 min publiee |
| 18432,1 | 10:18:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.559 [IA], PRIORITAIRE, bande IA 41, T8 7.373 ms, bout en bout 431.785 ms |
| 18439,8 | 10:18:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.946 [IA], PRIORITAIRE, bande IA 48, T8 15.032 ms, bout en bout 439.444 ms |
| 18439,9 | 10:18:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 18446,6 | 10:18:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.727 [IA], PRIORITAIRE, bande IA 44, T8 21.874 ms, bout en bout 446.286 ms |
| 18446,7 | 10:18:56 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 18452,5 | 10:18:57 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 27.738 ms, bout en bout 452.150 ms |
| 18452,5 | 10:18:57 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 16.1 min d |
| 18456,4 | 10:18:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.034 [IA], normal, bande IA 31, T8 31.688 ms, bout en bout 456.100 ms |
| 18456,6 | 10:18:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 18460,1 | 10:18:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 35.378 ms, bout en bout 459.790 ms |
| 18460,2 | 10:18:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 18464,2 | 10:18:57 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.035 [IA], normal, bande IA 31, T8 39.516 ms, bout en bout 463.928 ms |
| 18464,3 | 10:18:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 16.1 min d |
| 18468,1 | 10:18:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.146 [IA], normal, bande IA 33, T8 43.365 ms, bout en bout 467.778 ms |
| 18468,2 | 10:18:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 18472,4 | 10:18:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 47.667 ms, bout en bout 472.079 ms |
| 18472,5 | 10:18:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 18476,0 | 10:18:58 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.370 [IA], PRIORITAIRE, bande IA 37, T8 51.234 ms, bout en bout 475.646 ms |
| 18476,0 | 10:18:58 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 18479,6 | 10:18:58 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.845 [IA], PRIORITAIRE, bande IA 46, T8 54.889 ms, bout en bout 479.302 ms |
| 18479,7 | 10:18:58 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 18483,9 | 10:18:59 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.890 [IA], PRIORITAIRE, bande IA 47, T8 59.130 ms, bout en bout 483.543 ms |
| 18483,9 | 10:18:59 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 18500,1 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 18500,4 | 10:19:00 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 0.316 ms) zone=S1 personnes=155 |
| 19000,1 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 19000,5 | 10:19:30 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 0.383 ms) zone=S1 personnes=116 |
| 19424,6 | 10:19:55 | C | T8 | attente a la securite : 11.6 min |
| 19424,8 | 10:19:55 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 19431,5 | 10:19:55 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 6.841 ms, bout en bout 431.009 ms |
| 19436,6 | 10:19:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 11.993 ms, bout en bout 436.161 ms |
| 19436,7 | 10:19:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 19441,5 | 10:19:56 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 16.893 ms, bout en bout 441.062 ms |
| 19441,7 | 10:19:56 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 19446,9 | 10:19:56 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 22.230 ms, bout en bout 446.398 ms |
| 19446,9 | 10:19:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 19453,2 | 10:19:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 28.565 ms, bout en bout 452.734 ms |
| 19453,4 | 10:19:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 19458,1 | 10:19:57 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 33.436 ms, bout en bout 457.604 ms |
| 19458,2 | 10:19:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 19462,9 | 10:19:57 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 38.315 ms, bout en bout 462.484 ms |
| 19463,0 | 10:19:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 19467,7 | 10:19:58 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 43.085 ms, bout en bout 467.253 ms |
| 19467,8 | 10:19:58 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 19472,6 | 10:19:58 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 47.999 ms, bout en bout 472.167 ms |
| 19472,8 | 10:19:58 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 19477,3 | 10:19:58 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 52.713 ms, bout en bout 476.881 ms |
| 19477,4 | 10:19:58 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 19482,9 | 10:19:58 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 58.287 ms, bout en bout 482.455 ms |
| 19483,1 | 10:19:58 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 19487,9 | 10:19:59 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 63.266 ms, bout en bout 487.435 ms |
| 19488,0 | 10:19:59 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 20548,2 | 10:21:02 | C | NET | liaison avec A perdue |
| 20548,4 | 10:21:02 | D | NET | liaison avec A perdue |
| 20857,1 | 10:21:21 | D | NET | liaison avec C perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 6,9 | 7,2 | 6,9 | 400 | oui |
| evt-0004 | QUEUE_LEVEL | zone=S1 personnes=69 | TU711 (file) → G10, risque 0,043, normal | IA | 428,6 | 428,9 | 428,7 | 750 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,576, prioritaire | IA | 8,2 | 8,5 | 8,3 | 400 | oui |
| evt-0006 | QUEUE_LEVEL | zone=S1 personnes=111 | TU711 (file) → G10, risque 0,051, normal | IA | 430,0 | 430,4 | 430,1 | 750 | oui |
| evt-0006 | QUEUE_LEVEL | zone=S1 personnes=111 | TU712 (file) → G11, risque 0,787, prioritaire | IA | 437,9 | 438,3 | 438,0 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU711 (file) → G10, risque 0,068, normal | IA | 431,0 | 431,5 | 431,2 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU712 (file) → G11, risque 0,835, prioritaire | IA | 439,5 | 440,0 | 439,6 | 750 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,066, normal | IA | 8,0 | 8,5 | 8,1 | 400 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,032, normal | IA | 7,6 | 7,9 | 7,7 | 400 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU711 (file) → G10, risque 0,044, normal | IA | 432,1 | 432,5 | 432,3 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU712 (file) → G11, risque 0,669, prioritaire | IA | 441,3 | 441,6 | 441,5 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU713 (file) → G12, risque 0,035, normal | IA | 449,2 | 449,5 | 449,3 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU714 (file) → G30, risque 0,026, normal | IA | 457,3 | 457,6 | 457,3 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU711 (file) → G10, risque 0,044, normal | IA | 431,1 | 431,3 | 431,2 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU712 (file) → G11, risque 0,477, prioritaire | IA | 438,7 | 438,9 | 438,8 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU713 (file) → G12, risque 0,037, normal | IA | 445,3 | 445,5 | 445,4 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU714 (file) → G30, risque 0,020, normal | IA | 451,9 | 452,1 | 452,0 | 750 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,025, normal | IA | 10,2 | 10,5 | 10,3 | 400 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU711 (file) → G10, risque 0,051, normal | IA | 430,7 | 431,1 | 430,8 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU712 (file) → G11, risque 0,755, prioritaire | IA | 437,6 | 438,0 | 437,7 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU713 (file) → G12, risque 0,040, normal | IA | 441,2 | 441,5 | 441,3 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU714 (file) → G30, risque 0,032, normal | IA | 446,0 | 446,4 | 446,1 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU715 (file) → G31, risque 0,028, normal | IA | 454,8 | 455,2 | 454,8 | 750 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,038, normal | IA | 6,9 | 7,2 | 7,0 | 400 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU711 (file) → G10, risque 0,044, normal | IA | 430,6 | 430,9 | 430,7 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU712 (file) → G11, risque 0,843, prioritaire | IA | 435,6 | 435,9 | 435,7 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU713 (file) → G12, risque 0,055, normal | IA | 439,4 | 439,7 | 439,5 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU714 (file) → G30, risque 0,030, normal | IA | 444,3 | 444,6 | 444,4 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU715 (file) → G31, risque 0,034, normal | IA | 448,2 | 448,5 | 448,3 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU716 (file) → G32, risque 0,049, normal | IA | 452,0 | 452,3 | 452,1 | 750 | oui |
| evt-0024 | GATE_DOWN | porte=G12 cause=panne | TU713 (porte_hs) → G15, risque 0,031, normal | IA | 5,8 | 6,0 | 5,8 | 400 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU711 (file) → G10, risque 0,051, normal | IA | 434,4 | 434,6 | 434,6 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU712 (file) → G11, risque 0,811, prioritaire | IA | 442,9 | 443,1 | 443,0 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU713 (file) → G15, risque 0,031, normal | IA | 449,3 | 449,5 | 449,4 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU714 (file) → G30, risque 0,033, normal | IA | 454,3 | 454,4 | 454,3 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU715 (file) → G31, risque 0,030, normal | IA | 465,8 | 466,0 | 465,9 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU716 (file) → G32, risque 0,049, normal | IA | 470,6 | 470,8 | 470,7 | 750 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,031, normal | IA | 4,9 | 5,2 | 4,9 | 400 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU711 (file) → G10, risque 0,048, normal | IA | 431,6 | 431,9 | 431,7 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU712 (file) → G11, risque 0,439, prioritaire | IA | 438,2 | 438,6 | 438,3 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU713 (file) → G15, risque 0,024, normal | IA | 442,8 | 443,1 | 442,8 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU714 (file) → G30, risque 0,026, normal | IA | 448,8 | 449,2 | 448,9 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU715 (file) → G31, risque 0,026, normal | IA | 453,2 | 453,6 | 453,3 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU716 (file) → G32, risque 0,043, normal | IA | 458,3 | 458,7 | 458,4 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU717 (file) → G33, risque 0,023, normal | IA | 463,6 | 464,0 | 463,6 | 750 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,087, normal | IA | 4,2 | 4,4 | 4,2 | 400 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 431,7 | 432,2 | 431,9 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,520, prioritaire | IA | 438,8 | 439,2 | 438,9 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 444,9 | 445,4 | 445,0 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 449,4 | 449,9 | 449,5 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 454,3 | 454,7 | 454,3 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 459,6 | 460,0 | 459,7 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G33, risque 0,023, normal | IA | 464,3 | 464,7 | 464,4 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU718 (file) → G34, risque 0,077, normal | IA | 470,7 | 471,1 | 470,8 | 750 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,952, prioritaire | IA | 7,2 | 7,5 | 7,2 | 400 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU711 (file) → G10, risque 0,054, normal | IA | 432,2 | 432,5 | 432,3 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU712 (file) → G11, risque 0,955, prioritaire | IA | 439,7 | 440,1 | 439,9 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU713 (file) → G15, risque 0,033, normal | IA | 446,3 | 446,6 | 446,4 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU714 (file) → G30, risque 0,034, normal | IA | 450,4 | 450,8 | 450,5 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU715 (file) → G31, risque 0,033, normal | IA | 454,6 | 455,0 | 454,7 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU716 (file) → G32, risque 0,039, normal | IA | 458,5 | 458,8 | 458,6 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU717 (file) → G33, risque 0,035, normal | IA | 462,8 | 463,2 | 462,9 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU718 (file) → G34, risque 0,138, normal | IA | 467,0 | 467,3 | 467,0 | 750 | oui |
| evt-0036 | GATE_DOWN | porte=G33 cause=panne | TU717 (porte_hs) → G18, risque 0,035, normal | IA | 6,8 | 7,1 | 6,9 | 400 | oui |
| evt-0038 | FLIGHT_DELAY | vol=TU719 retard_min=10 passagers=150 correspond | TU719 (retard) → G35, risque 0,040, normal | IA | 5,3 | 5,6 | 5,4 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,075, normal | IA | 6,3 | 6,6 | 6,3 | 400 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU711 (file) → G10, risque 0,067, normal | IA | 432,7 | 432,9 | 432,8 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU712 (file) → G11, risque 0,945, prioritaire | IA | 440,2 | 440,5 | 440,4 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU713 (file) → G15, risque 0,049, normal | IA | 447,1 | 447,4 | 447,2 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU714 (file) → G30, risque 0,047, normal | IA | 452,8 | 453,1 | 452,9 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU715 (file) → G31, risque 0,033, normal | IA | 457,2 | 457,5 | 457,3 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU716 (file) → G32, risque 0,074, normal | IA | 463,2 | 463,5 | 463,3 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU717 (file) → G18, risque 0,050, normal | IA | 467,7 | 468,0 | 467,8 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU718 (file) → G34, risque 0,129, normal | IA | 472,6 | 472,8 | 472,6 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU719 (file) → G35, risque 0,041, normal | IA | 477,2 | 477,4 | 477,2 | 750 | oui |
| evt-0043 | FLIGHT_DELAY | vol=TU720 retard_min=10 passagers=220 correspond | TU720 (retard) → G36, risque 0,340, prioritaire | IA | 6,9 | 7,1 | 6,9 | 400 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU711 (file) → G10, risque 0,049, normal | IA | 432,1 | 432,4 | 432,2 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU712 (file) → G11, risque 0,949, prioritaire | IA | 438,9 | 439,1 | 439,0 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU713 (file) → G15, risque 0,031, normal | IA | 445,3 | 445,6 | 445,4 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU714 (file) → G30, risque 0,032, normal | IA | 450,1 | 450,3 | 450,1 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU715 (file) → G31, risque 0,026, normal | IA | 454,1 | 454,3 | 454,1 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU716 (file) → G32, risque 0,045, normal | IA | 458,4 | 458,7 | 458,5 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU717 (file) → G18, risque 0,033, normal | IA | 462,5 | 462,7 | 462,6 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU718 (file) → G34, risque 0,069, normal | IA | 466,2 | 466,4 | 466,3 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU719 (file) → G35, risque 0,039, normal | IA | 469,6 | 469,9 | 469,7 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU720 (file) → G36, risque 0,230, normal | IA | 474,5 | 474,7 | 474,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU711 (file) → G10, risque 0,048, normal | IA | 430,6 | 430,7 | 430,7 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU712 (file) → G11, risque 0,969, prioritaire | IA | 438,1 | 438,3 | 438,3 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU713 (file) → G15, risque 0,025, normal | IA | 444,6 | 444,8 | 444,7 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU714 (file) → G30, risque 0,029, normal | IA | 449,6 | 449,7 | 449,6 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU715 (file) → G31, risque 0,022, normal | IA | 453,9 | 454,1 | 454,0 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU716 (file) → G32, risque 0,033, normal | IA | 457,7 | 457,9 | 457,8 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU717 (file) → G18, risque 0,027, normal | IA | 461,4 | 461,6 | 461,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU718 (file) → G34, risque 0,058, normal | IA | 465,5 | 465,7 | 465,6 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU719 (file) → G35, risque 0,034, normal | IA | 469,8 | 470,0 | 469,9 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU720 (file) → G36, risque 0,181, normal | IA | 473,6 | 473,8 | 473,6 | 750 | oui |
| evt-0048 | FLIGHT_DELAY | vol=TU721 retard_min=20 passagers=200 correspond | TU721 (retard) → G37, risque 0,690, prioritaire | IA | 6,5 | 6,8 | 6,6 | 400 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 431,2 | 431,4 | 431,3 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,952, prioritaire | IA | 439,8 | 439,9 | 439,9 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 444,4 | 444,5 | 444,4 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 448,7 | 448,8 | 448,8 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 452,6 | 452,8 | 452,7 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 456,8 | 457,0 | 456,9 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G18, risque 0,026, normal | IA | 460,8 | 461,0 | 460,9 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU718 (file) → G34, risque 0,044, normal | IA | 464,9 | 465,0 | 464,9 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU719 (file) → G35, risque 0,032, normal | IA | 469,1 | 469,2 | 469,2 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU720 (file) → G36, risque 0,107, normal | IA | 473,8 | 473,9 | 473,9 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU721 (file) → G37, risque 0,610, prioritaire | IA | 478,8 | 479,0 | 478,9 | 750 | oui |
| evt-0052 | FLIGHT_DELAY | vol=TU713 retard_min=45 passagers=150 correspond | TU713 (retard) → G15, risque 0,473, prioritaire | IA | 7,0 | 7,2 | 7,1 | 400 | oui |
| evt-0054 | FLIGHT_DELAY | vol=TU711 retard_min=55 passagers=180 correspond | TU711 (retard) → G10, risque 0,269, normal | IA | 7,6 | 7,8 | 7,6 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,767, prioritaire | IA | 8,2 | 8,6 | 8,2 | 400 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU711 (file) → G10, risque 0,342, prioritaire | IA | 432,9 | 433,1 | — | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU712 (file) → G11, risque 0,971, prioritaire | IA | 441,7 | 442,0 | 441,8 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU713 (file) → G15, risque 0,614, prioritaire | IA | 448,4 | 448,7 | 448,6 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU714 (file) → G30, risque 0,026, normal | IA | 453,4 | 453,7 | 453,5 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU715 (file) → G31, risque 0,025, normal | IA | 457,9 | 458,2 | 458,0 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU716 (file) → G32, risque 0,033, normal | IA | 462,0 | 462,3 | 462,1 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU717 (file) → G18, risque 0,027, normal | IA | 466,1 | 466,4 | 466,2 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU718 (file) → G34, risque 0,061, normal | IA | 469,7 | 470,0 | 469,8 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU719 (file) → G35, risque 0,038, normal | IA | 473,2 | 473,5 | 473,2 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU720 (file) → G36, risque 0,198, normal | IA | 476,7 | 476,9 | 476,8 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU721 (file) → G37, risque 0,706, prioritaire | IA | 480,9 | 481,2 | 481,0 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU722 (file) → G38, risque 0,828, prioritaire | IA | 484,7 | 485,0 | 484,8 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU711 (file) → G10, risque 0,559, prioritaire | IA | 431,8 | 432,1 | — | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU712 (file) → G11, risque 0,946, prioritaire | IA | 439,4 | 439,7 | 439,6 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU713 (file) → G15, risque 0,727, prioritaire | IA | 446,3 | 446,6 | 446,4 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU714 (file) → G30, risque 0,030, normal | IA | 452,1 | 452,4 | 452,2 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU715 (file) → G31, risque 0,034, normal | IA | 456,1 | 456,4 | 456,3 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU716 (file) → G32, risque 0,049, normal | IA | 459,8 | 460,1 | 459,9 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU717 (file) → G18, risque 0,035, normal | IA | 463,9 | 464,2 | 464,0 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU718 (file) → G34, risque 0,146, normal | IA | 467,8 | 468,0 | 467,9 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU719 (file) → G35, risque 0,039, normal | IA | 472,1 | 472,3 | 472,2 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU720 (file) → G36, risque 0,370, prioritaire | IA | 475,6 | 475,9 | 475,7 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU721 (file) → G37, risque 0,845, prioritaire | IA | 479,3 | 479,6 | 479,4 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU722 (file) → G38, risque 0,890, prioritaire | IA | 483,5 | 483,8 | 483,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 431,0 | 431,4 | — | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 436,2 | 436,6 | 436,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 441,1 | 441,5 | 441,2 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 446,4 | 446,8 | 446,5 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 452,7 | 453,1 | 452,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 457,6 | 458,0 | 457,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 462,5 | 462,9 | 462,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 467,3 | 467,6 | 467,4 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 472,2 | 472,6 | 472,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 476,9 | 477,3 | 477,0 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 482,5 | 482,9 | 482,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 487,4 | 487,8 | 487,5 | 750 | oui |

**147 / 147 décisions dans leur budget.**

![Chronologie](chronologie.png)


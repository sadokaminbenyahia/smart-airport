# Chronologie : surcharge_tri_240

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -207,5 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -207,5 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,4 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.355 ms) zone=S1 personnes=41 |
| 125,0 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 125,3 | 10:01:00 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.299 ms) zone=S1 personnes=41 |
| 141,5 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 145,5 | 10:01:04 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 0.300 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 153,3 | 10:01:05 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 7.684 ms, bout en bout 11.411 ms |
| 153,3 | 10:01:06 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 250,0 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 250,3 | 10:01:30 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 0.281 ms) zone=S1 personnes=69 |
| 292,7 | 10:01:40 | C | T8 | attente a la securite : 6.9 min |
| 292,8 | 10:01:40 | D | T2 | zone S1 : 69 personnes, attente 6.9 min publiee |
| 299,4 | 10:01:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 6.708 ms, bout en bout 49.135 ms |
| 299,4 | 10:01:41 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.9 min de |
| 375,1 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 375,5 | 10:02:00 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 0.307 ms) zone=S1 personnes=75 |
| 500,1 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 500,5 | 10:02:30 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 0.324 ms) zone=S1 personnes=111 |
| 566,5 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 566,9 | 10:02:46 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 0.337 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 573,6 | 10:02:47 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.576 [IA], PRIORITAIRE, bande IA 41, T8 6.592 ms, bout en bout 6.730 ms |
| 573,6 | 10:02:47 | D | T6 | TU712 attend un bus (bande 41), dernier bus utile a 11:05:50 |
| 573,6 | 10:02:47 | D | T6 | TU712 : bus B1 obtenu a 10:02:48 apres 0.0 min d'attente |
| 573,7 | 10:02:47 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 624,8 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 625,2 | 10:03:00 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 0.312 ms) zone=S1 personnes=115 |
| 750,1 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 750,6 | 10:03:30 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 0.454 ms) zone=S1 personnes=149 |
| 792,7 | 10:03:40 | C | T8 | attente a la securite : 14.9 min |
| 792,8 | 10:03:40 | D | T2 | zone S1 : 149 personnes, attente 14.9 min publiee |
| 800,0 | 10:03:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.068 [IA], normal, bande IA 31, T8 7.332 ms, bout en bout 49.487 ms |
| 800,2 | 10:03:42 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.9 min d |
| 809,2 | 10:03:44 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 16.543 ms, bout en bout 58.697 ms |
| 809,3 | 10:03:44 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 874,8 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 875,1 | 10:04:00 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 0.249 ms) zone=S1 personnes=145 |
| 895,6 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 895,8 | 10:04:05 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 0.173 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 903,3 | 10:04:06 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.066 [IA], normal, bande IA 31, T8 7.368 ms, bout en bout 7.455 ms |
| 903,3 | 10:04:06 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 1000,2 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 1000,6 | 10:04:30 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 0.386 ms) zone=S1 personnes=130 |
| 1125,0 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 1125,4 | 10:05:00 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 0.353 ms) zone=S1 personnes=129 |
| 1249,9 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 1250,2 | 10:05:30 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 0.280 ms) zone=S1 personnes=86 |
| 1283,2 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 1283,5 | 10:05:38 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.232 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 1289,3 | 10:05:39 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 5.710 ms, bout en bout 5.812 ms |
| 1289,3 | 10:05:39 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 1292,7 | 10:05:40 | C | T8 | attente a la securite : 8.6 min |
| 1292,7 | 10:05:40 | D | T2 | zone S1 : 86 personnes, attente 8.6 min publiee |
| 1298,5 | 10:05:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 5.810 ms, bout en bout 48.295 ms |
| 1298,6 | 10:05:41 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 8.6 min de |
| 1306,6 | 10:05:43 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.669 [IA], PRIORITAIRE, bande IA 43, T8 13.898 ms, bout en bout 56.383 ms |
| 1306,6 | 10:05:43 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 1311,1 | 10:05:44 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.035 [IA], normal, bande IA 31, T8 18.445 ms, bout en bout 60.930 ms |
| 1311,2 | 10:05:44 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 8.6 mi |
| 1314,9 | 10:05:45 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 22.218 ms, bout en bout 64.703 ms |
| 1314,9 | 10:05:45 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 1375,1 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 1375,4 | 10:06:00 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 0.316 ms) zone=S1 personnes=88 |
| 1499,8 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 1500,1 | 10:06:30 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 0.266 ms) zone=S1 personnes=59 |
| 1625,0 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 1625,5 | 10:07:00 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 0.476 ms) zone=S1 personnes=55 |
| 1629,1 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 1645,5 | 10:07:04 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 0.426 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 1653,8 | 10:07:06 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.022 [IA], normal, bande IA 30, T8 8.128 ms, bout en bout 24.263 ms |
| 1653,9 | 10:07:06 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 1750,5 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 1751,0 | 10:07:30 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 0.439 ms) zone=S1 personnes=98 |
| 1792,7 | 10:07:40 | C | T8 | attente a la securite : 9.8 min |
| 1792,7 | 10:07:40 | D | T2 | zone S1 : 98 personnes, attente 9.8 min publiee |
| 1875,1 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 1875,5 | 10:08:00 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 0.456 ms) zone=S1 personnes=95 |
| 2000,0 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 2000,6 | 10:08:30 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 0.564 ms) zone=S1 personnes=160 |
| 2062,3 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 2062,5 | 10:08:45 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 0.163 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 2070,4 | 10:08:46 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 7.783 ms, bout en bout 7.876 ms |
| 2070,5 | 10:08:46 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 2124,9 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 2125,2 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 2125,3 | 10:09:00 | A | T0 | recu evt-0024 GATE_DOWN (transit 0.346 ms) porte=G12 cause=panne |
| 2125,3 | 10:09:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 2125,3 | 10:09:00 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 2125,5 | 10:09:00 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 2131,9 | 10:09:01 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.028 [IA], normal, bande IA 31, T8 6.450 ms, bout en bout 6.573 ms |
| 2132,0 | 10:09:01 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 2145,5 | 10:09:04 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 0.138 ms) zone=S1 personnes=156 |
| 2250,0 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 2250,4 | 10:09:30 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 0.366 ms) zone=S1 personnes=125 |
| 2292,7 | 10:09:40 | C | T8 | attente a la securite : 12.5 min |
| 2292,8 | 10:09:40 | D | T2 | zone S1 : 125 personnes, attente 12.5 min publiee |
| 2300,0 | 10:09:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 7.205 ms, bout en bout 49.515 ms |
| 2300,1 | 10:09:41 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 12.5 min d |
| 2307,3 | 10:09:43 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.811 [IA], PRIORITAIRE, bande IA 45, T8 14.594 ms, bout en bout 56.904 ms |
| 2307,4 | 10:09:43 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2313,6 | 10:09:45 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 20.829 ms, bout en bout 63.139 ms |
| 2313,6 | 10:09:45 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.5 m |
| 2320,8 | 10:09:47 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.033 [IA], normal, bande IA 31, T8 28.112 ms, bout en bout 70.422 ms |
| 2320,9 | 10:09:46 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.5 min d |
| 2327,2 | 10:09:48 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 34.477 ms, bout en bout 76.787 ms |
| 2327,3 | 10:09:48 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 2332,7 | 10:09:49 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 39.942 ms, bout en bout 82.252 ms |
| 2332,7 | 10:09:49 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 2374,9 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 2375,2 | 10:10:00 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 0.300 ms) zone=S1 personnes=116 |
| 2387,4 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 2395,3 | 10:10:04 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 0.175 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 2401,3 | 10:10:06 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.031 [IA], normal, bande IA 31, T8 5.849 ms, bout en bout 13.734 ms |
| 2401,4 | 10:10:06 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 2500,0 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 2500,4 | 10:10:30 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 0.386 ms) zone=S1 personnes=44 |
| 2625,0 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 2625,4 | 10:11:00 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 0.322 ms) zone=S1 personnes=40 |
| 2749,9 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 2750,2 | 10:11:30 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 0.292 ms) zone=S1 personnes=65 |
| 2787,3 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 2787,6 | 10:11:39 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 0.203 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 2792,6 | 10:11:40 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 2794,0 | 10:11:40 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.134 [IA], normal, bande IA 33, T8 6.359 ms, bout en bout 6.459 ms |
| 2794,0 | 10:11:40 | C | T8 | attente a la securite : 6.5 min |
| 2794,1 | 10:11:40 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 2800,9 | 10:11:42 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 8.333 ms, bout en bout 50.671 ms |
| 2801,0 | 10:11:42 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 2807,3 | 10:11:43 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.520 [IA], PRIORITAIRE, bande IA 40, T8 14.787 ms, bout en bout 57.124 ms |
| 2807,4 | 10:11:43 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2811,5 | 10:11:44 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 18.913 ms, bout en bout 61.250 ms |
| 2811,5 | 10:11:44 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 6.5 mi |
| 2815,3 | 10:11:45 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 22.739 ms, bout en bout 65.076 ms |
| 2815,4 | 10:11:45 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 6.5 min de |
| 2819,7 | 10:11:46 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 27.064 ms, bout en bout 69.401 ms |
| 2819,7 | 10:11:46 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 6 |
| 2823,7 | 10:11:47 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 31.150 ms, bout en bout 73.488 ms |
| 2823,8 | 10:11:47 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 6. |
| 2828,6 | 10:11:48 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 35.990 ms, bout en bout 78.328 ms |
| 2828,6 | 10:11:48 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 2839,2 | 10:11:51 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.077 [IA], normal, bande IA 31, T8 46.593 ms, bout en bout 88.931 ms |
| 2839,2 | 10:11:51 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 2874,9 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 2875,2 | 10:12:00 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.272 ms) zone=S1 personnes=71 |
| 2904,1 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 2904,4 | 10:12:07 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 0.255 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 2911,3 | 10:12:08 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 6.759 ms, bout en bout 6.859 ms |
| 2911,3 | 10:12:08 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3000,1 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 3000,6 | 10:12:30 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 0.410 ms) zone=S1 personnes=115 |
| 3125,0 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 3125,2 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 3125,3 | 10:13:00 | A | T0 | recu evt-0036 GATE_DOWN (transit 0.336 ms) porte=G33 cause=panne |
| 3125,4 | 10:13:00 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 3125,4 | 10:13:00 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 3125,5 | 10:13:00 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 3130,6 | 10:13:01 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.026 [IA], normal, bande IA 31, T8 5.166 ms, bout en bout 5.270 ms |
| 3130,6 | 10:13:01 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 3141,4 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 3145,3 | 10:13:04 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 0.125 ms) zone=S1 personnes=114 |
| 3165,4 | 10:13:08 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 3.939 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 3166,5 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 3170,2 | 10:13:10 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.032 [IA], normal, bande IA 31, T8 4.683 ms, bout en bout 24.819 ms |
| 3170,2 | 10:13:10 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 3185,4 | 10:13:14 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 0.175 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 3192,1 | 10:13:16 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.044 [IA], normal, bande IA 31, T8 6.704 ms, bout en bout 25.476 ms |
| 3192,2 | 10:13:16 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 3249,9 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 3250,1 | 10:13:30 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 0.166 ms) zone=S1 personnes=151 |
| 3292,5 | 10:13:40 | C | T8 | attente a la securite : 15.1 min |
| 3292,5 | 10:13:40 | D | T2 | zone S1 : 151 personnes, attente 15.1 min publiee |
| 3297,6 | 10:13:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.067 [IA], normal, bande IA 31, T8 5.093 ms, bout en bout 47.499 ms |
| 3297,7 | 10:13:41 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 15.1 min d |
| 3305,5 | 10:13:43 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.945 [IA], PRIORITAIRE, bande IA 48, T8 13.047 ms, bout en bout 55.453 ms |
| 3305,7 | 10:13:43 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3313,8 | 10:13:45 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.049 [IA], normal, bande IA 31, T8 21.323 ms, bout en bout 63.728 ms |
| 3313,9 | 10:13:45 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 15.1 m |
| 3321,7 | 10:13:47 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 29.163 ms, bout en bout 71.569 ms |
| 3321,8 | 10:13:47 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 15.1 min d |
| 3330,0 | 10:13:49 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 37.533 ms, bout en bout 79.939 ms |
| 3330,1 | 10:13:49 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 3336,3 | 10:13:50 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.074 [IA], normal, bande IA 31, T8 43.850 ms, bout en bout 86.256 ms |
| 3336,5 | 10:13:50 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 15 |
| 3343,3 | 10:13:52 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.050 [IA], normal, bande IA 31, T8 50.837 ms, bout en bout 93.242 ms |
| 3343,4 | 10:13:52 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 15.1 min d |
| 3348,9 | 10:13:53 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.129 [IA], normal, bande IA 32, T8 56.371 ms, bout en bout 98.777 ms |
| 3349,0 | 10:13:53 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 3355,8 | 10:13:55 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.041 [IA], normal, bande IA 31, T8 63.293 ms, bout en bout 105.699 ms |
| 3355,8 | 10:13:55 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 3375,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 3375,3 | 10:14:00 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 0.267 ms) zone=S1 personnes=145 |
| 3499,9 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 3500,0 | 10:14:30 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 0.161 ms) zone=S1 personnes=129 |
| 3562,3 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 3562,5 | 10:14:45 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 0.115 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 3567,8 | 10:14:46 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.340 [IA], PRIORITAIRE, bande IA 36, T8 5.241 ms, bout en bout 5.328 ms |
| 3567,9 | 10:14:46 | D | T6 | TU720 attend un bus (bande 36), dernier bus utile a 11:37:10 |
| 3567,9 | 10:14:46 | D | T6 | TU720 : bus B2 obtenu a 10:14:46 apres 0.0 min d'attente |
| 3567,9 | 10:14:46 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 3624,9 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 3625,1 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 3625,1 | 10:15:00 | A | T0 | recu evt-0044 GATE_RELEASE (transit 0.214 ms) porte=G12 cause=reparee |
| 3625,1 | 10:15:00 | A | T0 | porte G12 liberee |
| 3645,2 | 10:15:04 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 0.062 ms) zone=S1 personnes=130 |
| 3749,9 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 3750,1 | 10:15:30 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 0.188 ms) zone=S1 personnes=93 |
| 3792,5 | 10:15:40 | C | T8 | attente a la securite : 9.3 min |
| 3792,5 | 10:15:40 | D | T2 | zone S1 : 93 personnes, attente 9.3 min publiee |
| 3798,3 | 10:15:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.048 [IA], normal, bande IA 31, T8 5.846 ms, bout en bout 48.253 ms |
| 3798,4 | 10:15:41 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.3 min de |
| 3803,7 | 10:15:42 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.969 [IA], PRIORITAIRE, bande IA 48, T8 11.228 ms, bout en bout 53.635 ms |
| 3803,8 | 10:15:42 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3809,8 | 10:15:44 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.025 [IA], normal, bande IA 30, T8 17.344 ms, bout en bout 59.751 ms |
| 3809,9 | 10:15:44 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.3 mi |
| 3823,7 | 10:15:47 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.029 [IA], normal, bande IA 31, T8 31.199 ms, bout en bout 73.606 ms |
| 3823,8 | 10:15:47 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.3 min de |
| 3831,1 | 10:15:49 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.022 [IA], normal, bande IA 30, T8 38.677 ms, bout en bout 81.084 ms |
| 3831,2 | 10:15:49 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 3836,3 | 10:15:50 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.033 [IA], normal, bande IA 31, T8 43.849 ms, bout en bout 86.256 ms |
| 3836,4 | 10:15:50 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 3842,7 | 10:15:52 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 50.226 ms, bout en bout 92.633 ms |
| 3842,8 | 10:15:52 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 9.3 min de |
| 3847,5 | 10:15:53 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.058 [IA], normal, bande IA 31, T8 54.987 ms, bout en bout 97.394 ms |
| 3847,5 | 10:15:53 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 3852,9 | 10:15:54 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.034 [IA], normal, bande IA 31, T8 60.398 ms, bout en bout 102.805 ms |
| 3852,9 | 10:15:54 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 3858,5 | 10:15:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.181 [IA], normal, bande IA 33, T8 66.004 ms, bout en bout 108.410 ms |
| 3858,5 | 10:15:56 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 3874,8 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 3875,0 | 10:16:00 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 0.183 ms) zone=S1 personnes=88 |
| 3958,5 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 3958,9 | 10:16:20 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 0.370 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 3966,8 | 10:16:22 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.690 [IA], PRIORITAIRE, bande IA 43, T8 7.757 ms, bout en bout 7.905 ms |
| 3966,8 | 10:16:22 | D | T6 | TU721 attend un bus (bande 43), dernier bus utile a 11:34:44 |
| 3966,8 | 10:16:22 | D | T6 | TU721 : bus B3 obtenu a 10:16:22 apres 0.0 min d'attente |
| 3966,8 | 10:16:22 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 4000,1 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 4000,5 | 10:16:30 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 0.306 ms) zone=S1 personnes=65 |
| 4125,2 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 4125,5 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 4125,7 | 10:17:00 | A | T0 | recu evt-0050 GATE_RELEASE (transit 0.452 ms) porte=G33 cause=reparee |
| 4125,7 | 10:17:00 | A | T0 | porte G33 liberee |
| 4145,8 | 10:17:04 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 0.165 ms) zone=S1 personnes=65 |
| 4170,8 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 4171,1 | 10:17:11 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 0.302 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 4177,3 | 10:17:12 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.603 [IA], PRIORITAIRE, bande IA 41, T8 6.133 ms, bout en bout 6.229 ms |
| 4177,4 | 10:17:12 | D | T6 | TU713 attend un bus (bande 41), dernier bus utile a 11:35:06 |
| 4177,4 | 10:17:12 | D | T6 | TU713 : bus B4 obtenu a 10:17:13 apres 0.0 min d'attente |
| 4177,4 | 10:17:12 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 4250,1 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 4250,3 | 10:17:30 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 0.208 ms) zone=S1 personnes=96 |
| 4262,5 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 4270,4 | 10:17:34 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 0.362 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 4277,6 | 10:17:36 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.344 [IA], PRIORITAIRE, bande IA 37, T8 7.040 ms, bout en bout 14.748 ms |
| 4277,6 | 10:17:36 | D | T6 | TU711 attend un bus (bande 37), dernier bus utile a 11:46:06 |
| 4277,6 | 10:17:36 | D | T6 | TU711 : bus B5 obtenu a 10:17:37 apres 0.0 min d'attente |
| 4277,6 | 10:17:36 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 4295,7 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 4296,1 | 10:17:41 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 0.345 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 4303,0 | 10:17:42 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.811 [IA], PRIORITAIRE, bande IA 45, T8 6.840 ms, bout en bout 6.975 ms |
| 4303,1 | 10:17:42 | D | T6 | TU722 attend un bus (bande 45), dernier bus utile a 11:42:12 |
| 4375,2 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 4375,6 | 10:18:00 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 0.377 ms) zone=S1 personnes=102 |
| 4500,0 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 4500,5 | 10:18:30 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 0.404 ms) zone=S1 personnes=161 |
| 4625,0 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 4625,5 | 10:19:00 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 0.452 ms) zone=S1 personnes=155 |
| 4750,2 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 4750,6 | 10:19:30 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 0.385 ms) zone=S1 personnes=116 |
| 4792,5 | 10:19:40 | C | T8 | attente a la securite : 11.6 min |
| 4792,5 | 10:19:40 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 4797,1 | 10:19:41 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 4.567 ms, bout en bout 46.494 ms |
| 4797,1 | 10:19:41 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 4801,3 | 10:19:42 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 8.842 ms, bout en bout 50.770 ms |
| 4801,4 | 10:19:42 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 4805,0 | 10:19:43 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 12.474 ms, bout en bout 54.401 ms |
| 4805,0 | 10:19:43 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 4808,5 | 10:19:44 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 15.991 ms, bout en bout 57.919 ms |
| 4808,5 | 10:19:44 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 4812,8 | 10:19:45 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 20.272 ms, bout en bout 62.200 ms |
| 4812,8 | 10:19:45 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 4816,4 | 10:19:45 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 23.909 ms, bout en bout 65.836 ms |
| 4816,5 | 10:19:45 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 4819,8 | 10:19:46 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 27.315 ms, bout en bout 69.242 ms |
| 4819,9 | 10:19:46 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 4823,3 | 10:19:47 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 30.814 ms, bout en bout 72.741 ms |
| 4823,4 | 10:19:47 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 4828,3 | 10:19:48 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 35.793 ms, bout en bout 77.720 ms |
| 4828,3 | 10:19:48 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 4831,8 | 10:19:49 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 39.280 ms, bout en bout 81.207 ms |
| 4831,8 | 10:19:49 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 4835,2 | 10:19:50 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 42.684 ms, bout en bout 84.611 ms |
| 4835,2 | 10:19:50 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 4838,8 | 10:19:51 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 46.291 ms, bout en bout 88.219 ms |
| 6292,5 | 10:25:40 | C | NET | liaison avec A perdue |
| 6292,7 | 10:25:40 | D | NET | liaison avec A perdue |
| 6600,2 | 10:26:54 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 11,4 | 11,7 | 11,5 | 400 | oui |
| evt-0004 | QUEUE_LEVEL | zone=S1 personnes=69 | TU711 (file) → G10, risque 0,043, normal | IA | 49,1 | 49,4 | 49,2 | 750 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,576, prioritaire | IA | 6,7 | 7,1 | 6,8 | 400 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU711 (file) → G10, risque 0,068, normal | IA | 49,5 | 50,0 | 49,6 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU712 (file) → G11, risque 0,835, prioritaire | IA | 58,7 | 59,2 | 58,8 | 750 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,066, normal | IA | 7,5 | 7,6 | 7,5 | 400 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,047, normal | IA | 5,8 | 6,1 | 5,9 | 400 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU711 (file) → G10, risque 0,044, normal | IA | 48,3 | 48,6 | 48,4 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU712 (file) → G11, risque 0,669, prioritaire | IA | 56,4 | 56,7 | 56,5 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU713 (file) → G12, risque 0,035, normal | IA | 60,9 | 61,2 | 61,0 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU714 (file) → G30, risque 0,026, normal | IA | 64,7 | 65,0 | 64,7 | 750 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,022, normal | IA | 24,3 | 24,7 | 24,3 | 400 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,038, normal | IA | 7,9 | 8,1 | 7,9 | 400 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU713 (porte_hs) → G15, risque 0,028, normal | IA | 6,6 | 6,7 | 6,7 | 400 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU711 (file) → G10, risque 0,051, normal | IA | 49,5 | 50,0 | 49,7 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU712 (file) → G11, risque 0,811, prioritaire | IA | 56,9 | 57,3 | 57,0 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU713 (file) → G15, risque 0,031, normal | IA | 63,1 | 63,5 | 63,2 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU714 (file) → G30, risque 0,033, normal | IA | 70,4 | 70,8 | 70,5 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU715 (file) → G31, risque 0,030, normal | IA | 76,8 | 77,2 | 76,9 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU716 (file) → G32, risque 0,049, normal | IA | 82,3 | 82,6 | 82,3 | 750 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,031, normal | IA | 13,7 | 13,9 | 13,8 | 400 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,134, normal | IA | 6,5 | 6,7 | 6,6 | 400 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 50,7 | 51,0 | 50,7 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,520, prioritaire | IA | 57,1 | 57,4 | 57,2 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 61,2 | 61,6 | 61,3 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 65,1 | 65,4 | 65,1 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 69,4 | 69,7 | 69,5 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 73,5 | 73,8 | 73,6 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G33, risque 0,023, normal | IA | 78,3 | 78,6 | 78,4 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU718 (file) → G34, risque 0,077, normal | IA | 88,9 | 89,2 | 89,0 | 750 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,952, prioritaire | IA | 6,9 | 7,1 | 6,9 | 400 | oui |
| evt-0037 | QUEUE_LEVEL | zone=S1 personnes=114 | TU717 (porte_hs) → G18, risque 0,026, normal | IA | 5,3 | 5,4 | 5,3 | 400 | oui |
| evt-0038 | FLIGHT_DELAY | vol=TU719 retard_min=10 passagers=150 correspond | TU719 (retard) → G35, risque 0,032, normal | IA | 24,8 | 28,8 | 24,9 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,044, normal | IA | 25,5 | 25,7 | 25,5 | 400 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU711 (file) → G10, risque 0,067, normal | IA | 47,5 | 47,7 | 47,6 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU712 (file) → G11, risque 0,945, prioritaire | IA | 55,5 | 55,6 | 55,6 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU713 (file) → G15, risque 0,049, normal | IA | 63,7 | 63,9 | 63,9 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU714 (file) → G30, risque 0,047, normal | IA | 71,6 | 71,8 | 71,7 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU715 (file) → G31, risque 0,033, normal | IA | 79,9 | 80,1 | 80,0 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU716 (file) → G32, risque 0,074, normal | IA | 86,3 | 86,4 | 86,4 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU717 (file) → G18, risque 0,050, normal | IA | 93,2 | 93,4 | 93,3 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU718 (file) → G34, risque 0,129, normal | IA | 98,8 | 99,0 | 98,9 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU719 (file) → G35, risque 0,041, normal | IA | 105,7 | 105,9 | 105,8 | 750 | oui |
| evt-0043 | FLIGHT_DELAY | vol=TU720 retard_min=10 passagers=220 correspond | TU720 (retard) → G36, risque 0,340, prioritaire | IA | 5,3 | 5,5 | 5,4 | 400 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU711 (file) → G10, risque 0,048, normal | IA | 48,3 | 48,5 | 48,4 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU712 (file) → G11, risque 0,969, prioritaire | IA | 53,6 | 53,8 | 53,8 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU713 (file) → G15, risque 0,025, normal | IA | 59,8 | 59,9 | 59,8 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU714 (file) → G30, risque 0,029, normal | IA | 73,6 | 73,8 | 73,7 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU715 (file) → G31, risque 0,022, normal | IA | 81,1 | 81,3 | 81,2 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU716 (file) → G32, risque 0,033, normal | IA | 86,3 | 86,5 | 86,3 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU717 (file) → G18, risque 0,027, normal | IA | 92,6 | 92,8 | 92,7 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU718 (file) → G34, risque 0,058, normal | IA | 97,4 | 97,6 | 97,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU719 (file) → G35, risque 0,034, normal | IA | 102,8 | 103,0 | 102,9 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU720 (file) → G36, risque 0,181, normal | IA | 108,4 | 108,6 | 108,5 | 750 | oui |
| evt-0048 | FLIGHT_DELAY | vol=TU721 retard_min=20 passagers=200 correspond | TU721 (retard) → G37, risque 0,690, prioritaire | IA | 7,9 | 8,3 | 8,0 | 400 | oui |
| evt-0052 | FLIGHT_DELAY | vol=TU713 retard_min=45 passagers=150 correspond | TU713 (retard) → G15, risque 0,603, prioritaire | IA | 6,2 | 6,5 | 6,3 | 400 | oui |
| evt-0054 | FLIGHT_DELAY | vol=TU711 retard_min=55 passagers=180 correspond | TU711 (retard) → G10, risque 0,344, prioritaire | IA | 14,7 | 15,1 | 14,8 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,811, prioritaire | IA | 7,0 | 7,3 | — | 400 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 46,5 | 46,9 | 46,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 50,8 | 51,2 | 50,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 54,4 | 54,8 | 54,5 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 57,9 | 58,3 | 58,0 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 62,2 | 62,6 | 62,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 65,8 | 66,2 | 65,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 69,2 | 69,7 | 69,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 72,7 | 73,1 | 72,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 77,7 | 78,1 | 77,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 81,2 | 81,6 | 81,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 84,6 | 85,0 | 84,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 88,2 | 88,6 | — | 750 | oui |

**70 / 70 décisions dans leur budget.**

![Chronologie](chronologie.png)


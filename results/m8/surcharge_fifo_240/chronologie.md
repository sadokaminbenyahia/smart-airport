# Chronologie : surcharge_fifo_240

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -234,3 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -234,3 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,3 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.246 ms) zone=S1 personnes=41 |
| 125,1 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 125,5 | 10:01:00 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.326 ms) zone=S1 personnes=41 |
| 141,7 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 145,5 | 10:01:04 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 0.211 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 151,1 | 10:01:05 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 5.478 ms, bout en bout 9.193 ms |
| 151,1 | 10:01:06 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 250,0 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 250,4 | 10:01:30 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 0.334 ms) zone=S1 personnes=69 |
| 265,7 | 10:01:33 | C | T8 | attente a la securite : 6.9 min |
| 265,8 | 10:01:33 | D | T2 | zone S1 : 69 personnes, attente 6.9 min publiee |
| 272,8 | 10:01:34 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 7.070 ms, bout en bout 22.436 ms |
| 272,9 | 10:01:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.9 min de |
| 375,0 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 375,3 | 10:02:00 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 0.329 ms) zone=S1 personnes=75 |
| 500,1 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 500,4 | 10:02:30 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 0.295 ms) zone=S1 personnes=111 |
| 566,8 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 567,3 | 10:02:46 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 0.437 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 574,9 | 10:02:47 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.576 [IA], PRIORITAIRE, bande IA 41, T8 7.482 ms, bout en bout 7.656 ms |
| 575,0 | 10:02:47 | D | T6 | TU712 attend un bus (bande 41), dernier bus utile a 11:05:50 |
| 575,0 | 10:02:47 | D | T6 | TU712 : bus B1 obtenu a 10:02:48 apres 0.0 min d'attente |
| 575,0 | 10:02:47 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 625,2 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 625,6 | 10:03:00 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 0.382 ms) zone=S1 personnes=115 |
| 750,0 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 750,4 | 10:03:30 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 0.364 ms) zone=S1 personnes=149 |
| 765,9 | 10:03:33 | C | T8 | attente a la securite : 14.9 min |
| 766,0 | 10:03:33 | D | T2 | zone S1 : 149 personnes, attente 14.9 min publiee |
| 772,5 | 10:03:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.068 [IA], normal, bande IA 31, T8 6.648 ms, bout en bout 22.183 ms |
| 772,7 | 10:03:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.9 min d |
| 781,7 | 10:03:37 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 15.822 ms, bout en bout 31.356 ms |
| 781,7 | 10:03:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 875,2 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 876,0 | 10:04:00 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 0.769 ms) zone=S1 personnes=145 |
| 895,9 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 896,2 | 10:04:05 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 0.292 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 904,4 | 10:04:06 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.066 [IA], normal, bande IA 31, T8 8.123 ms, bout en bout 8.262 ms |
| 904,5 | 10:04:07 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 999,9 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 1000,2 | 10:04:30 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 0.248 ms) zone=S1 personnes=130 |
| 1125,3 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 1125,6 | 10:05:00 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 0.316 ms) zone=S1 personnes=129 |
| 1250,2 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 1250,6 | 10:05:30 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 0.337 ms) zone=S1 personnes=86 |
| 1265,9 | 10:05:33 | C | T8 | attente a la securite : 8.6 min |
| 1266,1 | 10:05:33 | D | T2 | zone S1 : 86 personnes, attente 8.6 min publiee |
| 1273,2 | 10:05:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 7.304 ms, bout en bout 22.669 ms |
| 1273,4 | 10:05:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 8.6 min de |
| 1281,1 | 10:05:37 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.669 [IA], PRIORITAIRE, bande IA 43, T8 15.164 ms, bout en bout 30.529 ms |
| 1281,2 | 10:05:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 1283,6 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 1283,9 | 10:05:38 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.269 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 1291,5 | 10:05:39 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.035 [IA], normal, bande IA 31, T8 25.590 ms, bout en bout 40.955 ms |
| 1291,6 | 10:05:39 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 8.6 mi |
| 1297,5 | 10:05:41 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 13.369 ms, bout en bout 13.599 ms |
| 1297,5 | 10:05:41 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 1374,9 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 1375,3 | 10:06:00 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 0.280 ms) zone=S1 personnes=88 |
| 1500,1 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 1500,6 | 10:06:30 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 0.517 ms) zone=S1 personnes=59 |
| 1625,2 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 1625,6 | 10:07:00 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 0.397 ms) zone=S1 personnes=55 |
| 1629,3 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 1645,7 | 10:07:04 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 0.253 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 1654,1 | 10:07:06 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.022 [IA], normal, bande IA 30, T8 8.238 ms, bout en bout 24.509 ms |
| 1654,1 | 10:07:06 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 1750,3 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 1750,8 | 10:07:30 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 0.458 ms) zone=S1 personnes=98 |
| 1765,7 | 10:07:33 | C | T8 | attente a la securite : 9.8 min |
| 1765,7 | 10:07:33 | D | T2 | zone S1 : 98 personnes, attente 9.8 min publiee |
| 1875,0 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 1875,4 | 10:08:00 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 0.293 ms) zone=S1 personnes=95 |
| 2000,2 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 2000,7 | 10:08:30 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 0.387 ms) zone=S1 personnes=160 |
| 2062,5 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 2062,9 | 10:08:45 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 0.353 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 2070,3 | 10:08:46 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 7.212 ms, bout en bout 7.423 ms |
| 2070,4 | 10:08:46 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 2125,1 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 2125,3 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 2125,4 | 10:09:00 | A | T0 | recu evt-0024 GATE_DOWN (transit 0.357 ms) porte=G12 cause=panne |
| 2125,5 | 10:09:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 2125,5 | 10:09:00 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 2125,6 | 10:09:00 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 2132,5 | 10:09:01 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.028 [IA], normal, bande IA 31, T8 6.962 ms, bout en bout 7.092 ms |
| 2132,6 | 10:09:01 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 2145,5 | 10:09:04 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 0.134 ms) zone=S1 personnes=156 |
| 2250,2 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 2250,5 | 10:09:30 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 0.330 ms) zone=S1 personnes=125 |
| 2265,7 | 10:09:33 | C | T8 | attente a la securite : 12.5 min |
| 2265,8 | 10:09:33 | D | T2 | zone S1 : 125 personnes, attente 12.5 min publiee |
| 2273,6 | 10:09:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 7.881 ms, bout en bout 23.088 ms |
| 2273,7 | 10:09:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 12.5 min d |
| 2281,0 | 10:09:37 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.811 [IA], PRIORITAIRE, bande IA 45, T8 15.325 ms, bout en bout 30.532 ms |
| 2281,1 | 10:09:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2287,9 | 10:09:39 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 22.192 ms, bout en bout 37.399 ms |
| 2288,0 | 10:09:39 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.5 m |
| 2294,3 | 10:09:40 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.033 [IA], normal, bande IA 31, T8 28.589 ms, bout en bout 43.796 ms |
| 2294,4 | 10:09:40 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.5 min d |
| 2302,9 | 10:09:42 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 37.183 ms, bout en bout 52.391 ms |
| 2303,0 | 10:09:42 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 2309,0 | 10:09:44 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 43.290 ms, bout en bout 58.497 ms |
| 2309,0 | 10:09:44 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 2375,1 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 2375,5 | 10:10:00 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 0.372 ms) zone=S1 personnes=116 |
| 2387,5 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 2395,5 | 10:10:04 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 0.216 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 2402,2 | 10:10:06 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.031 [IA], normal, bande IA 31, T8 6.545 ms, bout en bout 14.523 ms |
| 2402,3 | 10:10:06 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 2500,1 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 2500,6 | 10:10:30 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 0.404 ms) zone=S1 personnes=44 |
| 2625,1 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 2625,4 | 10:11:00 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 0.277 ms) zone=S1 personnes=40 |
| 2750,1 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 2750,6 | 10:11:30 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 0.442 ms) zone=S1 personnes=65 |
| 2765,7 | 10:11:33 | C | T8 | attente a la securite : 6.5 min |
| 2765,8 | 10:11:33 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 2772,7 | 10:11:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 6.959 ms, bout en bout 22.062 ms |
| 2772,8 | 10:11:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 2781,0 | 10:11:37 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.520 [IA], PRIORITAIRE, bande IA 40, T8 15.318 ms, bout en bout 30.421 ms |
| 2781,1 | 10:11:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2787,5 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 2787,8 | 10:11:39 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 0.279 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 2791,4 | 10:11:39 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 25.751 ms, bout en bout 40.854 ms |
| 2791,6 | 10:11:39 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 6.5 mi |
| 2799,5 | 10:11:41 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 33.824 ms, bout en bout 48.927 ms |
| 2799,6 | 10:11:41 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 6.5 min de |
| 2807,2 | 10:11:43 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 41.534 ms, bout en bout 56.638 ms |
| 2807,3 | 10:11:43 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 6 |
| 2813,6 | 10:11:45 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 47.943 ms, bout en bout 63.046 ms |
| 2813,7 | 10:11:45 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 6. |
| 2820,2 | 10:11:46 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 54.521 ms, bout en bout 69.624 ms |
| 2820,3 | 10:11:46 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 2826,7 | 10:11:48 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.077 [IA], normal, bande IA 31, T8 38.834 ms, bout en bout 38.923 ms |
| 2826,7 | 10:11:48 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 2875,2 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 2875,6 | 10:12:00 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.441 ms) zone=S1 personnes=71 |
| 2904,4 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 2904,9 | 10:12:07 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 0.422 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 2911,9 | 10:12:08 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 6.905 ms, bout en bout 7.034 ms |
| 2912,1 | 10:12:08 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3000,1 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 3000,4 | 10:12:30 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 0.255 ms) zone=S1 personnes=115 |
| 3125,3 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 3125,6 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 3125,7 | 10:13:00 | A | T0 | recu evt-0036 GATE_DOWN (transit 0.406 ms) porte=G33 cause=panne |
| 3125,7 | 10:13:00 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 3125,7 | 10:13:00 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 3125,9 | 10:13:00 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 3132,8 | 10:13:01 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.026 [IA], normal, bande IA 31, T8 6.931 ms, bout en bout 7.080 ms |
| 3132,8 | 10:13:01 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 3141,7 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 3145,7 | 10:13:04 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 0.118 ms) zone=S1 personnes=114 |
| 3165,8 | 10:13:08 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 4.073 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 3166,6 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 3170,3 | 10:13:10 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.032 [IA], normal, bande IA 31, T8 4.436 ms, bout en bout 24.533 ms |
| 3170,3 | 10:13:10 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 3185,9 | 10:13:14 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 0.114 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 3193,3 | 10:13:16 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.044 [IA], normal, bande IA 31, T8 7.298 ms, bout en bout 26.615 ms |
| 3193,4 | 10:13:16 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 3250,2 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 3250,7 | 10:13:30 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 0.411 ms) zone=S1 personnes=151 |
| 3265,9 | 10:13:33 | C | T8 | attente a la securite : 15.1 min |
| 3266,0 | 10:13:33 | D | T2 | zone S1 : 151 personnes, attente 15.1 min publiee |
| 3273,1 | 10:13:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.067 [IA], normal, bande IA 31, T8 7.169 ms, bout en bout 22.417 ms |
| 3273,2 | 10:13:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 15.1 min d |
| 3281,1 | 10:13:37 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.945 [IA], PRIORITAIRE, bande IA 48, T8 15.200 ms, bout en bout 30.448 ms |
| 3281,2 | 10:13:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3287,8 | 10:13:39 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.049 [IA], normal, bande IA 31, T8 21.910 ms, bout en bout 37.158 ms |
| 3288,0 | 10:13:39 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 15.1 m |
| 3294,5 | 10:13:40 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 28.538 ms, bout en bout 43.787 ms |
| 3294,6 | 10:13:40 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 15.1 min d |
| 3300,7 | 10:13:42 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 34.808 ms, bout en bout 50.057 ms |
| 3300,8 | 10:13:42 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 3305,7 | 10:13:43 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.074 [IA], normal, bande IA 31, T8 39.744 ms, bout en bout 54.992 ms |
| 3305,7 | 10:13:43 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 15 |
| 3309,9 | 10:13:44 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.050 [IA], normal, bande IA 31, T8 43.957 ms, bout en bout 59.206 ms |
| 3309,9 | 10:13:44 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 15.1 min d |
| 3314,5 | 10:13:45 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.129 [IA], normal, bande IA 32, T8 48.580 ms, bout en bout 63.829 ms |
| 3314,6 | 10:13:45 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 3318,5 | 10:13:46 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.041 [IA], normal, bande IA 31, T8 52.598 ms, bout en bout 67.847 ms |
| 3318,5 | 10:13:46 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 3375,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 3375,6 | 10:14:00 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 0.368 ms) zone=S1 personnes=145 |
| 3500,3 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 3500,7 | 10:14:30 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 0.384 ms) zone=S1 personnes=129 |
| 3562,5 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 3562,8 | 10:14:45 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 0.328 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 3570,3 | 10:14:46 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.340 [IA], PRIORITAIRE, bande IA 36, T8 7.397 ms, bout en bout 7.513 ms |
| 3570,3 | 10:14:46 | D | T6 | TU720 attend un bus (bande 36), dernier bus utile a 11:37:10 |
| 3570,3 | 10:14:46 | D | T6 | TU720 : bus B2 obtenu a 10:14:47 apres 0.0 min d'attente |
| 3570,4 | 10:14:46 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 3625,1 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 3625,3 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 3625,4 | 10:15:00 | A | T0 | recu evt-0044 GATE_RELEASE (transit 0.308 ms) porte=G12 cause=reparee |
| 3625,4 | 10:15:00 | A | T0 | porte G12 liberee |
| 3645,5 | 10:15:04 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 0.101 ms) zone=S1 personnes=130 |
| 3750,2 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 3750,6 | 10:15:30 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 0.384 ms) zone=S1 personnes=93 |
| 3765,7 | 10:15:33 | C | T8 | attente a la securite : 9.3 min |
| 3765,8 | 10:15:33 | D | T2 | zone S1 : 93 personnes, attente 9.3 min publiee |
| 3772,8 | 10:15:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.048 [IA], normal, bande IA 31, T8 7.076 ms, bout en bout 22.231 ms |
| 3772,9 | 10:15:35 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.3 min de |
| 3780,8 | 10:15:37 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.969 [IA], PRIORITAIRE, bande IA 48, T8 15.037 ms, bout en bout 30.193 ms |
| 3780,9 | 10:15:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3788,1 | 10:15:39 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.025 [IA], normal, bande IA 30, T8 22.389 ms, bout en bout 37.544 ms |
| 3788,2 | 10:15:39 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.3 mi |
| 3795,2 | 10:15:40 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.029 [IA], normal, bande IA 31, T8 29.487 ms, bout en bout 44.642 ms |
| 3795,3 | 10:15:40 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.3 min de |
| 3803,0 | 10:15:42 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.022 [IA], normal, bande IA 30, T8 37.293 ms, bout en bout 52.449 ms |
| 3803,1 | 10:15:42 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 3807,7 | 10:15:43 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.033 [IA], normal, bande IA 31, T8 41.969 ms, bout en bout 57.125 ms |
| 3807,8 | 10:15:43 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 3811,4 | 10:15:44 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 45.690 ms, bout en bout 60.846 ms |
| 3811,5 | 10:15:44 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 9.3 min de |
| 3815,1 | 10:15:45 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.058 [IA], normal, bande IA 31, T8 49.368 ms, bout en bout 64.523 ms |
| 3815,2 | 10:15:45 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 3818,5 | 10:15:46 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.034 [IA], normal, bande IA 31, T8 52.769 ms, bout en bout 67.925 ms |
| 3818,6 | 10:15:46 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 3822,2 | 10:15:47 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.181 [IA], normal, bande IA 33, T8 56.454 ms, bout en bout 71.609 ms |
| 3822,2 | 10:15:47 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 3875,0 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 3875,2 | 10:16:00 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 0.177 ms) zone=S1 personnes=88 |
| 3958,3 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 3958,7 | 10:16:20 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 0.341 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 3965,5 | 10:16:21 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.690 [IA], PRIORITAIRE, bande IA 43, T8 6.726 ms, bout en bout 6.839 ms |
| 3965,5 | 10:16:21 | D | T6 | TU721 attend un bus (bande 43), dernier bus utile a 11:34:44 |
| 3965,5 | 10:16:21 | D | T6 | TU721 : bus B3 obtenu a 10:16:22 apres 0.0 min d'attente |
| 3965,6 | 10:16:21 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 4000,2 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 4000,6 | 10:16:30 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 0.378 ms) zone=S1 personnes=65 |
| 4125,2 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 4125,5 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 4125,7 | 10:17:00 | A | T0 | recu evt-0050 GATE_RELEASE (transit 0.445 ms) porte=G33 cause=reparee |
| 4125,7 | 10:17:00 | A | T0 | porte G33 liberee |
| 4145,9 | 10:17:04 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 0.150 ms) zone=S1 personnes=65 |
| 4171,0 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 4171,4 | 10:17:11 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 0.402 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 4179,7 | 10:17:13 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.603 [IA], PRIORITAIRE, bande IA 41, T8 8.114 ms, bout en bout 8.258 ms |
| 4179,7 | 10:17:13 | D | T6 | TU713 attend un bus (bande 41), dernier bus utile a 11:35:06 |
| 4179,7 | 10:17:13 | D | T6 | TU713 : bus B4 obtenu a 10:17:13 apres 0.0 min d'attente |
| 4179,7 | 10:17:13 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 4250,2 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 4250,6 | 10:17:30 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 0.396 ms) zone=S1 personnes=96 |
| 4262,5 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 4270,7 | 10:17:34 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 0.376 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 4280,5 | 10:17:37 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.344 [IA], PRIORITAIRE, bande IA 37, T8 9.636 ms, bout en bout 17.641 ms |
| 4280,6 | 10:17:37 | D | T6 | TU711 attend un bus (bande 37), dernier bus utile a 11:46:06 |
| 4280,6 | 10:17:37 | D | T6 | TU711 : bus B5 obtenu a 10:17:37 apres 0.0 min d'attente |
| 4280,6 | 10:17:37 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 4296,0 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 4296,2 | 10:17:41 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 0.211 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 4304,1 | 10:17:42 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.811 [IA], PRIORITAIRE, bande IA 45, T8 7.745 ms, bout en bout 7.849 ms |
| 4304,1 | 10:17:42 | D | T6 | TU722 attend un bus (bande 45), dernier bus utile a 11:42:12 |
| 4375,2 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 4375,6 | 10:18:00 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 0.380 ms) zone=S1 personnes=102 |
| 4500,3 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 4500,8 | 10:18:30 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 0.457 ms) zone=S1 personnes=161 |
| 4625,3 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 4625,7 | 10:19:00 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 0.408 ms) zone=S1 personnes=155 |
| 4750,1 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 4750,9 | 10:19:30 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 0.777 ms) zone=S1 personnes=116 |
| 4765,6 | 10:19:33 | C | T8 | attente a la securite : 11.6 min |
| 4765,7 | 10:19:33 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 4771,6 | 10:19:35 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 5.988 ms, bout en bout 20.735 ms |
| 4771,7 | 10:19:35 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 4779,4 | 10:19:36 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 13.822 ms, bout en bout 28.569 ms |
| 4779,5 | 10:19:37 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 4789,5 | 10:19:39 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 23.859 ms, bout en bout 38.606 ms |
| 4789,6 | 10:19:39 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 4796,0 | 10:19:40 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 30.385 ms, bout en bout 45.132 ms |
| 4796,1 | 10:19:41 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 4801,6 | 10:19:42 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 35.986 ms, bout en bout 50.732 ms |
| 4801,7 | 10:19:42 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 4807,5 | 10:19:43 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 41.867 ms, bout en bout 56.614 ms |
| 4807,6 | 10:19:43 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 4815,0 | 10:19:45 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 49.366 ms, bout en bout 64.113 ms |
| 4815,0 | 10:19:45 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 4819,1 | 10:19:46 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 53.505 ms, bout en bout 68.252 ms |
| 4819,2 | 10:19:46 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 4823,2 | 10:19:47 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 57.579 ms, bout en bout 72.325 ms |
| 4823,2 | 10:19:47 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 4827,6 | 10:19:48 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 61.979 ms, bout en bout 76.726 ms |
| 4827,6 | 10:19:48 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 4832,1 | 10:19:49 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 66.493 ms, bout en bout 81.239 ms |
| 4832,1 | 10:19:49 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 4836,6 | 10:19:50 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 71.043 ms, bout en bout 85.790 ms |
| 6271,7 | 10:25:35 | C | NET | liaison avec A perdue |
| 6272,4 | 10:25:35 | D | NET | liaison avec A perdue |
| 6575,4 | 10:26:48 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 9,2 | 9,4 | 9,3 | 400 | oui |
| evt-0004 | QUEUE_LEVEL | zone=S1 personnes=69 | TU711 (file) → G10, risque 0,043, normal | IA | 22,4 | 22,8 | 22,5 | 750 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,576, prioritaire | IA | 7,7 | 8,1 | 7,7 | 400 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU711 (file) → G10, risque 0,068, normal | IA | 22,2 | 22,6 | 22,3 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU712 (file) → G11, risque 0,835, prioritaire | IA | 31,4 | 31,7 | 31,4 | 750 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,066, normal | IA | 8,3 | 8,6 | 8,3 | 400 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU711 (file) → G10, risque 0,044, normal | IA | 22,7 | 23,0 | 22,8 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU712 (file) → G11, risque 0,669, prioritaire | IA | 30,5 | 30,9 | 30,7 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU713 (file) → G12, risque 0,035, normal | IA | 41,0 | 41,3 | 41,1 | 750 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,026, normal | IA | 13,6 | 13,9 | 13,6 | 400 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,022, normal | IA | 24,5 | 24,8 | 24,6 | 400 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,038, normal | IA | 7,4 | 7,8 | 7,5 | 400 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU713 (porte_hs) → G15, risque 0,028, normal | IA | 7,1 | 7,2 | 7,2 | 400 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU711 (file) → G10, risque 0,051, normal | IA | 23,1 | 23,4 | 23,3 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU712 (file) → G11, risque 0,811, prioritaire | IA | 30,5 | 30,9 | 30,7 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU713 (file) → G15, risque 0,031, normal | IA | 37,4 | 37,7 | 37,5 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU714 (file) → G30, risque 0,033, normal | IA | 43,8 | 44,1 | 43,9 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU715 (file) → G31, risque 0,030, normal | IA | 52,4 | 52,7 | 52,5 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU716 (file) → G32, risque 0,049, normal | IA | 58,5 | 58,8 | 58,6 | 750 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,031, normal | IA | 14,5 | 14,8 | 14,6 | 400 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 22,1 | 22,5 | 22,2 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,520, prioritaire | IA | 30,4 | 30,9 | 30,6 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 40,9 | 41,3 | 41,0 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 48,9 | 49,4 | 49,0 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 56,6 | 57,1 | 56,8 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 63,0 | 63,5 | 63,1 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G33, risque 0,023, normal | IA | 69,6 | 70,1 | 69,7 | 750 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,077, normal | IA | 38,9 | 39,2 | 39,0 | 400 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,952, prioritaire | IA | 7,0 | 7,5 | 7,2 | 400 | oui |
| evt-0037 | QUEUE_LEVEL | zone=S1 personnes=114 | TU717 (porte_hs) → G18, risque 0,026, normal | IA | 7,1 | 7,2 | 7,1 | 400 | oui |
| evt-0038 | FLIGHT_DELAY | vol=TU719 retard_min=10 passagers=150 correspond | TU719 (retard) → G35, risque 0,032, normal | IA | 24,5 | 28,6 | 24,6 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,044, normal | IA | 26,6 | 26,7 | 26,7 | 400 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU711 (file) → G10, risque 0,067, normal | IA | 22,4 | 22,8 | 22,5 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU712 (file) → G11, risque 0,945, prioritaire | IA | 30,4 | 30,9 | 30,6 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU713 (file) → G15, risque 0,049, normal | IA | 37,2 | 37,6 | 37,3 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU714 (file) → G30, risque 0,047, normal | IA | 43,8 | 44,2 | 43,9 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU715 (file) → G31, risque 0,033, normal | IA | 50,1 | 50,5 | 50,2 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU716 (file) → G32, risque 0,074, normal | IA | 55,0 | 55,4 | 55,1 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU717 (file) → G18, risque 0,050, normal | IA | 59,2 | 59,6 | 59,3 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU718 (file) → G34, risque 0,129, normal | IA | 63,8 | 64,3 | 63,9 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU719 (file) → G35, risque 0,041, normal | IA | 67,8 | 68,3 | 67,9 | 750 | oui |
| evt-0043 | FLIGHT_DELAY | vol=TU720 retard_min=10 passagers=220 correspond | TU720 (retard) → G36, risque 0,340, prioritaire | IA | 7,5 | 7,9 | 7,6 | 400 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU711 (file) → G10, risque 0,048, normal | IA | 22,2 | 22,6 | 22,4 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU712 (file) → G11, risque 0,969, prioritaire | IA | 30,2 | 30,6 | 30,3 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU713 (file) → G15, risque 0,025, normal | IA | 37,5 | 37,9 | 37,6 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU714 (file) → G30, risque 0,029, normal | IA | 44,6 | 45,0 | 44,7 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU715 (file) → G31, risque 0,022, normal | IA | 52,4 | 52,8 | 52,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU716 (file) → G32, risque 0,033, normal | IA | 57,1 | 57,5 | 57,2 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU717 (file) → G18, risque 0,027, normal | IA | 60,8 | 61,2 | 60,9 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU718 (file) → G34, risque 0,058, normal | IA | 64,5 | 64,9 | 64,6 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU719 (file) → G35, risque 0,034, normal | IA | 67,9 | 68,3 | 68,0 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU720 (file) → G36, risque 0,181, normal | IA | 71,6 | 72,0 | 71,6 | 750 | oui |
| evt-0048 | FLIGHT_DELAY | vol=TU721 retard_min=20 passagers=200 correspond | TU721 (retard) → G37, risque 0,690, prioritaire | IA | 6,8 | 7,2 | 6,9 | 400 | oui |
| evt-0052 | FLIGHT_DELAY | vol=TU713 retard_min=45 passagers=150 correspond | TU713 (retard) → G15, risque 0,603, prioritaire | IA | 8,3 | 8,7 | 8,3 | 400 | oui |
| evt-0054 | FLIGHT_DELAY | vol=TU711 retard_min=55 passagers=180 correspond | TU711 (retard) → G10, risque 0,344, prioritaire | IA | 17,6 | 18,0 | 17,7 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,811, prioritaire | IA | 7,8 | 8,1 | — | 400 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 20,7 | 21,5 | 20,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 28,6 | 29,4 | 28,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 38,6 | 39,4 | 38,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 45,1 | 45,9 | 45,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 50,7 | 51,5 | 50,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 56,6 | 57,4 | 56,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 64,1 | 64,9 | 64,2 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 68,3 | 69,0 | 68,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 72,3 | 73,1 | 72,4 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 76,7 | 77,5 | 76,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 81,2 | 82,0 | 81,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 85,8 | 86,6 | — | 750 | oui |

**68 / 68 décisions dans leur budget.**

![Chronologie](chronologie.png)


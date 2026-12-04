# Chronologie : surcharge_fifo_1920

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -113,9 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -113,9 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,2 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.191 ms) zone=S1 personnes=41 |
| 15,5 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 17,7 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 20,2 | 10:01:08 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.164 ms) zone=S1 personnes=41 |
| 31,3 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 40,3 | 10:01:42 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 2.567 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 46,9 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 47,3 | 10:01:55 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 6.906 ms, bout en bout 27.016 ms |
| 47,3 | 10:02:00 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 60,3 | 10:02:08 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 8.974 ms) zone=S1 personnes=69 |
| 62,5 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 70,8 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 78,1 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 80,5 | 10:02:38 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 13.459 ms) zone=S1 personnes=75 |
| 93,8 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 100,3 | 10:03:07 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 18.009 ms) zone=S1 personnes=111 |
| 109,4 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 112,1 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 120,5 | 10:04:02 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 9.714 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 125,1 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 128,0 | 10:04:30 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.434 [IA], PRIORITAIRE, bande IA 38, T8 7.265 ms, bout en bout 47.409 ms |
| 128,0 | 10:04:35 | D | T6 | TU712 attend un bus (bande 38), dernier bus utile a 11:05:50 |
| 128,0 | 10:04:35 | D | T6 | TU712 : bus B1 obtenu a 10:04:35 apres 0.0 min d'attente |
| 128,0 | 10:04:35 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 140,3 | 10:04:54 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 2.427 ms) zone=S1 personnes=115 |
| 140,6 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 156,3 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 160,4 | 10:05:25 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 6.477 ms) zone=S1 personnes=149 |
| 160,5 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 171,9 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 180,4 | 10:05:54 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 11.200 ms) zone=S1 personnes=145 |
| 187,5 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 200,3 | 10:06:38 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 8.418 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 203,1 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 203,8 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 207,1 | 10:07:02 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 6.636 ms, bout en bout 86.548 ms |
| 207,2 | 10:07:07 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 218,9 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 220,5 | 10:07:03 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 15.219 ms) zone=S1 personnes=130 |
| 234,4 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 240,4 | 10:07:33 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 19.859 ms) zone=S1 personnes=129 |
| 250,1 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 257,8 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 260,4 | 10:08:41 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 4.112 ms) zone=S1 personnes=86 |
| 265,6 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 265,7 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 280,3 | 10:08:49 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 19.897 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 281,3 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 285,4 | 10:09:32 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 4.966 ms, bout en bout 104.953 ms |
| 285,4 | 10:09:37 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 296,9 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 298,4 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 300,2 | 10:09:50 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 8.577 ms) zone=S1 personnes=88 |
| 312,5 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 320,3 | 10:10:20 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 12.856 ms) zone=S1 personnes=59 |
| 328,0 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 340,3 | 10:10:50 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 17.386 ms) zone=S1 personnes=55 |
| 343,7 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 348,4 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 359,4 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 360,3 | 10:11:29 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 16.747 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 363,0 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 364,1 | 10:12:03 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 3.743 ms, bout en bout 143.609 ms |
| 364,2 | 10:12:08 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 375,2 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 380,4 | 10:12:37 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 1.641 ms) zone=S1 personnes=98 |
| 386,4 | 10:12:51 | C | T8 | attente a la securite : 9.8 min |
| 386,5 | 10:12:51 | D | T2 | zone S1 : 98 personnes, attente 9.8 min publiee |
| 390,6 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 390,7 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 392,8 | 10:13:03 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 6.341 ms, bout en bout 172.242 ms |
| 392,9 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 392,9 | 10:13:03 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.8 min de |
| 395,7 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 399,6 | 10:13:16 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.755 [IA], PRIORITAIRE, bande IA 44, T8 13.202 ms, bout en bout 179.103 ms |
| 399,7 | 10:13:17 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 400,2 | 10:13:06 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 5.999 ms) zone=S1 personnes=95 |
| 406,1 | 10:13:29 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.040 [IA], normal, bande IA 31, T8 19.639 ms, bout en bout 185.540 ms |
| 406,2 | 10:13:29 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 9.5 mi |
| 406,3 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 414,3 | 10:13:44 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 27.838 ms, bout en bout 193.739 ms |
| 414,4 | 10:13:45 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.5 min de |
| 420,2 | 10:13:36 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 10.394 ms) zone=S1 personnes=160 |
| 420,4 | 10:13:56 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.028 [IA], normal, bande IA 31, T8 33.960 ms, bout en bout 199.861 ms |
| 420,4 | 10:13:56 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 422,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 437,7 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 440,4 | 10:14:30 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 2.696 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 445,3 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 446,9 | 10:14:47 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 6.407 ms, bout en bout 186.424 ms |
| 447,0 | 10:14:47 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 453,1 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 453,2 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 460,3 | 10:14:45 | A | T0 | recu evt-0024 GATE_DOWN (transit 14.787 ms) porte=G12 cause=panne |
| 460,3 | 10:14:45 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 460,3 | 10:14:45 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 460,5 | 10:15:13 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 466,8 | 10:15:25 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.028 [IA], normal, bande IA 31, T8 6.358 ms, bout en bout 186.415 ms |
| 466,8 | 10:15:25 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 468,7 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 480,3 | 10:15:23 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 14.625 ms) zone=S1 personnes=156 |
| 484,6 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 495,0 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 500,0 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 500,3 | 10:15:53 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 19.005 ms) zone=S1 personnes=125 |
| 515,6 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 515,8 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 520,4 | 10:17:02 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 3.373 ms) zone=S1 personnes=116 |
| 521,3 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 531,2 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 532,7 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 536,9 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 540,3 | 10:17:43 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 1.870 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 545,9 | 10:17:57 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.030 [IA], normal, bande IA 31, T8 5.430 ms, bout en bout 245.611 ms |
| 545,9 | 10:17:57 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 546,7 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 560,4 | 10:18:10 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 7.813 ms) zone=S1 personnes=44 |
| 562,5 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 578,1 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 580,4 | 10:18:40 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 12.289 ms) zone=S1 personnes=40 |
| 593,9 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 600,3 | 10:19:10 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 16.574 ms) zone=S1 personnes=65 |
| 620,3 | 10:19:58 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 11.959 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 626,5 | 10:20:32 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.137 [IA], normal, bande IA 33, T8 6.032 ms, bout en bout 266.141 ms |
| 626,5 | 10:20:32 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 640,3 | 10:20:57 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.965 ms) zone=S1 personnes=71 |
| 660,4 | 10:21:04 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 17.487 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 667,9 | 10:21:51 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.967 [IA], PRIORITAIRE, bande IA 48, T8 7.297 ms, bout en bout 287.397 ms |
| 667,9 | 10:21:52 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 680,4 | 10:22:05 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 5.304 ms) zone=S1 personnes=115 |
| 700,3 | 10:22:35 | A | T0 | recu evt-0036 GATE_DOWN (transit 9.714 ms) porte=G33 cause=panne |
| 700,3 | 10:22:36 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 700,3 | 10:22:36 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 700,5 | 10:22:54 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 707,4 | 10:23:07 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.032 [IA], normal, bande IA 31, T8 6.919 ms, bout en bout 307.070 ms |
| 707,4 | 10:23:07 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 720,4 | 10:23:14 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 9.589 ms) zone=S1 personnes=114 |
| 740,4 | 10:23:57 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 7.407 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 747,5 | 10:24:24 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.042 [IA], normal, bande IA 31, T8 6.949 ms, bout en bout 347.233 ms |
| 747,6 | 10:24:24 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 760,3 | 10:24:41 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 4.529 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 767,4 | 10:25:02 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.071 [IA], normal, bande IA 31, T8 7.029 ms, bout en bout 367.148 ms |
| 767,5 | 10:25:03 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 780,4 | 10:25:01 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 14.027 ms) zone=S1 personnes=151 |
| 800,3 | 10:25:30 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 18.433 ms) zone=S1 personnes=145 |
| 820,2 | 10:26:39 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 2.737 ms) zone=S1 personnes=129 |
| 840,2 | 10:26:54 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 15.006 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 846,0 | 10:27:33 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.215 [IA], normal, bande IA 34, T8 5.610 ms, bout en bout 385.625 ms |
| 846,0 | 10:27:33 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 860,3 | 10:27:47 | A | T0 | recu evt-0044 GATE_RELEASE (transit 7.257 ms) porte=G12 cause=reparee |
| 860,3 | 10:27:48 | A | T0 | porte G12 liberee |
| 880,3 | 10:28:26 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 7.157 ms) zone=S1 personnes=130 |
| 886,0 | 10:28:50 | C | T8 | attente a la securite : 13.0 min |
| 886,1 | 10:28:50 | D | T2 | zone S1 : 130 personnes, attente 13.0 min publiee |
| 891,0 | 10:29:00 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.049 [IA], normal, bande IA 31, T8 4.950 ms, bout en bout 430.655 ms |
| 891,1 | 10:29:00 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 13.0 min d |
| 897,0 | 10:29:11 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.946 [IA], PRIORITAIRE, bande IA 48, T8 10.976 ms, bout en bout 436.681 ms |
| 897,1 | 10:29:11 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 900,8 | 10:28:57 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 11.676 ms) zone=S1 personnes=93 |
| 908,9 | 10:29:34 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 22.824 ms, bout en bout 448.530 ms |
| 909,0 | 10:29:34 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.3 mi |
| 916,2 | 10:29:48 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 30.166 ms, bout en bout 455.871 ms |
| 916,3 | 10:29:48 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.3 min de |
| 920,2 | 10:29:26 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 15.642 ms) zone=S1 personnes=88 |
| 920,7 | 10:29:57 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.026 [IA], normal, bande IA 31, T8 34.650 ms, bout en bout 460.356 ms |
| 920,7 | 10:29:57 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 8 |
| 924,2 | 10:30:03 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.045 [IA], normal, bande IA 31, T8 38.185 ms, bout en bout 463.891 ms |
| 924,3 | 10:30:04 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 8. |
| 927,6 | 10:30:10 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.033 [IA], normal, bande IA 31, T8 41.605 ms, bout en bout 467.311 ms |
| 927,7 | 10:30:10 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 8.8 min de |
| 931,3 | 10:30:17 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.069 [IA], normal, bande IA 31, T8 45.255 ms, bout en bout 470.961 ms |
| 931,3 | 10:30:17 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 934,7 | 10:30:24 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 48.660 ms, bout en bout 474.365 ms |
| 934,7 | 10:30:24 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 939,8 | 10:30:33 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.230 [IA], normal, bande IA 34, T8 53.770 ms, bout en bout 479.476 ms |
| 939,8 | 10:30:34 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 940,2 | 10:30:24 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 5.244 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 943,6 | 10:30:41 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 3.358 ms, bout en bout 443.323 ms |
| 943,6 | 10:30:41 | D | T6 | TU721 attend un bus (bande 45), dernier bus utile a 11:34:44 |
| 943,6 | 10:30:41 | D | T6 | TU721 : bus B2 obtenu a 10:30:41 apres 0.0 min d'attente |
| 943,6 | 10:30:41 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 960,2 | 10:31:13 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 0.280 ms) zone=S1 personnes=65 |
| 980,2 | 10:31:42 | A | T0 | recu evt-0050 GATE_RELEASE (transit 4.754 ms) porte=G33 cause=reparee |
| 980,2 | 10:31:42 | A | T0 | porte G33 liberee |
| 1000,3 | 10:32:21 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 4.640 ms) zone=S1 personnes=65 |
| 1020,3 | 10:32:32 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 19.049 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 1027,3 | 10:33:21 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.686 [IA], PRIORITAIRE, bande IA 43, T8 6.948 ms, bout en bout 486.934 ms |
| 1027,4 | 10:33:22 | D | T6 | TU713 attend un bus (bande 43), dernier bus utile a 11:35:06 |
| 1027,4 | 10:33:22 | D | T6 | TU713 : bus B3 obtenu a 10:33:22 apres 0.0 min d'attente |
| 1027,4 | 10:33:22 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 1040,3 | 10:33:29 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 9.156 ms) zone=S1 personnes=96 |
| 1060,4 | 10:34:11 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 7.637 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 1067,6 | 10:34:39 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.486 [IA], PRIORITAIRE, bande IA 39, T8 6.901 ms, bout en bout 527.159 ms |
| 1067,6 | 10:34:39 | D | T6 | TU711 attend un bus (bande 39), dernier bus utile a 11:46:06 |
| 1067,6 | 10:34:39 | D | T6 | TU711 : bus B4 obtenu a 10:34:39 apres 0.0 min d'attente |
| 1067,6 | 10:34:39 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B4 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 1080,5 | 10:34:58 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 3.427 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 1088,0 | 10:35:18 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.859 [IA], PRIORITAIRE, bande IA 46, T8 7.334 ms, bout en bout 547.620 ms |
| 1088,0 | 10:35:18 | D | T6 | TU722 attend un bus (bande 46), dernier bus utile a 11:42:12 |
| 1088,0 | 10:35:18 | D | T6 | TU722 : bus B5 obtenu a 10:35:19 apres 0.0 min d'attente |
| 1088,1 | 10:35:18 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 1100,3 | 10:35:16 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 13.683 ms) zone=S1 personnes=102 |
| 1120,3 | 10:35:46 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 17.939 ms) zone=S1 personnes=161 |
| 1140,3 | 10:36:54 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 2.362 ms) zone=S1 personnes=155 |
| 1160,4 | 10:37:25 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 6.431 ms) zone=S1 personnes=116 |
| 1386,2 | 10:44:51 | C | T8 | attente a la securite : 11.6 min |
| 1386,2 | 10:44:51 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 2683,5 | 11:26:21 | C | NET | liaison avec A perdue |
| 2683,7 | 11:26:22 | D | NET | liaison avec A perdue |
| 2984,4 | 11:35:59 | D | NET | liaison avec C perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 27,0 | 29,6 | 27,1 | 400 | oui |
| evt-0008 | QUEUE_LEVEL | zone=S1 personnes=115 | TU712 (retard) → G11, risque 0,434, prioritaire | IA | 47,4 | 49,9 | 47,5 | 400 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,037, normal | IA | 86,5 | 95,0 | 86,6 | 400 | oui |
| evt-0016 | QUEUE_LEVEL | zone=S1 personnes=88 | TU714 (retard) → G30, risque 0,030, normal | IA | 105,0 | 113,5 | 105,0 | 400 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU715 (retard) → G31, risque 0,030, normal | IA | 143,6 | 145,3 | 143,7 | 400 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU711 (file) → G10, risque 0,051, normal | IA | 172,2 | 173,9 | 172,4 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU712 (file) → G11, risque 0,755, prioritaire | IA | 179,1 | 180,8 | 179,2 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU713 (file) → G12, risque 0,040, normal | IA | 185,5 | 187,2 | 185,7 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU714 (file) → G30, risque 0,032, normal | IA | 193,7 | 195,4 | 193,9 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU715 (file) → G31, risque 0,028, normal | IA | 199,9 | 201,5 | 199,9 | 750 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,038, normal | IA | 186,4 | 189,1 | 186,5 | 400 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU713 (porte_hs) → G15, risque 0,028, normal | IA | 186,4 | 201,1 | 186,5 | 400 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,030, normal | IA | 245,6 | 247,5 | 245,7 | 400 | oui |
| evt-0033 | QUEUE_LEVEL | zone=S1 personnes=71 | TU718 (retard) → G34, risque 0,137, normal | IA | 266,1 | 267,1 | 266,2 | 400 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU712 (retard) → G11, risque 0,967, prioritaire | IA | 287,4 | 292,7 | 287,5 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU717 (porte_hs) → G18, risque 0,032, normal | IA | 307,1 | 311,6 | 307,1 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU719 (retard) → G35, risque 0,042, normal | IA | 347,2 | 351,8 | 347,3 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,071, normal | IA | 367,1 | 371,7 | 367,2 | 400 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU720 (retard) → G36, risque 0,215, normal | IA | 385,6 | 392,8 | 385,7 | 400 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU711 (file) → G10, risque 0,049, normal | IA | 430,7 | 437,8 | 430,8 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU712 (file) → G11, risque 0,946, prioritaire | IA | 436,7 | 443,9 | 436,8 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU713 (file) → G15, risque 0,031, normal | IA | 448,5 | 455,7 | 448,7 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU714 (file) → G30, risque 0,032, normal | IA | 455,9 | 463,0 | 455,9 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU715 (file) → G31, risque 0,026, normal | IA | 460,4 | 467,5 | 460,4 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU716 (file) → G32, risque 0,045, normal | IA | 463,9 | 471,1 | 464,0 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU717 (file) → G18, risque 0,033, normal | IA | 467,3 | 474,5 | 467,4 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU718 (file) → G34, risque 0,069, normal | IA | 471,0 | 478,1 | 471,0 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU719 (file) → G35, risque 0,039, normal | IA | 474,4 | 481,5 | 474,4 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU720 (file) → G36, risque 0,230, normal | IA | 479,5 | 486,6 | 479,5 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU721 (retard) → G37, risque 0,788, prioritaire | IA | 443,3 | 443,6 | 443,4 | 400 | **non** |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU713 (retard) → G15, risque 0,686, prioritaire | IA | 486,9 | 490,4 | 487,0 | 400 | **non** |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU711 (retard) → G10, risque 0,486, prioritaire | IA | 527,2 | 530,6 | 527,2 | 400 | **non** |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,859, prioritaire | IA | 547,6 | 551,1 | 547,7 | 400 | **non** |

**29 / 33 décisions dans leur budget.**

![Chronologie](chronologie.png)


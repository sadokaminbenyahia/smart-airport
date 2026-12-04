# Chronologie : surcharge_fifo_3840

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -112,2 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -112,2 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,2 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.192 ms) zone=S1 personnes=41 |
| 7,8 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 8,8 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 15,6 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 20,2 | 10:01:46 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.231 ms) zone=S1 personnes=41 |
| 23,4 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 31,3 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 35,4 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 39,2 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 40,2 | 10:02:20 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 11.466 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 46,6 | 10:02:44 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 6.247 ms, bout en bout 26.326 ms |
| 46,6 | 10:03:28 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 47,1 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 54,8 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 56,0 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 60,3 | 10:04:03 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 4.644 ms) zone=S1 personnes=69 |
| 62,6 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 70,3 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 78,2 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 80,2 | 10:04:33 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 16.823 ms) zone=S1 personnes=75 |
| 80,3 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 86,0 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 93,8 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 100,2 | 10:06:20 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 8.941 ms) zone=S1 personnes=111 |
| 101,7 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 101,8 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 109,5 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 117,2 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 120,3 | 10:07:53 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 4.838 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 125,0 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 126,9 | 10:08:18 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.434 [IA], PRIORITAIRE, bande IA 38, T8 6.415 ms, bout en bout 86.607 ms |
| 126,9 | 10:08:36 | D | T6 | TU712 attend un bus (bande 38), dernier bus utile a 11:05:50 |
| 126,9 | 10:08:36 | D | T6 | TU712 : bus B1 obtenu a 10:08:37 apres 0.0 min d'attente |
| 126,9 | 10:08:36 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 128,9 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 132,9 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 133,0 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 140,3 | 10:09:24 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 1.075 ms) zone=S1 personnes=115 |
| 140,7 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 148,5 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 149,3 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 156,4 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 160,2 | 10:09:53 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 13.267 ms) zone=S1 personnes=149 |
| 164,1 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 172,0 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 174,2 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 179,7 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 180,2 | 10:11:40 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 5.558 ms) zone=S1 personnes=145 |
| 181,5 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 187,5 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 195,4 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 195,6 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 196,5 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 197,9 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 200,2 | 10:13:02 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 4.330 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 203,2 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 205,7 | 10:13:22 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 5.303 ms, bout en bout 145.297 ms |
| 205,7 | 10:13:39 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 211,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 218,9 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 220,3 | 10:13:27 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 17.626 ms) zone=S1 personnes=130 |
| 222,8 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 226,6 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 226,7 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 234,4 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 240,3 | 10:15:14 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 9.937 ms) zone=S1 personnes=129 |
| 242,2 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 247,4 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 250,1 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 258,0 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 258,3 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 260,3 | 10:17:01 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 2.069 ms) zone=S1 personnes=86 |
| 260,8 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 265,6 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 266,4 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 268,4 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 273,5 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 280,3 | 10:17:09 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 19.994 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 281,3 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 287,0 | 10:18:35 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 6.543 ms, bout en bout 186.722 ms |
| 287,1 | 10:18:51 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 289,1 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 296,9 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 300,2 | 10:18:47 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 14.288 ms) zone=S1 personnes=88 |
| 320,3 | 10:20:34 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 6.493 ms) zone=S1 personnes=59 |
| 340,2 | 10:21:04 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 18.658 ms) zone=S1 personnes=55 |
| 360,3 | 10:22:22 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 18.548 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 366,9 | 10:23:42 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 6.510 ms, bout en bout 246.560 ms |
| 367,0 | 10:23:58 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 380,3 | 10:24:08 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 10.891 ms) zone=S1 personnes=98 |
| 388,0 | 10:25:18 | C | T8 | attente a la securite : 9.8 min |
| 388,1 | 10:25:19 | D | T2 | zone S1 : 98 personnes, attente 9.8 min publiee |
| 394,2 | 10:25:42 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 6.216 ms, bout en bout 273.881 ms |
| 394,3 | 10:25:43 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.8 min de |
| 400,2 | 10:25:54 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 3.184 ms) zone=S1 personnes=95 |
| 400,9 | 10:26:07 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.755 [IA], PRIORITAIRE, bande IA 44, T8 12.880 ms, bout en bout 280.545 ms |
| 401,0 | 10:26:09 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 407,2 | 10:26:32 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.040 [IA], normal, bande IA 31, T8 19.165 ms, bout en bout 286.831 ms |
| 407,3 | 10:26:33 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 9.5 mi |
| 414,7 | 10:27:00 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 26.653 ms, bout en bout 294.318 ms |
| 414,8 | 10:27:01 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.5 min de |
| 420,2 | 10:26:24 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 15.309 ms) zone=S1 personnes=160 |
| 420,4 | 10:27:22 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.028 [IA], normal, bande IA 31, T8 32.328 ms, bout en bout 299.993 ms |
| 420,4 | 10:27:23 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 440,2 | 10:27:56 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 11.438 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 446,7 | 10:29:03 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 6.343 ms, bout en bout 306.334 ms |
| 446,7 | 10:29:04 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 460,3 | 10:29:28 | A | T0 | recu evt-0024 GATE_DOWN (transit 7.444 ms) porte=G12 cause=panne |
| 460,3 | 10:29:28 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 460,3 | 10:29:28 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 460,5 | 10:29:56 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 466,8 | 10:30:21 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.028 [IA], normal, bande IA 31, T8 6.436 ms, bout en bout 326.459 ms |
| 466,9 | 10:30:21 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 480,3 | 10:30:45 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 7.333 ms) zone=S1 personnes=156 |
| 500,3 | 10:31:15 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 19.581 ms) zone=S1 personnes=125 |
| 520,3 | 10:33:02 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 11.736 ms) zone=S1 personnes=116 |
| 540,3 | 10:34:22 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 10.975 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 547,1 | 10:35:29 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.030 [IA], normal, bande IA 31, T8 6.608 ms, bout en bout 386.800 ms |
| 547,1 | 10:35:30 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 560,3 | 10:36:06 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 3.915 ms) zone=S1 personnes=44 |
| 580,4 | 10:36:36 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 16.127 ms) zone=S1 personnes=40 |
| 600,3 | 10:38:22 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 8.304 ms) zone=S1 personnes=65 |
| 620,3 | 10:39:48 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 6.060 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 625,8 | 10:40:31 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.137 [IA], normal, bande IA 33, T8 5.469 ms, bout en bout 445.556 ms |
| 625,9 | 10:40:32 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 640,3 | 10:41:26 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.591 ms) zone=S1 personnes=71 |
| 660,3 | 10:41:33 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 18.789 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 666,1 | 10:43:06 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.967 [IA], PRIORITAIRE, bande IA 48, T8 5.713 ms, bout en bout 465.803 ms |
| 666,1 | 10:43:07 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 680,3 | 10:43:13 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 12.774 ms) zone=S1 personnes=115 |
| 700,3 | 10:44:59 | A | T0 | recu evt-0036 GATE_DOWN (transit 4.869 ms) porte=G33 cause=panne |
| 700,3 | 10:45:00 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 700,3 | 10:45:00 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 700,5 | 10:45:17 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 706,8 | 10:45:42 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.032 [IA], normal, bande IA 31, T8 6.437 ms, bout en bout 506.516 ms |
| 706,9 | 10:45:43 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 720,3 | 10:46:16 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 4.712 ms) zone=S1 personnes=114 |
| 740,3 | 10:47:37 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 3.806 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 746,8 | 10:48:16 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.042 [IA], normal, bande IA 31, T8 6.448 ms, bout en bout 546.523 ms |
| 746,9 | 10:48:17 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 760,3 | 10:49:00 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 2.369 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 766,8 | 10:49:32 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.071 [IA], normal, bande IA 31, T8 6.401 ms, bout en bout 566.502 ms |
| 766,8 | 10:49:33 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 780,3 | 10:49:20 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 17.222 ms) zone=S1 personnes=151 |
| 800,4 | 10:51:07 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 9.339 ms) zone=S1 personnes=145 |
| 820,4 | 10:52:53 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 1.502 ms) zone=S1 personnes=129 |
| 840,2 | 10:53:08 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 17.492 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 846,4 | 10:54:38 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.215 [IA], normal, bande IA 34, T8 6.093 ms, bout en bout 606.091 ms |
| 846,5 | 10:54:39 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 860,4 | 10:54:41 | A | T0 | recu evt-0044 GATE_RELEASE (transit 13.680 ms) porte=G12 cause=reparee |
| 860,4 | 10:54:41 | A | T0 | porte G12 liberee |
| 880,2 | 10:55:57 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 13.589 ms) zone=S1 personnes=130 |
| 887,8 | 10:57:17 | C | T8 | attente a la securite : 13.0 min |
| 887,8 | 10:57:18 | D | T2 | zone S1 : 130 personnes, attente 13.0 min publiee |
| 893,2 | 10:57:38 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.049 [IA], normal, bande IA 31, T8 5.475 ms, bout en bout 652.903 ms |
| 893,3 | 10:57:39 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 13.0 min d |
| 897,7 | 10:57:55 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.946 [IA], PRIORITAIRE, bande IA 48, T8 9.969 ms, bout en bout 657.397 ms |
| 897,8 | 10:57:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 900,2 | 10:57:43 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 5.905 ms) zone=S1 personnes=93 |
| 901,8 | 10:58:11 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 13.994 ms, bout en bout 661.423 ms |
| 901,8 | 10:58:12 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.3 mi |
| 907,1 | 10:58:31 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 19.318 ms, bout en bout 666.746 ms |
| 907,1 | 10:58:32 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.3 min de |
| 911,4 | 10:58:48 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.026 [IA], normal, bande IA 31, T8 23.640 ms, bout en bout 671.068 ms |
| 911,5 | 10:58:49 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 916,4 | 10:59:07 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.045 [IA], normal, bande IA 31, T8 28.597 ms, bout en bout 676.026 ms |
| 916,4 | 10:59:08 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 920,1 | 10:59:21 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.033 [IA], normal, bande IA 31, T8 32.380 ms, bout en bout 679.808 ms |
| 920,2 | 10:58:13 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 18.123 ms) zone=S1 personnes=88 |
| 920,2 | 10:59:22 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 8.8 min de |
| 924,6 | 10:59:39 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.069 [IA], normal, bande IA 31, T8 36.861 ms, bout en bout 684.290 ms |
| 924,7 | 10:59:39 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 927,9 | 10:59:51 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 40.102 ms, bout en bout 687.531 ms |
| 927,9 | 10:59:52 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 931,6 | 11:00:05 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.230 [IA], normal, bande IA 34, T8 43.825 ms, bout en bout 691.253 ms |
| 931,6 | 11:00:06 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 940,2 | 10:59:50 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 12.886 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 943,4 | 11:00:50 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 3.075 ms, bout en bout 683.033 ms |
| 943,4 | 11:00:51 | D | T6 | TU721 attend un bus (bande 45), dernier bus utile a 11:34:44 |
| 943,4 | 11:00:51 | D | T6 | TU721 : bus B2 obtenu a 11:00:52 apres 0.0 min d'attente |
| 943,4 | 11:00:51 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 960,3 | 11:01:17 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 10.196 ms) zone=S1 personnes=65 |
| 980,3 | 11:03:04 | A | T0 | recu evt-0050 GATE_RELEASE (transit 2.318 ms) porte=G33 cause=reparee |
| 980,3 | 11:03:04 | A | T0 | porte G33 liberee |
| 1000,4 | 11:04:21 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 2.022 ms) zone=S1 personnes=65 |
| 1020,2 | 11:04:32 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 19.566 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 1026,2 | 11:06:09 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.686 [IA], PRIORITAIRE, bande IA 43, T8 5.862 ms, bout en bout 745.801 ms |
| 1026,2 | 11:06:09 | D | T6 | TU713 attend un bus (bande 43), dernier bus utile a 11:35:06 |
| 1026,2 | 11:06:09 | D | T6 | TU713 : bus B3 obtenu a 11:06:10 apres 0.0 min d'attente |
| 1026,2 | 11:06:09 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 1040,2 | 11:06:07 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 14.785 ms) zone=S1 personnes=96 |
| 1060,3 | 11:07:27 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 13.975 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 1067,1 | 11:08:46 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.486 [IA], PRIORITAIRE, bande IA 39, T8 6.761 ms, bout en bout 786.730 ms |
| 1067,2 | 11:08:47 | D | T6 | TU711 attend un bus (bande 39), dernier bus utile a 11:46:06 |
| 1067,2 | 11:08:47 | D | T6 | TU711 : bus B4 obtenu a 11:08:47 apres 0.0 min d'attente |
| 1067,2 | 11:08:47 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B4 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 1080,3 | 11:08:52 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 11.936 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 1085,4 | 11:09:56 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.859 [IA], PRIORITAIRE, bande IA 46, T8 5.056 ms, bout en bout 805.023 ms |
| 1085,5 | 11:09:57 | D | T6 | TU722 attend un bus (bande 46), dernier bus utile a 11:42:12 |
| 1085,5 | 11:09:57 | D | T6 | TU722 : bus B5 obtenu a 11:09:57 apres 0.0 min d'attente |
| 1085,5 | 11:09:57 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 1100,2 | 11:10:28 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 6.838 ms) zone=S1 personnes=102 |
| 1120,3 | 11:10:58 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 18.983 ms) zone=S1 personnes=161 |
| 1140,3 | 11:12:45 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 11.160 ms) zone=S1 personnes=155 |
| 1160,3 | 11:14:32 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 3.371 ms) zone=S1 personnes=116 |
| 1387,9 | 11:29:18 | C | T8 | attente a la securite : 11.6 min |
| 1387,9 | 11:29:18 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 2668,7 | 12:51:17 | C | NET | liaison avec A perdue |
| 2668,9 | 12:51:17 | D | NET | liaison avec A perdue |
| 2978,5 | 13:11:06 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0004 | QUEUE_LEVEL | zone=S1 personnes=69 | TU711 (retard) → G10, risque 0,052, normal | IA | 26,3 | 31,0 | 26,4 | 400 | oui |
| evt-0008 | QUEUE_LEVEL | zone=S1 personnes=115 | TU712 (retard) → G11, risque 0,434, prioritaire | IA | 86,6 | 87,7 | 86,7 | 400 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,037, normal | IA | 145,3 | 149,6 | 145,4 | 400 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU714 (retard) → G30, risque 0,030, normal | IA | 186,7 | 193,2 | 186,8 | 400 | oui |
| evt-0021 | QUEUE_LEVEL | zone=S1 personnes=95 | TU715 (retard) → G31, risque 0,030, normal | IA | 246,6 | 249,8 | 246,6 | 400 | oui |
| evt-0021 | QUEUE_LEVEL | zone=S1 personnes=95 | TU711 (file) → G10, risque 0,051, normal | IA | 273,9 | 277,1 | 274,0 | 750 | oui |
| evt-0021 | QUEUE_LEVEL | zone=S1 personnes=95 | TU712 (file) → G11, risque 0,755, prioritaire | IA | 280,5 | 283,7 | 280,7 | 750 | oui |
| evt-0021 | QUEUE_LEVEL | zone=S1 personnes=95 | TU713 (file) → G12, risque 0,040, normal | IA | 286,8 | 290,0 | 286,9 | 750 | oui |
| evt-0021 | QUEUE_LEVEL | zone=S1 personnes=95 | TU714 (file) → G30, risque 0,032, normal | IA | 294,3 | 297,5 | 294,4 | 750 | oui |
| evt-0021 | QUEUE_LEVEL | zone=S1 personnes=95 | TU715 (file) → G31, risque 0,028, normal | IA | 300,0 | 303,2 | 300,0 | 750 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU716 (retard) → G32, risque 0,038, normal | IA | 306,3 | 313,7 | 306,4 | 400 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU713 (porte_hs) → G15, risque 0,028, normal | IA | 326,5 | 333,8 | 326,5 | 400 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU717 (retard) → G33, risque 0,030, normal | IA | 386,8 | 390,7 | 386,9 | 400 | oui |
| evt-0033 | QUEUE_LEVEL | zone=S1 personnes=71 | TU718 (retard) → G34, risque 0,137, normal | IA | 445,6 | 446,2 | 445,6 | 400 | **non** |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU712 (retard) → G11, risque 0,967, prioritaire | IA | 465,8 | 468,2 | 465,9 | 400 | **non** |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU717 (porte_hs) → G18, risque 0,032, normal | IA | 506,5 | 508,9 | 506,6 | 400 | **non** |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU719 (retard) → G35, risque 0,042, normal | IA | 546,5 | 548,9 | 546,6 | 400 | **non** |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,071, normal | IA | 566,5 | 568,9 | 566,6 | 400 | **non** |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU720 (retard) → G36, risque 0,215, normal | IA | 606,1 | 612,0 | 606,2 | 400 | **non** |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU711 (file) → G10, risque 0,049, normal | IA | 652,9 | 658,8 | 653,0 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU712 (file) → G11, risque 0,946, prioritaire | IA | 657,4 | 663,3 | 657,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU713 (file) → G15, risque 0,031, normal | IA | 661,4 | 667,3 | 661,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU714 (file) → G30, risque 0,032, normal | IA | 666,7 | 672,7 | 666,8 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU715 (file) → G31, risque 0,026, normal | IA | 671,1 | 677,0 | 671,1 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU716 (file) → G32, risque 0,045, normal | IA | 676,0 | 681,9 | 676,1 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU717 (file) → G18, risque 0,033, normal | IA | 679,8 | 685,7 | 679,9 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU718 (file) → G34, risque 0,069, normal | IA | 684,3 | 690,2 | 684,4 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU719 (file) → G35, risque 0,039, normal | IA | 687,5 | 693,4 | 687,6 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU720 (file) → G36, risque 0,230, normal | IA | 691,3 | 697,2 | 691,3 | 750 | oui |
| evt-0051 | QUEUE_LEVEL | zone=S1 personnes=65 | TU721 (retard) → G37, risque 0,788, prioritaire | IA | 683,0 | 685,1 | 683,1 | 400 | **non** |
| evt-0056 | QUEUE_LEVEL | zone=S1 personnes=102 | TU713 (retard) → G15, risque 0,686, prioritaire | IA | 745,8 | 752,6 | 745,9 | 400 | **non** |
| evt-0056 | QUEUE_LEVEL | zone=S1 personnes=102 | TU711 (retard) → G10, risque 0,486, prioritaire | IA | 786,7 | 793,6 | 786,8 | 400 | **non** |
| evt-0056 | QUEUE_LEVEL | zone=S1 personnes=102 | TU722 (retard) → G38, risque 0,859, prioritaire | IA | 805,0 | 811,9 | 805,1 | 400 | **non** |

**23 / 33 décisions dans leur budget.**

![Chronologie](chronologie.png)


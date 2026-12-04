# Chronologie : surcharge_fifo_960

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -108,8 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -108,7 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,3 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.270 ms) zone=S1 personnes=41 |
| 31,5 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 31,9 | 10:01:00 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.333 ms) zone=S1 personnes=41 |
| 35,8 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 51,9 | 10:01:19 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 0.380 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 58,7 | 10:01:25 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 6.607 ms, bout en bout 22.525 ms |
| 58,7 | 10:01:26 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 62,7 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 72,0 | 10:01:38 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 0.275 ms) zone=S1 personnes=69 |
| 94,0 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 94,4 | 10:02:00 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 0.333 ms) zone=S1 personnes=75 |
| 125,2 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 125,6 | 10:02:30 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 0.420 ms) zone=S1 personnes=111 |
| 141,9 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 145,7 | 10:02:49 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 0.290 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 151,8 | 10:02:54 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.434 [IA], PRIORITAIRE, bande IA 38, T8 5.915 ms, bout en bout 9.588 ms |
| 151,8 | 10:02:55 | D | T6 | TU712 attend un bus (bande 38), dernier bus utile a 11:05:50 |
| 151,8 | 10:02:55 | D | T6 | TU712 : bus B1 obtenu a 10:02:55 apres 0.0 min d'attente |
| 151,8 | 10:02:55 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 156,4 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 165,7 | 10:03:08 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 0.209 ms) zone=S1 personnes=115 |
| 187,7 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 187,9 | 10:03:30 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 0.158 ms) zone=S1 personnes=149 |
| 218,9 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 219,2 | 10:04:00 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 0.278 ms) zone=S1 personnes=145 |
| 224,0 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 239,3 | 10:04:19 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 0.335 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 246,7 | 10:04:26 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 7.223 ms, bout en bout 22.350 ms |
| 246,8 | 10:04:26 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 250,2 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 259,4 | 10:04:38 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 0.243 ms) zone=S1 personnes=130 |
| 281,3 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 281,7 | 10:05:00 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 0.300 ms) zone=S1 personnes=129 |
| 312,6 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 312,9 | 10:05:30 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 0.288 ms) zone=S1 personnes=86 |
| 321,0 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 333,0 | 10:05:49 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.255 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 340,4 | 10:05:56 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 7.272 ms, bout en bout 19.170 ms |
| 340,5 | 10:05:56 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 343,9 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 353,1 | 10:06:08 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 0.235 ms) zone=S1 personnes=88 |
| 375,3 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 375,6 | 10:06:30 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 0.294 ms) zone=S1 personnes=59 |
| 391,3 | 10:06:45 | C | T8 | attente a la securite : 5.9 min |
| 391,3 | 10:06:45 | D | T2 | zone S1 : 59 personnes, attente 5.9 min publiee |
| 406,5 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 406,7 | 10:07:00 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 0.252 ms) zone=S1 personnes=55 |
| 407,4 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 426,8 | 10:07:19 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 0.144 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 431,8 | 10:07:24 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.025 [IA], normal, bande IA 30, T8 4.917 ms, bout en bout 24.238 ms |
| 431,8 | 10:07:24 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 437,5 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 446,8 | 10:07:38 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 0.195 ms) zone=S1 personnes=98 |
| 468,9 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 469,3 | 10:08:00 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 0.369 ms) zone=S1 personnes=95 |
| 500,2 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 500,4 | 10:08:30 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 0.244 ms) zone=S1 personnes=160 |
| 515,8 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 520,8 | 10:08:49 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 0.394 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 528,6 | 10:08:56 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 7.694 ms, bout en bout 12.369 ms |
| 528,6 | 10:08:57 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 531,5 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 531,6 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 540,5 | 10:09:08 | A | T0 | recu evt-0024 GATE_DOWN (transit 0.260 ms) porte=G12 cause=panne |
| 540,5 | 10:09:08 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 540,5 | 10:09:08 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 540,7 | 10:09:08 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 547,3 | 10:09:14 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 6.686 ms, bout en bout 15.547 ms |
| 547,3 | 10:09:15 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 560,4 | 10:09:27 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 0.110 ms) zone=S1 personnes=156 |
| 562,5 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 580,5 | 10:09:47 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 0.178 ms) zone=S1 personnes=125 |
| 594,0 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 597,1 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 600,8 | 10:10:06 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 0.400 ms) zone=S1 personnes=116 |
| 620,7 | 10:10:22 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 3.760 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 625,1 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 627,3 | 10:10:31 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.024 [IA], normal, bande IA 30, T8 6.444 ms, bout en bout 26.437 ms |
| 627,3 | 10:10:31 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 640,5 | 10:10:44 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 0.194 ms) zone=S1 personnes=44 |
| 656,4 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 660,5 | 10:11:03 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 0.335 ms) zone=S1 personnes=40 |
| 687,7 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 688,1 | 10:11:30 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 0.352 ms) zone=S1 personnes=65 |
| 697,0 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 708,4 | 10:11:49 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 0.539 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 715,5 | 10:11:56 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.086 [IA], normal, bande IA 32, T8 6.999 ms, bout en bout 17.992 ms |
| 715,6 | 10:11:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 719,0 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 726,2 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 728,4 | 10:12:08 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.231 ms) zone=S1 personnes=71 |
| 748,3 | 10:12:26 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 2.271 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 750,2 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 755,4 | 10:12:34 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.953 [IA], PRIORITAIRE, bande IA 48, T8 6.900 ms, bout en bout 26.872 ms |
| 755,4 | 10:12:34 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 768,3 | 10:12:47 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 0.340 ms) zone=S1 personnes=115 |
| 781,4 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 781,7 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 785,5 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 788,3 | 10:13:06 | A | T0 | recu evt-0036 GATE_DOWN (transit 0.361 ms) porte=G33 cause=panne |
| 788,4 | 10:13:06 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 788,4 | 10:13:06 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 788,6 | 10:13:06 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 791,7 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 795,4 | 10:13:13 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 6.921 ms, bout en bout 13.605 ms |
| 795,5 | 10:13:13 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 808,2 | 10:13:25 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 0.114 ms) zone=S1 personnes=114 |
| 812,6 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 828,2 | 10:13:42 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 2.932 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 835,2 | 10:13:51 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 6.868 ms, bout en bout 46.819 ms |
| 835,3 | 10:13:51 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 843,8 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 848,1 | 10:13:48 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 16.556 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 854,0 | 10:14:09 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.053 [IA], normal, bande IA 31, T8 5.738 ms, bout en bout 45.707 ms |
| 854,0 | 10:14:09 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 868,1 | 10:14:08 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 15.691 ms) zone=S1 personnes=151 |
| 875,1 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 888,2 | 10:14:38 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 4.374 ms) zone=S1 personnes=145 |
| 890,7 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 891,2 | 10:14:45 | C | T8 | attente a la securite : 14.5 min |
| 891,3 | 10:14:45 | D | T2 | zone S1 : 145 personnes, attente 14.5 min publiee |
| 897,9 | 10:14:51 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.064 [IA], normal, bande IA 31, T8 6.678 ms, bout en bout 49.715 ms |
| 898,0 | 10:14:51 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.5 min d |
| 904,4 | 10:14:57 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 13.210 ms, bout en bout 56.247 ms |
| 904,6 | 10:14:58 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 906,4 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 906,5 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 908,1 | 10:14:49 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 13.216 ms) zone=S1 personnes=129 |
| 911,8 | 10:15:04 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.048 [IA], normal, bande IA 31, T8 20.543 ms, bout en bout 63.580 ms |
| 911,9 | 10:15:05 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.9 m |
| 917,1 | 10:15:09 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.043 [IA], normal, bande IA 31, T8 25.860 ms, bout en bout 68.897 ms |
| 917,2 | 10:15:10 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.9 min d |
| 921,7 | 10:15:14 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.025 [IA], normal, bande IA 30, T8 30.439 ms, bout en bout 73.476 ms |
| 921,7 | 10:15:14 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 926,0 | 10:15:18 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.062 [IA], normal, bande IA 31, T8 34.738 ms, bout en bout 77.775 ms |
| 926,0 | 10:15:18 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 928,1 | 10:15:04 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 17.437 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 930,6 | 10:15:22 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.045 [IA], normal, bande IA 31, T8 39.330 ms, bout en bout 82.367 ms |
| 930,6 | 10:15:23 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 12.9 min d |
| 934,0 | 10:15:26 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.114 [IA], normal, bande IA 32, T8 42.758 ms, bout en bout 85.795 ms |
| 934,0 | 10:15:26 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 937,5 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 937,8 | 10:15:29 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 46.606 ms, bout en bout 89.644 ms |
| 937,9 | 10:15:30 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 944,1 | 10:15:35 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.288 [IA], normal, bande IA 35, T8 15.974 ms, bout en bout 35.974 ms |
| 944,1 | 10:15:36 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 948,1 | 10:15:38 | A | T0 | recu evt-0044 GATE_RELEASE (transit 1.707 ms) porte=G12 cause=reparee |
| 948,1 | 10:15:38 | A | T0 | porte G12 liberee |
| 968,1 | 10:15:57 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 1.602 ms) zone=S1 personnes=130 |
| 968,8 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 988,1 | 10:16:08 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 10.597 ms) zone=S1 personnes=93 |
| 989,6 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 1000,0 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 1008,1 | 10:16:19 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 19.417 ms) zone=S1 personnes=88 |
| 1028,3 | 10:16:39 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 18.550 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 1031,4 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 1031,6 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 1035,4 | 10:17:03 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.818 [IA], PRIORITAIRE, bande IA 46, T8 6.940 ms, bout en bout 27.196 ms |
| 1035,4 | 10:17:03 | D | T6 | TU721 attend un bus (bande 46), dernier bus utile a 11:34:44 |
| 1035,4 | 10:17:03 | D | T6 | TU721 : bus B2 obtenu a 10:17:04 apres 0.0 min d'attente |
| 1035,5 | 10:17:03 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 1042,9 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 1048,3 | 10:17:08 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 8.205 ms) zone=S1 personnes=65 |
| 1062,6 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 1065,7 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 1068,2 | 10:17:19 | A | T0 | recu evt-0050 GATE_RELEASE (transit 16.933 ms) porte=G33 cause=reparee |
| 1068,2 | 10:17:19 | A | T0 | porte G33 liberee |
| 1074,2 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 1088,3 | 10:17:38 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 16.780 ms) zone=S1 personnes=65 |
| 1094,0 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 1108,2 | 10:18:08 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 5.458 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 1115,8 | 10:18:20 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.736 [IA], PRIORITAIRE, bande IA 44, T8 7.391 ms, bout en bout 67.399 ms |
| 1115,8 | 10:18:20 | D | T6 | TU713 attend un bus (bande 44), dernier bus utile a 11:35:06 |
| 1115,8 | 10:18:20 | D | T6 | TU713 : bus B3 obtenu a 10:18:21 apres 0.0 min d'attente |
| 1115,8 | 10:18:20 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 1125,3 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 1128,2 | 10:18:27 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 5.633 ms) zone=S1 personnes=96 |
| 1148,2 | 10:18:49 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 2.482 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 1156,0 | 10:18:59 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.529 [IA], PRIORITAIRE, bande IA 40, T8 7.634 ms, bout en bout 87.752 ms |
| 1156,0 | 10:18:59 | D | T6 | TU711 attend un bus (bande 40), dernier bus utile a 11:46:06 |
| 1156,0 | 10:18:59 | D | T6 | TU711 : bus B4 obtenu a 10:19:00 apres 0.0 min d'attente |
| 1156,1 | 10:18:59 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B4 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 1156,4 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 1168,3 | 10:18:57 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 14.191 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 1175,7 | 10:19:18 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.879 [IA], PRIORITAIRE, bande IA 47, T8 7.184 ms, bout en bout 87.312 ms |
| 1175,7 | 10:19:18 | D | T6 | TU722 attend un bus (bande 47), dernier bus utile a 11:42:12 |
| 1175,7 | 10:19:18 | D | T6 | TU722 : bus B5 obtenu a 10:19:18 apres 0.0 min d'attente |
| 1175,7 | 10:19:18 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 1187,9 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 1188,2 | 10:19:16 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 14.265 ms) zone=S1 personnes=102 |
| 1208,3 | 10:19:46 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 2.950 ms) zone=S1 personnes=161 |
| 1228,4 | 10:19:57 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 12.002 ms) zone=S1 personnes=155 |
| 1248,2 | 10:20:27 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 0.429 ms) zone=S1 personnes=116 |
| 1391,2 | 10:22:45 | C | T8 | attente a la securite : 11.6 min |
| 1391,3 | 10:22:45 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 1396,5 | 10:22:50 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 5.238 ms, bout en bout 208.189 ms |
| 1396,6 | 10:22:50 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B4 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 1402,8 | 10:22:56 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 11.598 ms, bout en bout 214.550 ms |
| 1402,9 | 10:22:56 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 1409,7 | 10:23:02 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 18.408 ms, bout en bout 221.359 ms |
| 1409,8 | 10:23:03 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 1415,9 | 10:23:08 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 24.640 ms, bout en bout 227.591 ms |
| 1415,9 | 10:23:09 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 1420,5 | 10:23:13 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 29.203 ms, bout en bout 232.154 ms |
| 1420,5 | 10:23:13 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 1426,8 | 10:23:19 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 35.533 ms, bout en bout 238.485 ms |
| 1426,8 | 10:23:19 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 1433,1 | 10:23:25 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 41.842 ms, bout en bout 244.794 ms |
| 1433,1 | 10:23:25 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 1440,0 | 10:23:31 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 48.738 ms, bout en bout 251.690 ms |
| 1440,0 | 10:23:32 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 1443,9 | 10:23:35 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 52.621 ms, bout en bout 255.572 ms |
| 1443,9 | 10:23:35 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 1447,9 | 10:23:39 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 56.684 ms, bout en bout 259.635 ms |
| 1448,0 | 10:23:39 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 1452,4 | 10:23:43 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 61.141 ms, bout en bout 264.092 ms |
| 1452,4 | 10:23:44 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 1456,4 | 10:23:47 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 65.198 ms, bout en bout 268.150 ms |
| 1456,5 | 10:23:47 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 2783,4 | 10:45:01 | C | NET | liaison avec A perdue |
| 2783,5 | 10:45:01 | D | NET | liaison avec A perdue |
| 3122,1 | 10:50:26 | D | NET | liaison avec C perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 22,5 | 22,9 | 22,6 | 400 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,434, prioritaire | IA | 9,6 | 9,9 | 9,7 | 400 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,037, normal | IA | 22,4 | 22,7 | 22,4 | 400 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,030, normal | IA | 19,2 | 19,4 | 19,2 | 400 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,025, normal | IA | 24,2 | 24,4 | 24,3 | 400 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,038, normal | IA | 12,4 | 12,8 | 12,4 | 400 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU713 (porte_hs) → G15, risque 0,019, normal | IA | 15,5 | 15,7 | 15,6 | 400 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,024, normal | IA | 26,4 | 30,2 | 26,5 | 400 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,086, normal | IA | 18,0 | 18,6 | 18,1 | 400 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,953, prioritaire | IA | 26,9 | 29,2 | 26,9 | 400 | oui |
| evt-0037 | QUEUE_LEVEL | zone=S1 personnes=114 | TU717 (porte_hs) → G18, risque 0,027, normal | IA | 13,6 | 13,7 | 13,7 | 400 | oui |
| evt-0038 | FLIGHT_DELAY | vol=TU719 retard_min=10 passagers=150 correspond | TU719 (retard) → G35, risque 0,037, normal | IA | 46,8 | 49,8 | 46,9 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,053, normal | IA | 45,7 | 62,3 | 45,8 | 400 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU711 (file) → G10, risque 0,064, normal | IA | 49,7 | 54,1 | 49,8 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 56,2 | 60,6 | 56,4 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU713 (file) → G15, risque 0,048, normal | IA | 63,6 | 68,0 | 63,7 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU714 (file) → G30, risque 0,043, normal | IA | 68,9 | 73,3 | 69,0 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU715 (file) → G31, risque 0,025, normal | IA | 73,5 | 77,9 | 73,5 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU716 (file) → G32, risque 0,062, normal | IA | 77,8 | 82,2 | 77,8 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU717 (file) → G18, risque 0,045, normal | IA | 82,4 | 86,8 | 82,4 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU718 (file) → G34, risque 0,114, normal | IA | 85,8 | 90,2 | 85,9 | 750 | oui |
| evt-0041 | QUEUE_LEVEL | zone=S1 personnes=145 | TU719 (file) → G35, risque 0,037, normal | IA | 89,6 | 94,0 | 89,7 | 750 | oui |
| evt-0045 | QUEUE_LEVEL | zone=S1 personnes=130 | TU720 (retard) → G36, risque 0,288, normal | IA | 36,0 | 37,6 | 36,0 | 400 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU721 (retard) → G37, risque 0,818, prioritaire | IA | 27,2 | 35,4 | 27,3 | 400 | oui |
| evt-0052 | FLIGHT_DELAY | vol=TU713 retard_min=45 passagers=150 correspond | TU713 (retard) → G15, risque 0,736, prioritaire | IA | 67,4 | 72,9 | 67,5 | 400 | oui |
| evt-0054 | FLIGHT_DELAY | vol=TU711 retard_min=55 passagers=180 correspond | TU711 (retard) → G10, risque 0,529, prioritaire | IA | 87,8 | 90,3 | 87,8 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,879, prioritaire | IA | 87,3 | 101,5 | 87,4 | 400 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 208,2 | 208,6 | 208,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 214,6 | 215,0 | 214,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 221,4 | 221,8 | 221,5 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 227,6 | 228,0 | 227,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 232,2 | 232,6 | 232,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 238,5 | 238,9 | 238,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 244,8 | 245,2 | 244,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 251,7 | 252,1 | 251,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 255,6 | 256,0 | 255,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 259,6 | 260,1 | 259,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 264,1 | 264,5 | 264,2 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 268,1 | 268,6 | 268,2 | 750 | oui |

**39 / 39 décisions dans leur budget.**

![Chronologie](chronologie.png)


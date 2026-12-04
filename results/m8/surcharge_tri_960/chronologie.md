# Chronologie : surcharge_tri_960

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -281,5 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -281,5 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,2 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.186 ms) zone=S1 personnes=41 |
| 31,3 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 31,5 | 10:01:00 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.142 ms) zone=S1 personnes=41 |
| 35,5 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 51,6 | 10:01:19 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 0.117 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 57,1 | 10:01:24 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 5.405 ms, bout en bout 21.470 ms |
| 57,1 | 10:01:24 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 62,7 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 71,5 | 10:01:38 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 0.190 ms) zone=S1 personnes=69 |
| 93,9 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 94,1 | 10:02:00 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 0.228 ms) zone=S1 personnes=75 |
| 125,1 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 125,3 | 10:02:30 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 0.143 ms) zone=S1 personnes=111 |
| 141,8 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 145,3 | 10:02:49 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 0.159 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 150,9 | 10:02:54 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.434 [IA], PRIORITAIRE, bande IA 38, T8 5.461 ms, bout en bout 8.856 ms |
| 150,9 | 10:02:54 | D | T6 | TU712 attend un bus (bande 38), dernier bus utile a 11:05:50 |
| 150,9 | 10:02:54 | D | T6 | TU712 : bus B1 obtenu a 10:02:55 apres 0.0 min d'attente |
| 150,9 | 10:02:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 156,5 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 165,4 | 10:03:08 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 0.206 ms) zone=S1 personnes=115 |
| 187,7 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 187,9 | 10:03:30 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 0.203 ms) zone=S1 personnes=149 |
| 218,6 | 10:03:59 | C | T8 | attente a la securite : 14.9 min |
| 218,7 | 10:03:59 | D | T2 | zone S1 : 149 personnes, attente 14.9 min publiee |
| 218,8 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 219,0 | 10:04:00 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 0.173 ms) zone=S1 personnes=145 |
| 224,1 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 224,9 | 10:04:05 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.068 [IA], normal, bande IA 31, T8 6.300 ms, bout en bout 37.030 ms |
| 225,0 | 10:04:05 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.5 min d |
| 232,6 | 10:04:12 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 14.025 ms, bout en bout 44.754 ms |
| 232,7 | 10:04:13 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 239,1 | 10:04:19 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 0.205 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 245,3 | 10:04:24 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.066 [IA], normal, bande IA 31, T8 6.136 ms, bout en bout 20.956 ms |
| 245,4 | 10:04:25 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 250,1 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 259,2 | 10:04:38 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 0.221 ms) zone=S1 personnes=130 |
| 281,4 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 281,7 | 10:05:00 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 0.255 ms) zone=S1 personnes=129 |
| 312,6 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 312,8 | 10:05:30 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 0.172 ms) zone=S1 personnes=86 |
| 320,9 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 332,9 | 10:05:49 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.152 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 339,2 | 10:05:55 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 6.184 ms, bout en bout 18.121 ms |
| 339,3 | 10:05:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 343,8 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 352,9 | 10:06:08 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 0.184 ms) zone=S1 personnes=88 |
| 375,1 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 375,4 | 10:06:30 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 0.226 ms) zone=S1 personnes=59 |
| 406,4 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 406,6 | 10:07:00 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 0.165 ms) zone=S1 personnes=55 |
| 407,3 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 426,7 | 10:07:19 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 0.169 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 431,9 | 10:07:24 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.031 [IA], normal, bande IA 31, T8 5.033 ms, bout en bout 24.325 ms |
| 431,9 | 10:07:24 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 437,6 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 446,6 | 10:07:38 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 0.166 ms) zone=S1 personnes=98 |
| 468,9 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 469,1 | 10:08:00 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 0.183 ms) zone=S1 personnes=95 |
| 500,1 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 500,3 | 10:08:30 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 0.167 ms) zone=S1 personnes=160 |
| 515,7 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 520,4 | 10:08:49 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 0.147 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 525,6 | 10:08:54 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.069 [IA], normal, bande IA 31, T8 5.105 ms, bout en bout 9.772 ms |
| 525,6 | 10:08:54 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 531,4 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 531,6 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 540,4 | 10:09:08 | A | T0 | recu evt-0024 GATE_DOWN (transit 0.228 ms) porte=G12 cause=panne |
| 540,4 | 10:09:08 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 540,4 | 10:09:08 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 540,6 | 10:09:08 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 545,9 | 10:09:13 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.050 [IA], normal, bande IA 31, T8 5.374 ms, bout en bout 14.213 ms |
| 546,1 | 10:09:14 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 560,4 | 10:09:27 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 0.108 ms) zone=S1 personnes=156 |
| 562,6 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 580,4 | 10:09:46 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 0.206 ms) zone=S1 personnes=125 |
| 593,9 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 597,0 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 600,4 | 10:10:06 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 0.239 ms) zone=S1 personnes=116 |
| 620,5 | 10:10:22 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 3.461 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 625,0 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 627,6 | 10:10:31 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.033 [IA], normal, bande IA 31, T8 6.977 ms, bout en bout 27.113 ms |
| 627,6 | 10:10:32 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 640,4 | 10:10:44 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 0.181 ms) zone=S1 personnes=44 |
| 656,3 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 660,4 | 10:11:03 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 0.164 ms) zone=S1 personnes=40 |
| 687,8 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 688,0 | 10:11:30 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 0.145 ms) zone=S1 personnes=65 |
| 697,0 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 708,0 | 10:11:49 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 0.211 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 714,8 | 10:11:55 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.185 [IA], normal, bande IA 34, T8 6.660 ms, bout en bout 17.583 ms |
| 714,8 | 10:11:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 718,6 | 10:11:59 | C | T8 | attente a la securite : 6.5 min |
| 718,7 | 10:11:59 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 718,8 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 726,1 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 728,0 | 10:12:08 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.217 ms) zone=S1 personnes=71 |
| 728,1 | 10:12:08 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 9.509 ms, bout en bout 40.161 ms |
| 728,2 | 10:12:08 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 7.1 min de |
| 735,2 | 10:12:15 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.520 [IA], PRIORITAIRE, bande IA 40, T8 16.586 ms, bout en bout 47.239 ms |
| 735,3 | 10:12:15 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 739,4 | 10:12:19 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 20.804 ms, bout en bout 51.456 ms |
| 739,5 | 10:12:19 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 7.1 mi |
| 743,5 | 10:12:23 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 24.888 ms, bout en bout 55.540 ms |
| 743,6 | 10:12:23 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 7.1 min de |
| 747,6 | 10:12:27 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 28.958 ms, bout en bout 59.611 ms |
| 747,6 | 10:12:27 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 7 |
| 748,0 | 10:12:26 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 1.956 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 750,0 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 751,7 | 10:12:31 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 33.053 ms, bout en bout 63.705 ms |
| 751,7 | 10:12:31 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 7. |
| 755,5 | 10:12:34 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 36.927 ms, bout en bout 67.580 ms |
| 755,6 | 10:12:35 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 759,7 | 10:12:38 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.077 [IA], normal, bande IA 31, T8 41.123 ms, bout en bout 71.775 ms |
| 759,8 | 10:12:39 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 763,7 | 10:12:42 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 15.657 ms, bout en bout 35.665 ms |
| 763,7 | 10:12:42 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 768,0 | 10:12:47 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 0.084 ms) zone=S1 personnes=115 |
| 781,3 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 781,4 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 785,4 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 788,0 | 10:13:06 | A | T0 | recu evt-0036 GATE_DOWN (transit 0.157 ms) porte=G33 cause=panne |
| 788,0 | 10:13:06 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 788,0 | 10:13:06 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 788,2 | 10:13:06 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 791,7 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 793,4 | 10:13:11 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.026 [IA], normal, bande IA 31, T8 5.314 ms, bout en bout 11.958 ms |
| 793,4 | 10:13:11 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 808,0 | 10:13:25 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 2.570 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 812,6 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 813,5 | 10:13:30 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.032 [IA], normal, bande IA 31, T8 5.419 ms, bout en bout 25.502 ms |
| 813,6 | 10:13:30 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 828,1 | 10:13:44 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 16.360 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 833,6 | 10:13:49 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.044 [IA], normal, bande IA 31, T8 5.393 ms, bout en bout 25.509 ms |
| 833,6 | 10:13:50 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 843,9 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 848,0 | 10:13:49 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 15.496 ms) zone=S1 personnes=151 |
| 868,1 | 10:14:19 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 4.144 ms) zone=S1 personnes=145 |
| 875,1 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 888,1 | 10:14:42 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 0.179 ms) zone=S1 personnes=129 |
| 890,6 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 906,4 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 906,5 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 908,0 | 10:15:01 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 0.245 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 913,7 | 10:15:06 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.107 [IA], normal, bande IA 32, T8 5.641 ms, bout en bout 22.827 ms |
| 913,8 | 10:15:07 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 928,0 | 10:15:19 | A | T0 | recu evt-0044 GATE_RELEASE (transit 1.636 ms) porte=G12 cause=reparee |
| 928,0 | 10:15:19 | A | T0 | porte G12 liberee |
| 937,5 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 948,0 | 10:15:38 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 1.536 ms) zone=S1 personnes=130 |
| 968,1 | 10:15:49 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 10.518 ms) zone=S1 personnes=93 |
| 968,9 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 988,1 | 10:16:18 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 0.201 ms) zone=S1 personnes=88 |
| 989,7 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 1000,1 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 1008,1 | 10:16:37 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 0.168 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 1015,1 | 10:16:43 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.610 [IA], PRIORITAIRE, bande IA 42, T8 6.808 ms, bout en bout 25.134 ms |
| 1015,1 | 10:16:44 | D | T6 | TU721 attend un bus (bande 42), dernier bus utile a 11:34:44 |
| 1015,1 | 10:16:44 | D | T6 | TU721 : bus B2 obtenu a 10:16:44 apres 0.0 min d'attente |
| 1015,1 | 10:16:44 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 1028,0 | 10:16:49 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 8.043 ms) zone=S1 personnes=65 |
| 1031,4 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 1031,5 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 1043,0 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 1048,0 | 10:17:15 | A | T0 | recu evt-0050 GATE_RELEASE (transit 0.251 ms) porte=G33 cause=reparee |
| 1048,0 | 10:17:15 | A | T0 | porte G33 liberee |
| 1062,5 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 1065,6 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 1068,0 | 10:17:34 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 5.070 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 1074,0 | 10:17:40 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.473 [IA], PRIORITAIRE, bande IA 39, T8 5.871 ms, bout en bout 25.908 ms |
| 1074,0 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 1074,1 | 10:17:40 | D | T6 | TU713 attend un bus (bande 39), dernier bus utile a 11:35:06 |
| 1074,1 | 10:17:40 | D | T6 | TU713 : bus B3 obtenu a 10:17:41 apres 0.0 min d'attente |
| 1074,1 | 10:17:40 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 1088,1 | 10:17:54 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 2.449 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 1093,5 | 10:17:59 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.269 [IA], normal, bande IA 35, T8 5.336 ms, bout en bout 25.451 ms |
| 1093,5 | 10:17:59 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 1093,9 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 1108,0 | 10:18:13 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 14.079 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 1113,3 | 10:18:18 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.767 [IA], PRIORITAIRE, bande IA 45, T8 5.152 ms, bout en bout 25.131 ms |
| 1113,3 | 10:18:18 | D | T6 | TU722 attend un bus (bande 45), dernier bus utile a 11:42:12 |
| 1113,3 | 10:18:18 | D | T6 | TU722 : bus B4 obtenu a 10:18:19 apres 0.0 min d'attente |
| 1113,3 | 10:18:18 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B4 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 1125,1 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 1128,0 | 10:18:19 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 14.115 ms) zone=S1 personnes=102 |
| 1148,0 | 10:18:49 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 2.896 ms) zone=S1 personnes=161 |
| 1156,4 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 1168,0 | 10:19:11 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 0.133 ms) zone=S1 personnes=155 |
| 1187,7 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 1188,0 | 10:19:30 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 0.236 ms) zone=S1 personnes=116 |
| 1218,6 | 10:19:59 | C | T8 | attente a la securite : 11.6 min |
| 1218,7 | 10:19:59 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 1224,5 | 10:20:04 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 5.837 ms, bout en bout 36.536 ms |
| 1224,5 | 10:20:05 | D | T6 | TU711 attend un bus (bande 39), dernier bus utile a 11:46:06 |
| 1224,5 | 10:20:05 | D | T6 | TU711 : bus B5 obtenu a 10:20:05 apres 0.0 min d'attente |
| 1224,6 | 10:20:05 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 1232,1 | 10:20:12 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 13.480 ms, bout en bout 44.179 ms |
| 1232,2 | 10:20:12 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 1239,5 | 10:20:19 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 20.931 ms, bout en bout 51.629 ms |
| 1239,7 | 10:20:19 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 1246,5 | 10:20:26 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 27.873 ms, bout en bout 58.572 ms |
| 1246,6 | 10:20:26 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 1252,4 | 10:20:31 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 33.821 ms, bout en bout 64.520 ms |
| 1252,5 | 10:20:32 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 1258,5 | 10:20:37 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 39.917 ms, bout en bout 70.615 ms |
| 1258,6 | 10:20:38 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 1264,4 | 10:20:43 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 45.792 ms, bout en bout 76.491 ms |
| 1264,5 | 10:20:43 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 1269,4 | 10:20:48 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 50.768 ms, bout en bout 81.467 ms |
| 1269,4 | 10:20:48 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 1273,6 | 10:20:52 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 54.942 ms, bout en bout 85.641 ms |
| 1273,6 | 10:20:52 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 1278,7 | 10:20:57 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 60.109 ms, bout en bout 90.808 ms |
| 1278,8 | 10:20:57 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 1283,6 | 10:21:01 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 65.016 ms, bout en bout 95.715 ms |
| 1283,7 | 10:21:02 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 1288,0 | 10:21:05 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 69.353 ms, bout en bout 100.052 ms |
| 1288,0 | 10:21:06 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B4 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 2713,6 | 10:43:54 | C | NET | liaison avec A perdue |
| 2713,8 | 10:43:55 | D | NET | liaison avec A perdue |
| 3059,3 | 10:49:26 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 21,5 | 21,6 | 21,5 | 400 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,434, prioritaire | IA | 8,9 | 9,0 | 8,9 | 400 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU711 (file) → G10, risque 0,068, normal | IA | 37,0 | 37,3 | 37,2 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU712 (file) → G11, risque 0,835, prioritaire | IA | 44,8 | 45,0 | 44,8 | 750 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,066, normal | IA | 21,0 | 21,2 | 21,0 | 400 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,047, normal | IA | 18,1 | 18,3 | 18,3 | 400 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,031, normal | IA | 24,3 | 24,5 | 24,4 | 400 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,069, normal | IA | 9,8 | 9,9 | 9,8 | 400 | oui |
| evt-0025 | QUEUE_LEVEL | zone=S1 personnes=156 | TU713 (porte_hs) → G15, risque 0,050, normal | IA | 14,2 | 14,4 | 14,4 | 400 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,033, normal | IA | 27,1 | 30,6 | 27,2 | 400 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,185, normal | IA | 17,6 | 17,8 | 17,7 | 400 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 40,2 | 40,3 | 40,2 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,520, prioritaire | IA | 47,2 | 47,4 | 47,3 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 51,5 | 51,6 | 51,5 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 55,5 | 55,7 | 55,6 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 59,6 | 59,8 | 59,7 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 63,7 | 63,9 | 63,8 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G33, risque 0,023, normal | IA | 67,6 | 67,7 | 67,6 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU718 (file) → G34, risque 0,077, normal | IA | 71,8 | 71,9 | 71,9 | 750 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,952, prioritaire | IA | 35,7 | 37,6 | 35,7 | 400 | oui |
| evt-0036 | GATE_DOWN | porte=G33 cause=panne | TU717 (porte_hs) → G18, risque 0,026, normal | IA | 12,0 | 12,1 | 12,0 | 400 | oui |
| evt-0038 | FLIGHT_DELAY | vol=TU719 retard_min=10 passagers=150 correspond | TU719 (retard) → G35, risque 0,032, normal | IA | 25,5 | 28,1 | 25,6 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,044, normal | IA | 25,5 | 41,9 | 25,6 | 400 | oui |
| evt-0043 | FLIGHT_DELAY | vol=TU720 retard_min=10 passagers=220 correspond | TU720 (retard) → G36, risque 0,107, normal | IA | 22,8 | 23,1 | 22,9 | 400 | oui |
| evt-0048 | FLIGHT_DELAY | vol=TU721 retard_min=20 passagers=200 correspond | TU721 (retard) → G37, risque 0,610, prioritaire | IA | 25,1 | 25,3 | 25,2 | 400 | oui |
| evt-0052 | FLIGHT_DELAY | vol=TU713 retard_min=45 passagers=150 correspond | TU713 (retard) → G15, risque 0,473, prioritaire | IA | 25,9 | 31,0 | 26,0 | 400 | oui |
| evt-0054 | FLIGHT_DELAY | vol=TU711 retard_min=55 passagers=180 correspond | TU711 (retard) → G10, risque 0,269, normal | IA | 25,5 | 27,9 | 25,5 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,767, prioritaire | IA | 25,1 | 39,2 | 25,2 | 400 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 36,5 | 36,8 | 36,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 44,2 | 44,4 | 44,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 51,6 | 51,9 | 51,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 58,6 | 58,8 | 58,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 64,5 | 64,8 | 64,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 70,6 | 70,9 | 70,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 76,5 | 76,7 | 76,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 81,5 | 81,7 | 81,5 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 85,6 | 85,9 | 85,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 90,8 | 91,1 | 90,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 95,7 | 96,0 | 95,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 100,1 | 100,3 | 100,1 | 750 | oui |

**40 / 40 décisions dans leur budget.**

![Chronologie](chronologie.png)


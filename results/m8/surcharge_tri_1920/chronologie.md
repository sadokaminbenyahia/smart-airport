# Chronologie : surcharge_tri_1920

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -345,3 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| -269,6 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,2 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.137 ms) zone=S1 personnes=41 |
| 15,6 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 17,7 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 20,2 | 10:01:08 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.101 ms) zone=S1 personnes=41 |
| 31,3 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 40,2 | 10:01:42 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 2.483 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 45,5 | 10:01:52 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 5.252 ms, bout en bout 25.283 ms |
| 45,6 | 10:01:57 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 47,0 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 60,2 | 10:02:08 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 8.923 ms) zone=S1 personnes=69 |
| 62,7 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 70,9 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 78,2 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 80,2 | 10:02:38 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 13.239 ms) zone=S1 personnes=75 |
| 93,9 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 100,3 | 10:03:24 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 9.301 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 105,5 | 10:03:47 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.434 [IA], PRIORITAIRE, bande IA 38, T8 5.121 ms, bout en bout 25.271 ms |
| 105,6 | 10:03:52 | D | T6 | TU712 attend un bus (bande 38), dernier bus utile a 11:05:50 |
| 105,6 | 10:03:52 | D | T6 | TU712 : bus B1 obtenu a 10:03:52 apres 0.0 min d'attente |
| 105,6 | 10:03:52 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 109,4 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 112,1 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 120,3 | 10:04:08 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 6.452 ms) zone=S1 personnes=149 |
| 125,1 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 140,2 | 10:04:46 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 8.215 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 140,7 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 145,7 | 10:05:04 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 5.368 ms, bout en bout 25.369 ms |
| 145,7 | 10:05:09 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.9 m |
| 154,7 | 10:05:26 | C | T8 | attente a la securite : 14.9 min |
| 154,8 | 10:05:26 | D | T2 | zone S1 : 149 personnes, attente 14.9 min publiee |
| 156,3 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 159,9 | 10:05:36 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.068 [IA], normal, bande IA 31, T8 5.218 ms, bout en bout 59.584 ms |
| 160,0 | 10:05:36 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.9 min d |
| 160,2 | 10:05:08 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 15.117 ms) zone=S1 personnes=130 |
| 160,5 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 166,6 | 10:05:49 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 11.906 ms, bout en bout 66.272 ms |
| 166,7 | 10:05:49 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 172,0 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 173,2 | 10:06:01 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.066 [IA], normal, bande IA 31, T8 18.465 ms, bout en bout 72.831 ms |
| 173,2 | 10:06:02 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 13.0 m |
| 180,2 | 10:06:08 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 3.942 ms) zone=S1 personnes=86 |
| 187,7 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 200,3 | 10:06:16 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 19.676 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 203,2 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 203,8 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 206,4 | 10:07:05 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 6.018 ms, bout en bout 26.189 ms |
| 206,5 | 10:07:06 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 218,9 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 220,3 | 10:07:08 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 12.667 ms) zone=S1 personnes=59 |
| 234,4 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 240,3 | 10:07:39 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 16.511 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 245,9 | 10:08:21 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.031 [IA], normal, bande IA 31, T8 5.504 ms, bout en bout 25.590 ms |
| 245,9 | 10:08:21 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 250,0 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 257,9 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 260,2 | 10:08:38 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 5.884 ms) zone=S1 personnes=95 |
| 265,7 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 265,8 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 280,2 | 10:09:23 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 2.353 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 281,3 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 285,8 | 10:09:37 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.069 [IA], normal, bande IA 31, T8 5.509 ms, bout en bout 25.568 ms |
| 285,8 | 10:09:38 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 296,9 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 298,4 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 300,3 | 10:09:38 | A | T0 | recu evt-0024 GATE_DOWN (transit 14.540 ms) porte=G12 cause=panne |
| 300,4 | 10:09:38 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 300,4 | 10:09:38 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 300,6 | 10:10:05 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 306,5 | 10:10:17 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.050 [IA], normal, bande IA 31, T8 6.029 ms, bout en bout 26.217 ms |
| 306,5 | 10:10:18 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.5 mi |
| 312,6 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 320,3 | 10:10:43 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 1.912 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 325,6 | 10:10:54 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.033 [IA], normal, bande IA 31, T8 5.187 ms, bout en bout 25.250 ms |
| 325,6 | 10:10:54 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 328,2 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 340,4 | 10:11:08 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 7.658 ms) zone=S1 personnes=44 |
| 343,8 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 348,6 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 359,7 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 360,3 | 10:11:38 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 12.179 ms) zone=S1 personnes=40 |
| 363,0 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 375,1 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 380,4 | 10:12:17 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 11.695 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 386,0 | 10:12:50 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.185 [IA], normal, bande IA 34, T8 5.544 ms, bout en bout 25.696 ms |
| 386,1 | 10:12:50 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 390,8 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 390,9 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 392,8 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 396,0 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 400,3 | 10:12:45 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 17.385 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 405,8 | 10:13:28 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.955 [IA], PRIORITAIRE, bande IA 48, T8 5.403 ms, bout en bout 25.405 ms |
| 405,9 | 10:13:28 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 406,4 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 420,3 | 10:13:38 | A | T0 | recu evt-0036 GATE_DOWN (transit 9.526 ms) porte=G33 cause=panne |
| 420,3 | 10:13:38 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 420,3 | 10:13:38 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 420,4 | 10:13:56 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 422,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 426,2 | 10:14:07 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.050 [IA], normal, bande IA 31, T8 5.795 ms, bout en bout 25.837 ms |
| 426,2 | 10:14:08 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 4.0 min de |
| 437,6 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 440,2 | 10:14:20 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 7.533 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 445,4 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 445,4 | 10:14:44 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 5.109 ms, bout en bout 45.105 ms |
| 445,5 | 10:14:45 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 453,2 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 453,3 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 460,2 | 10:15:05 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 4.366 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 466,3 | 10:15:24 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.126 [IA], normal, bande IA 32, T8 5.955 ms, bout en bout 65.954 ms |
| 466,3 | 10:15:25 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 468,9 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 480,3 | 10:15:43 | A | T0 | recu evt-0044 GATE_RELEASE (transit 7.113 ms) porte=G12 cause=reparee |
| 480,3 | 10:15:43 | A | T0 | porte G12 liberee |
| 484,5 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 495,0 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 500,0 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 500,4 | 10:16:01 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 14.890 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 505,4 | 10:16:39 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.342 [IA], PRIORITAIRE, bande IA 36, T8 4.981 ms, bout en bout 45.139 ms |
| 505,5 | 10:16:40 | D | T6 | TU720 attend un bus (bande 36), dernier bus utile a 11:37:10 |
| 505,5 | 10:16:40 | D | T6 | TU720 : bus B2 obtenu a 10:16:40 apres 0.0 min d'attente |
| 505,5 | 10:16:40 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 515,8 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 515,9 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 520,3 | 10:16:58 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 5.426 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 521,4 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 526,9 | 10:17:20 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.825 [IA], PRIORITAIRE, bande IA 46, T8 6.397 ms, bout en bout 26.479 ms |
| 526,9 | 10:17:21 | D | T6 | TU721 attend un bus (bande 46), dernier bus utile a 11:34:44 |
| 526,9 | 10:17:21 | D | T6 | TU721 : bus B3 obtenu a 10:17:21 apres 0.0 min d'attente |
| 526,9 | 10:17:21 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 531,4 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 532,8 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 537,1 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 540,3 | 10:17:38 | A | T0 | recu evt-0050 GATE_RELEASE (transit 4.632 ms) porte=G33 cause=reparee |
| 540,3 | 10:17:38 | A | T0 | porte G33 liberee |
| 546,9 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 560,2 | 10:17:49 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 18.937 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 562,6 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 565,5 | 10:18:34 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.734 [IA], PRIORITAIRE, bande IA 44, T8 5.168 ms, bout en bout 25.156 ms |
| 565,5 | 10:18:35 | D | T6 | TU713 attend un bus (bande 44), dernier bus utile a 11:35:06 |
| 565,5 | 10:18:35 | D | T6 | TU713 : bus B4 obtenu a 10:18:36 apres 0.0 min d'attente |
| 565,5 | 10:18:35 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 578,3 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 580,3 | 10:18:49 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 7.516 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 586,0 | 10:19:14 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.545 [IA], PRIORITAIRE, bande IA 40, T8 5.588 ms, bout en bout 45.609 ms |
| 586,0 | 10:19:14 | D | T6 | TU711 attend un bus (bande 40), dernier bus utile a 11:46:06 |
| 586,0 | 10:19:14 | D | T6 | TU711 : bus B5 obtenu a 10:19:15 apres 0.0 min d'attente |
| 586,0 | 10:19:14 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 593,9 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 600,2 | 10:19:35 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 3.285 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 607,2 | 10:19:54 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.886 [IA], PRIORITAIRE, bande IA 47, T8 6.901 ms, bout en bout 66.824 ms |
| 607,2 | 10:19:55 | D | T6 | TU722 attend un bus (bande 47), dernier bus utile a 11:42:12 |
| 620,3 | 10:20:08 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 6.317 ms) zone=S1 personnes=116 |
| 654,7 | 10:21:26 | C | T8 | attente a la securite : 11.6 min |
| 654,8 | 10:21:26 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 660,8 | 10:21:37 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 6.114 ms, bout en bout 60.582 ms |
| 661,0 | 10:21:38 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 668,7 | 10:21:53 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 14.002 ms, bout en bout 68.470 ms |
| 668,8 | 10:21:53 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 676,4 | 10:22:07 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 21.706 ms, bout en bout 76.174 ms |
| 676,5 | 10:22:08 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 683,8 | 10:22:21 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 29.066 ms, bout en bout 83.534 ms |
| 683,8 | 10:22:22 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 688,3 | 10:22:30 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 33.570 ms, bout en bout 88.039 ms |
| 688,4 | 10:22:31 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 694,9 | 10:22:43 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 40.242 ms, bout en bout 94.710 ms |
| 695,1 | 10:22:44 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 700,7 | 10:22:54 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 46.021 ms, bout en bout 100.490 ms |
| 700,8 | 10:22:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 705,7 | 10:23:04 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 51.043 ms, bout en bout 105.511 ms |
| 705,8 | 10:23:04 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 711,0 | 10:23:14 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 56.337 ms, bout en bout 110.805 ms |
| 711,1 | 10:23:15 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 716,3 | 10:23:24 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 61.606 ms, bout en bout 116.075 ms |
| 716,3 | 10:23:25 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 720,8 | 10:23:33 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 66.087 ms, bout en bout 120.555 ms |
| 720,8 | 10:23:33 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 725,0 | 10:23:41 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 70.309 ms, bout en bout 124.777 ms |
| 2133,3 | 11:08:45 | C | NET | liaison avec A perdue |
| 2133,4 | 11:08:45 | D | NET | liaison avec A perdue |
| 2154,7 | 11:09:26 | D | T6 | TU722 : bus B1 obtenu a 11:09:27 apres 49.5 min d'attente |
| 2154,7 | 11:09:26 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B1 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 2437,3 | 11:18:29 | D | NET | liaison avec C perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 25,3 | 27,8 | 25,4 | 400 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,434, prioritaire | IA | 25,3 | 34,6 | 25,3 | 400 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,037, normal | IA | 25,4 | 33,6 | 25,4 | 400 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU711 (file) → G10, risque 0,068, normal | IA | 59,6 | 66,1 | 59,7 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU712 (file) → G11, risque 0,835, prioritaire | IA | 66,3 | 72,7 | 66,4 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU713 (file) → G12, risque 0,066, normal | IA | 72,8 | 79,3 | 72,9 | 750 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,047, normal | IA | 26,2 | 45,9 | 26,3 | 400 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,031, normal | IA | 25,6 | 42,1 | 25,7 | 400 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,069, normal | IA | 25,6 | 27,9 | 25,6 | 400 | oui |
| evt-0024 | GATE_DOWN | porte=G12 cause=panne | TU713 (porte_hs) → G15, risque 0,050, normal | IA | 26,2 | 40,8 | 26,3 | 400 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,033, normal | IA | 25,2 | 27,2 | 25,3 | 400 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,185, normal | IA | 25,7 | 37,4 | 25,8 | 400 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,955, prioritaire | IA | 25,4 | 42,8 | 25,5 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU717 (porte_hs) → G18, risque 0,050, normal | IA | 25,8 | 30,2 | 25,9 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU719 (retard) → G35, risque 0,039, normal | IA | 45,1 | 49,5 | 45,2 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,126, normal | IA | 66,0 | 70,3 | 66,0 | 400 | oui |
| evt-0044 | GATE_RELEASE | porte=G12 cause=reparee | TU720 (retard) → G36, risque 0,342, prioritaire | IA | 45,1 | 52,3 | 45,2 | 400 | oui |
| evt-0048 | FLIGHT_DELAY | vol=TU721 retard_min=20 passagers=200 correspond | TU721 (retard) → G37, risque 0,825, prioritaire | IA | 26,5 | 31,9 | 26,5 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU713 (retard) → G15, risque 0,734, prioritaire | IA | 25,2 | 28,4 | 25,2 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU711 (retard) → G10, risque 0,545, prioritaire | IA | 45,6 | 48,9 | 45,7 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,886, prioritaire | IA | 66,8 | 70,1 | 1614,4 | 400 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 60,6 | 66,9 | 60,8 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 68,5 | 74,8 | 68,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 76,2 | 82,5 | 76,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 83,5 | 89,9 | 83,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 88,0 | 94,4 | 88,2 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 94,7 | 101,0 | 94,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 100,5 | 106,8 | 100,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 105,5 | 111,8 | 105,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 110,8 | 117,1 | 110,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 116,1 | 122,4 | 116,1 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 120,6 | 126,9 | 120,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 124,8 | 131,1 | — | 750 | oui |

**33 / 33 décisions dans leur budget.**

![Chronologie](chronologie.png)


# Chronologie : surcharge_tri_3840

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -119,0 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -119,0 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,2 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.198 ms) zone=S1 personnes=41 |
| 7,8 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 8,8 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 15,6 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 20,3 | 10:01:47 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.169 ms) zone=S1 personnes=41 |
| 23,5 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 31,3 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 35,4 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 39,1 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 40,3 | 10:02:20 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 11.494 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 45,7 | 10:02:40 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 5.265 ms, bout en bout 25.321 ms |
| 45,7 | 10:03:24 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 46,9 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 54,7 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 56,1 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 60,2 | 10:04:02 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 4.896 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 62,5 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 64,4 | 10:04:17 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.434 [IA], PRIORITAIRE, bande IA 38, T8 4.094 ms, bout en bout 24.049 ms |
| 64,4 | 10:04:36 | D | T6 | TU712 attend un bus (bande 38), dernier bus utile a 11:05:50 |
| 64,4 | 10:04:36 | D | T6 | TU712 : bus B1 obtenu a 10:04:37 apres 0.0 min d'attente |
| 64,4 | 10:04:36 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 70,3 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 78,1 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 80,2 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 80,3 | 10:05:22 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 4.177 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 86,0 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 86,5 | 10:05:45 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 6.033 ms, bout en bout 26.192 ms |
| 86,5 | 10:06:01 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 4.1 mi |
| 93,9 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 100,4 | 10:06:55 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.122 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 101,5 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 101,9 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 104,0 | 10:07:08 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 3.466 ms, bout en bout 23.629 ms |
| 104,0 | 10:07:08 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 4.1 min de |
| 109,6 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 117,3 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 120,3 | 10:07:46 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 6.571 ms) zone=S1 personnes=59 |
| 125,0 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 129,0 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 132,8 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 133,0 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 140,3 | 10:08:17 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 18.413 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 140,7 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 146,1 | 10:09:50 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 5.709 ms, bout en bout 25.793 ms |
| 146,1 | 10:09:50 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 148,6 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 149,4 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 156,4 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 160,2 | 10:10:16 | A | T0 | recu evt-0024 GATE_DOWN (transit 7.478 ms) porte=G12 cause=panne |
| 160,3 | 10:10:16 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 160,3 | 10:10:16 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 160,4 | 10:10:45 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 164,2 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 166,5 | 10:11:08 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.028 [IA], normal, bande IA 31, T8 6.121 ms, bout en bout 26.150 ms |
| 166,5 | 10:11:08 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 5.9 mi |
| 171,9 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 174,3 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 179,7 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 180,3 | 10:11:18 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 11.294 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 181,6 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 185,5 | 10:12:21 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 5.145 ms, bout en bout 45.189 ms |
| 185,5 | 10:12:21 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 5. |
| 187,5 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 195,4 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 195,4 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 196,4 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 198,1 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 200,3 | 10:12:36 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 10.817 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 203,1 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 205,5 | 10:13:38 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.027 [IA], normal, bande IA 31, T8 5.036 ms, bout en bout 45.189 ms |
| 205,5 | 10:13:38 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 211,0 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 218,9 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 220,3 | 10:14:16 | A | T0 | recu evt-0036 GATE_DOWN (transit 4.973 ms) porte=G33 cause=panne |
| 220,3 | 10:14:16 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 220,3 | 10:14:16 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 220,4 | 10:14:35 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 222,6 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 225,6 | 10:14:55 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.034 [IA], normal, bande IA 31, T8 5.214 ms, bout en bout 25.257 ms |
| 225,7 | 10:14:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 5.9 min de |
| 226,6 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 226,7 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 234,4 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 240,3 | 10:15:29 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 6.032 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 242,3 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 245,4 | 10:16:11 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.088 [IA], normal, bande IA 32, T8 4.941 ms, bout en bout 65.090 ms |
| 245,4 | 10:16:11 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 247,4 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 250,1 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 257,8 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 257,9 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 260,2 | 10:16:46 | A | T0 | recu evt-0044 GATE_RELEASE (transit 13.736 ms) porte=G12 cause=reparee |
| 260,2 | 10:16:46 | A | T0 | porte G12 liberee |
| 260,7 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 265,7 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 266,5 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 268,5 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 273,7 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 280,2 | 10:18:16 | A | T0 | recu evt-0050 GATE_RELEASE (transit 2.430 ms) porte=G33 cause=reparee |
| 280,3 | 10:18:16 | A | T0 | porte G33 liberee |
| 281,4 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 289,1 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 296,9 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 300,3 | 10:18:30 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 18.761 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 305,9 | 10:20:04 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.949 [IA], PRIORITAIRE, bande IA 48, T8 5.432 ms, bout en bout 105.523 ms |
| 305,9 | 10:20:04 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 320,3 | 10:20:44 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 3.944 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 326,4 | 10:21:22 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.032 [IA], normal, bande IA 31, T8 5.977 ms, bout en bout 126.018 ms |
| 326,4 | 10:21:22 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 340,3 | 10:22:07 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 2.263 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 345,9 | 10:22:37 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.058 [IA], normal, bande IA 31, T8 5.452 ms, bout en bout 145.506 ms |
| 345,9 | 10:22:37 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 360,2 | 10:22:25 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 17.728 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 368,4 | 10:24:04 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.090 [IA], normal, bande IA 32, T8 8.031 ms, bout en bout 128.027 ms |
| 368,4 | 10:24:04 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 380,2 | 10:24:00 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 12.859 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 381,0 | 10:24:52 | D | T2 | zone S1 : 59 personnes, attente 5.9 min publiee |
| 385,7 | 10:25:10 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.519 [IA], PRIORITAIRE, bande IA 40, T8 5.376 ms, bout en bout 125.420 ms |
| 385,7 | 10:25:10 | C | T8 | attente a la securite : 5.9 min |
| 385,7 | 10:25:10 | D | T6 | TU721 attend un bus (bande 40), dernier bus utile a 11:34:44 |
| 385,7 | 10:25:10 | D | T6 | TU721 : bus B2 obtenu a 10:25:11 apres 0.0 min d'attente |
| 385,7 | 10:25:10 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 400,3 | 10:24:51 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 19.599 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 405,5 | 10:26:26 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.454 [IA], PRIORITAIRE, bande IA 39, T8 5.132 ms, bout en bout 125.223 ms |
| 405,5 | 10:26:26 | D | T6 | TU713 attend un bus (bande 39), dernier bus utile a 11:35:06 |
| 405,5 | 10:26:26 | D | T6 | TU713 : bus B3 obtenu a 10:26:27 apres 0.0 min d'attente |
| 405,6 | 10:26:26 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 420,3 | 10:26:30 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 13.781 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 425,7 | 10:27:44 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.271 [IA], normal, bande IA 35, T8 5.350 ms, bout en bout 145.415 ms |
| 425,8 | 10:27:44 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 5.9 min de |
| 440,3 | 10:27:55 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 11.756 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 445,7 | 10:29:00 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.742 [IA], PRIORITAIRE, bande IA 44, T8 5.254 ms, bout en bout 165.363 ms |
| 445,7 | 10:29:00 | D | T6 | TU722 attend un bus (bande 44), dernier bus utile a 11:42:12 |
| 445,7 | 10:29:00 | D | T6 | TU722 : bus B4 obtenu a 10:29:01 apres 0.0 min d'attente |
| 445,7 | 10:29:00 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B4 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 460,3 | 10:29:44 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 3.489 ms) zone=S1 personnes=116 |
| 881,0 | 10:56:52 | C | T8 | attente a la securite : 11.6 min |
| 881,1 | 10:56:52 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 886,0 | 10:57:11 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 5.000 ms, bout en bout 585.611 ms |
| 886,1 | 10:57:11 | D | T6 | TU711 attend un bus (bande 39), dernier bus utile a 11:46:06 |
| 886,1 | 10:57:11 | D | T6 | TU711 : bus B5 obtenu a 10:57:12 apres 0.0 min d'attente |
| 886,1 | 10:57:11 | D | T7 | NOTIFICATION TU711 [PRIORITAIRE] : 31 passagers en correspondance, debarquement porte G10, bus B5 vers G20 par G10>H>S1>G20 (8.1 min de marc |
| 891,6 | 10:57:33 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 10.561 ms, bout en bout 591.172 ms |
| 891,7 | 10:57:33 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 896,0 | 10:57:49 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 14.955 ms, bout en bout 595.566 ms |
| 896,0 | 10:57:49 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B3 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 903,8 | 10:58:20 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 22.827 ms, bout en bout 603.438 ms |
| 903,9 | 10:58:20 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 910,9 | 10:58:47 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 29.944 ms, bout en bout 610.555 ms |
| 911,0 | 10:58:47 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 915,6 | 10:59:05 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 34.604 ms, bout en bout 615.215 ms |
| 915,7 | 10:59:05 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 920,2 | 10:59:22 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 39.168 ms, bout en bout 619.779 ms |
| 920,2 | 10:59:23 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 924,6 | 10:59:40 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 43.634 ms, bout en bout 624.245 ms |
| 924,7 | 10:59:40 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 928,4 | 10:59:54 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 47.435 ms, bout en bout 628.046 ms |
| 928,5 | 10:59:54 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 932,7 | 11:00:11 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 51.671 ms, bout en bout 632.282 ms |
| 932,8 | 11:00:11 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, a pied vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 936,7 | 11:00:26 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 55.717 ms, bout en bout 636.328 ms |
| 936,8 | 11:00:26 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B2 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 941,2 | 11:00:43 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 60.232 ms, bout en bout 640.843 ms |
| 941,3 | 11:00:43 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B4 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 2014,5 | 12:09:24 | C | NET | liaison avec A perdue |
| 2014,6 | 12:09:25 | D | NET | liaison avec A perdue |
| 2318,4 | 12:28:52 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 25,3 | 36,8 | 25,4 | 400 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,434, prioritaire | IA | 24,0 | 29,0 | 24,1 | 400 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,037, normal | IA | 26,2 | 30,4 | 26,3 | 400 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,030, normal | IA | 23,6 | 23,8 | 23,7 | 400 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,030, normal | IA | 25,8 | 44,2 | 25,9 | 400 | oui |
| evt-0024 | GATE_DOWN | porte=G12 cause=panne | TU713 (porte_hs) → G15, risque 0,028, normal | IA | 26,1 | 33,6 | 26,2 | 400 | oui |
| evt-0024 | GATE_DOWN | porte=G12 cause=panne | TU716 (retard) → G32, risque 0,046, normal | IA | 45,2 | 52,7 | 45,2 | 400 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,027, normal | IA | 45,2 | 56,0 | 45,2 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU717 (porte_hs) → G18, risque 0,034, normal | IA | 25,3 | 27,5 | 25,3 | 400 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,088, normal | IA | 65,1 | 71,1 | 65,1 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU712 (retard) → G11, risque 0,949, prioritaire | IA | 105,5 | 107,8 | 105,6 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU719 (retard) → G35, risque 0,032, normal | IA | 126,0 | 128,3 | 126,1 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,058, normal | IA | 145,5 | 147,8 | 145,6 | 400 | oui |
| evt-0044 | GATE_RELEASE | porte=G12 cause=reparee | TU720 (retard) → G36, risque 0,090, normal | IA | 128,0 | 141,8 | 128,1 | 400 | oui |
| evt-0050 | GATE_RELEASE | porte=G33 cause=reparee | TU721 (retard) → G37, risque 0,519, prioritaire | IA | 125,4 | 127,9 | 125,5 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU713 (retard) → G15, risque 0,454, prioritaire | IA | 125,2 | 137,0 | 125,3 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU711 (retard) → G10, risque 0,271, normal | IA | 145,4 | 157,2 | 145,5 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,742, prioritaire | IA | 165,4 | 177,1 | 165,4 | 400 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 585,6 | 589,1 | 585,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 591,2 | 594,7 | 591,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 595,6 | 599,1 | 595,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 603,4 | 606,9 | 603,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 610,6 | 614,1 | 610,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 615,2 | 618,7 | 615,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 619,8 | 623,3 | 619,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 624,2 | 627,7 | 624,3 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 628,0 | 631,5 | 628,1 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 632,3 | 635,8 | 632,4 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 636,3 | 639,8 | 636,4 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 640,8 | 644,3 | 640,9 | 750 | oui |

**30 / 30 décisions dans leur budget.**

![Chronologie](chronologie.png)


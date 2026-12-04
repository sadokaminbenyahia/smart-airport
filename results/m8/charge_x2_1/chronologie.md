# Chronologie : charge_x2_1

Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms depuis le premier événement injecté.

| t (ms) | Heure | Nœud | Tâche | Message |
|---|---|---|---|---|
| -605,7 | --:--:-- | C | T8 | attente a la securite : 4.0 min |
| -605,7 | --:--:-- | D | T2 | zone S1 : 40 personnes, attente 4.0 min publiee |
| 0,0 | 10:00:30 | SIM | INJ | envoie evt-0001 QUEUE_LEVEL |
| 0,3 | 10:00:30 | A | T0 | recu evt-0001 QUEUE_LEVEL (transit 0.283 ms) zone=S1 personnes=41 |
| 500,1 | 10:01:00 | SIM | INJ | envoie evt-0002 QUEUE_LEVEL |
| 500,5 | 10:01:00 | A | T0 | recu evt-0002 QUEUE_LEVEL (transit 0.292 ms) zone=S1 personnes=41 |
| 566,3 | 10:01:04 | SIM | INJ | envoie evt-0003 FLIGHT_DELAY |
| 566,7 | 10:01:04 | A | T0 | recu evt-0003 FLIGHT_DELAY (transit 0.327 ms) vol=TU711 retard_min=25 passagers=180 correspondances=31 |
| 573,4 | 10:01:04 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.052 [IA], normal, bande IA 31, T8 6.611 ms, bout en bout 6.742 ms |
| 573,5 | 10:01:04 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.1 min de |
| 1000,2 | 10:01:30 | SIM | INJ | envoie evt-0004 QUEUE_LEVEL |
| 1000,6 | 10:01:30 | A | T0 | recu evt-0004 QUEUE_LEVEL (transit 0.427 ms) zone=S1 personnes=69 |
| 1393,9 | 10:01:53 | C | T8 | attente a la securite : 6.9 min |
| 1394,0 | 10:01:53 | D | T2 | zone S1 : 69 personnes, attente 6.9 min publiee |
| 1399,9 | 10:01:53 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 5.951 ms, bout en bout 399.269 ms |
| 1399,9 | 10:01:53 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.9 min de |
| 1500,0 | 10:02:00 | SIM | INJ | envoie evt-0005 QUEUE_LEVEL |
| 1500,3 | 10:02:00 | A | T0 | recu evt-0005 QUEUE_LEVEL (transit 0.289 ms) zone=S1 personnes=75 |
| 2000,0 | 10:02:30 | SIM | INJ | envoie evt-0006 QUEUE_LEVEL |
| 2000,3 | 10:02:30 | A | T0 | recu evt-0006 QUEUE_LEVEL (transit 0.259 ms) zone=S1 personnes=111 |
| 2266,6 | 10:02:46 | SIM | INJ | envoie evt-0007 FLIGHT_DELAY |
| 2267,0 | 10:02:46 | A | T0 | recu evt-0007 FLIGHT_DELAY (transit 0.342 ms) vol=TU712 retard_min=20 passagers=180 correspondances=20 |
| 2273,6 | 10:02:46 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.576 [IA], PRIORITAIRE, bande IA 41, T8 6.443 ms, bout en bout 6.572 ms |
| 2273,6 | 10:02:46 | D | T6 | TU712 attend un bus (bande 41), dernier bus utile a 11:05:50 |
| 2273,6 | 10:02:46 | D | T6 | TU712 : bus B1 obtenu a 10:02:46 apres 0.0 min d'attente |
| 2273,6 | 10:02:46 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2394,2 | 10:02:53 | C | T8 | attente a la securite : 11.1 min |
| 2394,3 | 10:02:53 | D | T2 | zone S1 : 111 personnes, attente 11.1 min publiee |
| 2401,8 | 10:02:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 7.686 ms, bout en bout 401.611 ms |
| 2402,0 | 10:02:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 11.1 min d |
| 2412,9 | 10:02:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.787 [IA], PRIORITAIRE, bande IA 45, T8 18.692 ms, bout en bout 412.617 ms |
| 2412,9 | 10:02:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 2500,0 | 10:03:00 | SIM | INJ | envoie evt-0008 QUEUE_LEVEL |
| 2500,4 | 10:03:00 | A | T0 | recu evt-0008 QUEUE_LEVEL (transit 0.456 ms) zone=S1 personnes=115 |
| 3000,2 | 10:03:30 | SIM | INJ | envoie evt-0009 QUEUE_LEVEL |
| 3000,4 | 10:03:30 | A | T0 | recu evt-0009 QUEUE_LEVEL (transit 0.193 ms) zone=S1 personnes=149 |
| 3394,2 | 10:03:53 | C | T8 | attente a la securite : 14.9 min |
| 3394,3 | 10:03:53 | D | T2 | zone S1 : 149 personnes, attente 14.9 min publiee |
| 3400,9 | 10:03:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.068 [IA], normal, bande IA 31, T8 6.683 ms, bout en bout 400.553 ms |
| 3401,0 | 10:03:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 14.9 min d |
| 3409,0 | 10:03:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 14.808 ms, bout en bout 408.678 ms |
| 3409,1 | 10:03:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 3500,3 | 10:04:00 | SIM | INJ | envoie evt-0010 QUEUE_LEVEL |
| 3500,5 | 10:04:00 | A | T0 | recu evt-0010 QUEUE_LEVEL (transit 0.202 ms) zone=S1 personnes=145 |
| 3583,1 | 10:04:05 | SIM | INJ | envoie evt-0011 FLIGHT_DELAY |
| 3583,5 | 10:04:05 | A | T0 | recu evt-0011 FLIGHT_DELAY (transit 0.333 ms) vol=TU713 retard_min=15 passagers=150 correspondances=16 |
| 3590,0 | 10:04:05 | C | T8 | DECISION TU713 (retard) : porte G12, risque 0.066 [IA], normal, bande IA 31, T8 6.383 ms, bout en bout 6.515 ms |
| 3590,0 | 10:04:05 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 14.5 m |
| 4000,1 | 10:04:30 | SIM | INJ | envoie evt-0012 QUEUE_LEVEL |
| 4000,4 | 10:04:30 | A | T0 | recu evt-0012 QUEUE_LEVEL (transit 0.257 ms) zone=S1 personnes=130 |
| 4394,1 | 10:04:53 | C | T8 | attente a la securite : 13.0 min |
| 4394,2 | 10:04:53 | D | T2 | zone S1 : 130 personnes, attente 13.0 min publiee |
| 4500,2 | 10:05:00 | SIM | INJ | envoie evt-0013 QUEUE_LEVEL |
| 4500,4 | 10:05:00 | A | T0 | recu evt-0013 QUEUE_LEVEL (transit 0.164 ms) zone=S1 personnes=129 |
| 5000,2 | 10:05:30 | SIM | INJ | envoie evt-0014 QUEUE_LEVEL |
| 5000,4 | 10:05:30 | A | T0 | recu evt-0014 QUEUE_LEVEL (transit 0.155 ms) zone=S1 personnes=86 |
| 5133,4 | 10:05:38 | SIM | INJ | envoie evt-0015 FLIGHT_DELAY |
| 5133,9 | 10:05:38 | A | T0 | recu evt-0015 FLIGHT_DELAY (transit 0.416 ms) vol=TU714 retard_min=15 passagers=240 correspondances=21 |
| 5141,2 | 10:05:38 | C | T8 | DECISION TU714 (retard) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 7.149 ms, bout en bout 7.311 ms |
| 5141,2 | 10:05:38 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 5394,2 | 10:05:53 | C | T8 | attente a la securite : 8.6 min |
| 5394,4 | 10:05:53 | D | T2 | zone S1 : 86 personnes, attente 8.6 min publiee |
| 5402,5 | 10:05:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 8.314 ms, bout en bout 402.158 ms |
| 5402,7 | 10:05:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 8.6 min de |
| 5411,0 | 10:05:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.669 [IA], PRIORITAIRE, bande IA 43, T8 16.738 ms, bout en bout 410.582 ms |
| 5411,1 | 10:05:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 5418,6 | 10:05:55 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.035 [IA], normal, bande IA 31, T8 24.326 ms, bout en bout 418.170 ms |
| 5418,6 | 10:05:55 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 8.6 mi |
| 5423,7 | 10:05:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 29.527 ms, bout en bout 423.371 ms |
| 5423,8 | 10:05:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 8.6 min de |
| 5500,1 | 10:06:00 | SIM | INJ | envoie evt-0016 QUEUE_LEVEL |
| 5500,3 | 10:06:00 | A | T0 | recu evt-0016 QUEUE_LEVEL (transit 0.177 ms) zone=S1 personnes=88 |
| 6000,3 | 10:06:30 | SIM | INJ | envoie evt-0017 QUEUE_LEVEL |
| 6000,7 | 10:06:30 | A | T0 | recu evt-0017 QUEUE_LEVEL (transit 0.358 ms) zone=S1 personnes=59 |
| 6394,2 | 10:06:53 | C | T8 | attente a la securite : 5.9 min |
| 6394,3 | 10:06:53 | D | T2 | zone S1 : 59 personnes, attente 5.9 min publiee |
| 6401,4 | 10:06:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 7.162 ms, bout en bout 400.664 ms |
| 6401,5 | 10:06:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 5.9 min de |
| 6409,3 | 10:06:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.477 [IA], PRIORITAIRE, bande IA 39, T8 15.059 ms, bout en bout 408.561 ms |
| 6409,4 | 10:06:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 6415,0 | 10:06:54 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.037 [IA], normal, bande IA 31, T8 20.770 ms, bout en bout 414.272 ms |
| 6415,1 | 10:06:54 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 5.9 mi |
| 6420,2 | 10:06:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.020 [IA], normal, bande IA 30, T8 25.964 ms, bout en bout 419.466 ms |
| 6420,2 | 10:06:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 5.9 min de |
| 6500,4 | 10:07:00 | SIM | INJ | envoie evt-0018 QUEUE_LEVEL |
| 6500,7 | 10:07:00 | A | T0 | recu evt-0018 QUEUE_LEVEL (transit 0.283 ms) zone=S1 personnes=55 |
| 6516,6 | 10:07:01 | SIM | INJ | envoie evt-0019 FLIGHT_DELAY |
| 6521,1 | 10:07:01 | A | T0 | recu evt-0019 FLIGHT_DELAY (transit 0.353 ms) vol=TU715 retard_min=25 passagers=150 correspondances=37 |
| 6528,5 | 10:07:01 | C | T8 | DECISION TU715 (retard) : porte G31, risque 0.025 [IA], normal, bande IA 30, T8 7.294 ms, bout en bout 11.596 ms |
| 6528,6 | 10:07:01 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 5 |
| 7000,2 | 10:07:30 | SIM | INJ | envoie evt-0020 QUEUE_LEVEL |
| 7000,4 | 10:07:30 | A | T0 | recu evt-0020 QUEUE_LEVEL (transit 0.227 ms) zone=S1 personnes=98 |
| 7394,1 | 10:07:53 | C | T8 | attente a la securite : 9.8 min |
| 7394,2 | 10:07:53 | D | T2 | zone S1 : 98 personnes, attente 9.8 min publiee |
| 7400,9 | 10:07:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 6.843 ms, bout en bout 400.470 ms |
| 7401,0 | 10:07:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.8 min de |
| 7409,3 | 10:07:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.755 [IA], PRIORITAIRE, bande IA 44, T8 15.196 ms, bout en bout 408.823 ms |
| 7409,4 | 10:07:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 7415,8 | 10:07:54 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.040 [IA], normal, bande IA 31, T8 21.770 ms, bout en bout 415.397 ms |
| 7415,9 | 10:07:54 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 9.8 mi |
| 7422,0 | 10:07:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 27.943 ms, bout en bout 421.570 ms |
| 7422,1 | 10:07:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.8 min de |
| 7426,9 | 10:07:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.028 [IA], normal, bande IA 31, T8 32.861 ms, bout en bout 426.488 ms |
| 7426,9 | 10:07:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 7499,8 | 10:08:00 | SIM | INJ | envoie evt-0021 QUEUE_LEVEL |
| 7500,0 | 10:08:00 | A | T0 | recu evt-0021 QUEUE_LEVEL (transit 0.179 ms) zone=S1 personnes=95 |
| 7999,9 | 10:08:30 | SIM | INJ | envoie evt-0022 QUEUE_LEVEL |
| 8000,1 | 10:08:30 | A | T0 | recu evt-0022 QUEUE_LEVEL (transit 0.262 ms) zone=S1 personnes=160 |
| 8250,0 | 10:08:45 | SIM | INJ | envoie evt-0023 FLIGHT_DELAY |
| 8250,4 | 10:08:45 | A | T0 | recu evt-0023 FLIGHT_DELAY (transit 0.366 ms) vol=TU716 retard_min=30 passagers=220 correspondances=32 |
| 8256,9 | 10:08:45 | C | T8 | DECISION TU716 (retard) : porte G32, risque 0.038 [IA], normal, bande IA 31, T8 6.388 ms, bout en bout 6.532 ms |
| 8256,9 | 10:08:45 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 8394,1 | 10:08:53 | C | T8 | attente a la securite : 16.0 min |
| 8394,2 | 10:08:53 | D | T2 | zone S1 : 160 personnes, attente 16.0 min publiee |
| 8401,3 | 10:08:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.044 [IA], normal, bande IA 31, T8 7.203 ms, bout en bout 401.199 ms |
| 8401,4 | 10:08:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 16.0 min d |
| 8409,9 | 10:08:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.843 [IA], PRIORITAIRE, bande IA 46, T8 15.814 ms, bout en bout 409.810 ms |
| 8410,1 | 10:08:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 8417,2 | 10:08:55 | C | T8 | DECISION TU713 (file) : porte G12, risque 0.055 [IA], normal, bande IA 31, T8 23.030 ms, bout en bout 417.026 ms |
| 8417,3 | 10:08:55 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G12, a pied vers G24 par G12>H>S1>G22>G24 (9.6 min de marche, 16.0 m |
| 8422,9 | 10:08:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 28.767 ms, bout en bout 422.763 ms |
| 8423,0 | 10:08:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 16.0 min d |
| 8429,3 | 10:08:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.034 [IA], normal, bande IA 31, T8 35.140 ms, bout en bout 429.136 ms |
| 8429,4 | 10:08:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 8434,9 | 10:08:56 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 40.774 ms, bout en bout 434.770 ms |
| 8434,9 | 10:08:56 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 8499,9 | 10:09:00 | SIM | INJ | envoie evt-0024 GATE_DOWN |
| 8500,1 | 10:09:00 | A | T0 | recu evt-0024 GATE_DOWN (transit 0.240 ms) porte=G12 cause=panne |
| 8500,2 | 10:09:00 | SIM | INJ | envoie evt-0025 QUEUE_LEVEL |
| 8500,2 | 10:09:00 | A | T5 | ALERTE G12 hors service : retiree des portes attribuables |
| 8500,2 | 10:09:00 | A | T5 | TU713 perd sa porte G12 : reaffectation demandee a C |
| 8500,4 | 10:09:00 | A | T4 | [thread 1] porte G15 reservee pour TU713 (la plus proche de G24) |
| 8511,0 | 10:09:00 | C | T8 | DECISION TU713 (porte_hs) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 10.655 ms, bout en bout 10.862 ms |
| 8511,0 | 10:09:00 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 16.0 m |
| 8520,2 | 10:09:01 | A | T0 | recu evt-0025 QUEUE_LEVEL (transit 0.041 ms) zone=S1 personnes=156 |
| 8999,9 | 10:09:30 | SIM | INJ | envoie evt-0026 QUEUE_LEVEL |
| 9000,0 | 10:09:30 | A | T0 | recu evt-0026 QUEUE_LEVEL (transit 0.121 ms) zone=S1 personnes=125 |
| 9394,0 | 10:09:53 | C | T8 | attente a la securite : 12.5 min |
| 9394,2 | 10:09:53 | D | T2 | zone S1 : 125 personnes, attente 12.5 min publiee |
| 9400,5 | 10:09:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.051 [IA], normal, bande IA 31, T8 6.493 ms, bout en bout 400.510 ms |
| 9400,6 | 10:09:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 12.5 min d |
| 9408,0 | 10:09:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.811 [IA], PRIORITAIRE, bande IA 45, T8 13.939 ms, bout en bout 407.955 ms |
| 9408,1 | 10:09:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 9416,8 | 10:09:55 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 22.742 ms, bout en bout 416.758 ms |
| 9416,9 | 10:09:55 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.5 m |
| 9421,1 | 10:09:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.033 [IA], normal, bande IA 31, T8 27.065 ms, bout en bout 421.081 ms |
| 9421,2 | 10:09:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.5 min d |
| 9424,7 | 10:09:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.030 [IA], normal, bande IA 31, T8 30.694 ms, bout en bout 424.710 ms |
| 9424,8 | 10:09:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 9429,0 | 10:09:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 35.015 ms, bout en bout 429.032 ms |
| 9429,1 | 10:09:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 9499,9 | 10:10:00 | SIM | INJ | envoie evt-0027 QUEUE_LEVEL |
| 9500,1 | 10:10:00 | A | T0 | recu evt-0027 QUEUE_LEVEL (transit 0.205 ms) zone=S1 personnes=116 |
| 9549,6 | 10:10:03 | SIM | INJ | envoie evt-0028 FLIGHT_DELAY |
| 9549,9 | 10:10:03 | A | T0 | recu evt-0028 FLIGHT_DELAY (transit 0.248 ms) vol=TU717 retard_min=15 passagers=240 correspondances=20 |
| 9555,1 | 10:10:03 | C | T8 | DECISION TU717 (retard) : porte G33, risque 0.031 [IA], normal, bande IA 31, T8 5.096 ms, bout en bout 5.187 ms |
| 9555,1 | 10:10:03 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 10000,1 | 10:10:30 | SIM | INJ | envoie evt-0029 QUEUE_LEVEL |
| 10000,5 | 10:10:30 | A | T0 | recu evt-0029 QUEUE_LEVEL (transit 0.307 ms) zone=S1 personnes=44 |
| 10394,0 | 10:10:53 | C | T8 | attente a la securite : 4.4 min |
| 10394,1 | 10:10:53 | D | T2 | zone S1 : 44 personnes, attente 4.4 min publiee |
| 10402,1 | 10:10:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.048 [IA], normal, bande IA 31, T8 8.076 ms, bout en bout 401.652 ms |
| 10402,2 | 10:10:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 4.4 min de |
| 10410,2 | 10:10:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.439 [IA], PRIORITAIRE, bande IA 38, T8 16.201 ms, bout en bout 409.777 ms |
| 10410,3 | 10:10:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 10417,3 | 10:10:55 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.024 [IA], normal, bande IA 30, T8 23.282 ms, bout en bout 416.858 ms |
| 10417,4 | 10:10:55 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 4.4 mi |
| 10422,5 | 10:10:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 28.467 ms, bout en bout 422.044 ms |
| 10422,5 | 10:10:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 4.4 min de |
| 10426,1 | 10:10:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.026 [IA], normal, bande IA 30, T8 32.059 ms, bout en bout 425.635 ms |
| 10426,1 | 10:10:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 4 |
| 10430,3 | 10:10:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.043 [IA], normal, bande IA 31, T8 36.309 ms, bout en bout 429.885 ms |
| 10430,4 | 10:10:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 4. |
| 10434,6 | 10:10:56 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 40.551 ms, bout en bout 434.127 ms |
| 10434,6 | 10:10:56 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 10500,1 | 10:11:00 | SIM | INJ | envoie evt-0030 QUEUE_LEVEL |
| 10500,4 | 10:11:00 | A | T0 | recu evt-0030 QUEUE_LEVEL (transit 0.209 ms) zone=S1 personnes=40 |
| 11000,2 | 10:11:30 | SIM | INJ | envoie evt-0031 QUEUE_LEVEL |
| 11000,5 | 10:11:30 | A | T0 | recu evt-0031 QUEUE_LEVEL (transit 0.270 ms) zone=S1 personnes=65 |
| 11150,0 | 10:11:39 | SIM | INJ | envoie evt-0032 FLIGHT_DELAY |
| 11150,4 | 10:11:39 | A | T0 | recu evt-0032 FLIGHT_DELAY (transit 0.420 ms) vol=TU718 retard_min=30 passagers=150 correspondances=39 |
| 11157,4 | 10:11:39 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.087 [IA], normal, bande IA 32, T8 6.841 ms, bout en bout 6.995 ms |
| 11157,5 | 10:11:39 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 11394,1 | 10:11:53 | C | T8 | attente a la securite : 6.5 min |
| 11394,2 | 10:11:53 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 11400,2 | 10:11:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 6.112 ms, bout en bout 399.733 ms |
| 11400,3 | 10:11:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 11407,8 | 10:11:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.520 [IA], PRIORITAIRE, bande IA 40, T8 13.725 ms, bout en bout 407.346 ms |
| 11407,9 | 10:11:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 11414,2 | 10:11:54 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 20.159 ms, bout en bout 413.780 ms |
| 11414,3 | 10:11:54 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 6.5 mi |
| 11418,6 | 10:11:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 24.519 ms, bout en bout 418.141 ms |
| 11418,7 | 10:11:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 6.5 min de |
| 11422,4 | 10:11:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 28.315 ms, bout en bout 421.936 ms |
| 11422,5 | 10:11:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 6 |
| 11426,2 | 10:11:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 32.089 ms, bout en bout 425.711 ms |
| 11426,2 | 10:11:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 6. |
| 11430,6 | 10:11:55 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.023 [IA], normal, bande IA 30, T8 36.513 ms, bout en bout 430.134 ms |
| 11430,7 | 10:11:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 11434,2 | 10:11:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.077 [IA], normal, bande IA 31, T8 40.108 ms, bout en bout 433.729 ms |
| 11434,2 | 10:11:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 11500,1 | 10:12:00 | SIM | INJ | envoie evt-0033 QUEUE_LEVEL |
| 11500,5 | 10:12:00 | A | T0 | recu evt-0033 QUEUE_LEVEL (transit 0.297 ms) zone=S1 personnes=71 |
| 11616,7 | 10:12:07 | SIM | INJ | envoie evt-0034 FLIGHT_DELAY |
| 11617,2 | 10:12:07 | A | T0 | recu evt-0034 FLIGHT_DELAY (transit 0.405 ms) vol=TU712 retard_min=45 passagers=180 correspondances=20 |
| 11624,5 | 10:12:07 | C | T8 | DECISION TU712 (retard) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 7.118 ms, bout en bout 7.381 ms |
| 11624,6 | 10:12:07 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 12000,0 | 10:12:30 | SIM | INJ | envoie evt-0035 QUEUE_LEVEL |
| 12000,5 | 10:12:30 | A | T0 | recu evt-0035 QUEUE_LEVEL (transit 0.414 ms) zone=S1 personnes=115 |
| 12394,3 | 10:12:53 | C | T8 | attente a la securite : 11.5 min |
| 12394,4 | 10:12:53 | D | T2 | zone S1 : 115 personnes, attente 11.5 min publiee |
| 12403,5 | 10:12:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.054 [IA], normal, bande IA 31, T8 9.144 ms, bout en bout 403.010 ms |
| 12403,6 | 10:12:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 11.5 min d |
| 12412,5 | 10:12:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.955 [IA], PRIORITAIRE, bande IA 48, T8 18.146 ms, bout en bout 412.012 ms |
| 12412,6 | 10:12:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 12421,5 | 10:12:55 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.033 [IA], normal, bande IA 31, T8 27.129 ms, bout en bout 420.995 ms |
| 12421,6 | 10:12:55 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 11.5 m |
| 12428,4 | 10:12:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.034 [IA], normal, bande IA 31, T8 34.063 ms, bout en bout 427.929 ms |
| 12428,5 | 10:12:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.5 min d |
| 12434,7 | 10:12:56 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 40.389 ms, bout en bout 434.255 ms |
| 12434,8 | 10:12:56 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 12440,9 | 10:12:56 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.039 [IA], normal, bande IA 31, T8 46.590 ms, bout en bout 440.456 ms |
| 12441,0 | 10:12:56 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 12447,8 | 10:12:56 | C | T8 | DECISION TU717 (file) : porte G33, risque 0.035 [IA], normal, bande IA 31, T8 53.466 ms, bout en bout 447.332 ms |
| 12447,9 | 10:12:56 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G33, a pied vers G22 par G33>G32>G31>G30>H>S1>G22 (10.6 min de march |
| 12453,4 | 10:12:57 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.138 [IA], normal, bande IA 33, T8 59.022 ms, bout en bout 452.888 ms |
| 12453,4 | 10:12:57 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 12500,2 | 10:13:00 | SIM | INJ | envoie evt-0036 GATE_DOWN |
| 12500,5 | 10:13:00 | SIM | INJ | envoie evt-0037 QUEUE_LEVEL |
| 12500,7 | 10:13:00 | A | T0 | recu evt-0036 GATE_DOWN (transit 0.359 ms) porte=G33 cause=panne |
| 12500,7 | 10:13:00 | A | T5 | ALERTE G33 hors service : retiree des portes attribuables |
| 12500,7 | 10:13:00 | A | T5 | TU717 perd sa porte G33 : reaffectation demandee a C |
| 12500,9 | 10:13:00 | A | T4 | [thread 2] porte G18 reservee pour TU717 (la plus proche de G22) |
| 12508,5 | 10:13:00 | C | T8 | DECISION TU717 (porte_hs) : porte G18, risque 0.035 [IA], normal, bande IA 31, T8 7.726 ms, bout en bout 7.938 ms |
| 12508,6 | 10:13:00 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.5 min d |
| 12520,7 | 10:13:01 | A | T0 | recu evt-0037 QUEUE_LEVEL (transit 0.175 ms) zone=S1 personnes=114 |
| 12566,4 | 10:13:04 | SIM | INJ | envoie evt-0038 FLIGHT_DELAY |
| 12566,6 | 10:13:04 | A | T0 | recu evt-0038 FLIGHT_DELAY (transit 0.192 ms) vol=TU719 retard_min=10 passagers=150 correspondances=25 |
| 12572,9 | 10:13:04 | C | T8 | DECISION TU719 (retard) : porte G35, risque 0.040 [IA], normal, bande IA 31, T8 6.218 ms, bout en bout 6.333 ms |
| 12573,0 | 10:13:04 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 12666,5 | 10:13:10 | SIM | INJ | envoie evt-0039 FLIGHT_DELAY |
| 12666,9 | 10:13:10 | A | T0 | recu evt-0039 FLIGHT_DELAY (transit 0.375 ms) vol=TU718 retard_min=25 passagers=150 correspondances=39 |
| 12674,9 | 10:13:10 | C | T8 | DECISION TU718 (retard) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 7.782 ms, bout en bout 7.967 ms |
| 12674,9 | 10:13:10 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 13000,0 | 10:13:30 | SIM | INJ | envoie evt-0040 QUEUE_LEVEL |
| 13000,4 | 10:13:30 | A | T0 | recu evt-0040 QUEUE_LEVEL (transit 0.327 ms) zone=S1 personnes=151 |
| 13394,2 | 10:13:53 | C | T8 | attente a la securite : 15.1 min |
| 13394,3 | 10:13:53 | D | T2 | zone S1 : 151 personnes, attente 15.1 min publiee |
| 13401,2 | 10:13:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.067 [IA], normal, bande IA 31, T8 7.057 ms, bout en bout 400.859 ms |
| 13401,4 | 10:13:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 15.1 min d |
| 13408,6 | 10:13:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.945 [IA], PRIORITAIRE, bande IA 48, T8 14.394 ms, bout en bout 408.196 ms |
| 13408,7 | 10:13:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 13415,1 | 10:13:54 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.049 [IA], normal, bande IA 31, T8 20.939 ms, bout en bout 414.741 ms |
| 13415,2 | 10:13:54 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 15.1 m |
| 13421,0 | 10:13:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.047 [IA], normal, bande IA 31, T8 26.780 ms, bout en bout 420.582 ms |
| 13421,1 | 10:13:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 15.1 min d |
| 13426,0 | 10:13:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 31.778 ms, bout en bout 425.580 ms |
| 13426,0 | 10:13:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 13430,9 | 10:13:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.074 [IA], normal, bande IA 31, T8 36.719 ms, bout en bout 430.521 ms |
| 13431,0 | 10:13:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 15 |
| 13434,8 | 10:13:56 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.050 [IA], normal, bande IA 31, T8 40.567 ms, bout en bout 434.369 ms |
| 13434,8 | 10:13:56 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 15.1 min d |
| 13438,3 | 10:13:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.129 [IA], normal, bande IA 32, T8 44.100 ms, bout en bout 437.902 ms |
| 13438,3 | 10:13:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 13442,2 | 10:13:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.041 [IA], normal, bande IA 31, T8 48.055 ms, bout en bout 441.857 ms |
| 13442,3 | 10:13:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 13500,2 | 10:14:00 | SIM | INJ | envoie evt-0041 QUEUE_LEVEL |
| 13500,5 | 10:14:00 | A | T0 | recu evt-0041 QUEUE_LEVEL (transit 0.205 ms) zone=S1 personnes=145 |
| 14000,2 | 10:14:30 | SIM | INJ | envoie evt-0042 QUEUE_LEVEL |
| 14000,6 | 10:14:30 | A | T0 | recu evt-0042 QUEUE_LEVEL (transit 0.357 ms) zone=S1 personnes=129 |
| 14250,0 | 10:14:45 | SIM | INJ | envoie evt-0043 FLIGHT_DELAY |
| 14250,3 | 10:14:45 | A | T0 | recu evt-0043 FLIGHT_DELAY (transit 0.315 ms) vol=TU720 retard_min=10 passagers=220 correspondances=32 |
| 14256,8 | 10:14:45 | C | T8 | DECISION TU720 (retard) : porte G36, risque 0.340 [IA], PRIORITAIRE, bande IA 36, T8 6.317 ms, bout en bout 6.457 ms |
| 14256,8 | 10:14:45 | D | T6 | TU720 attend un bus (bande 36), dernier bus utile a 11:37:10 |
| 14256,8 | 10:14:45 | D | T6 | TU720 : bus B2 obtenu a 10:14:45 apres 0.0 min d'attente |
| 14256,8 | 10:14:45 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 14394,4 | 10:14:53 | C | T8 | attente a la securite : 12.9 min |
| 14394,5 | 10:14:53 | D | T2 | zone S1 : 129 personnes, attente 12.9 min publiee |
| 14401,8 | 10:14:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.049 [IA], normal, bande IA 31, T8 7.360 ms, bout en bout 401.133 ms |
| 14401,9 | 10:14:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 12.9 min d |
| 14413,3 | 10:14:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.949 [IA], PRIORITAIRE, bande IA 48, T8 18.947 ms, bout en bout 412.719 ms |
| 14413,4 | 10:14:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 14418,4 | 10:14:55 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.031 [IA], normal, bande IA 31, T8 24.002 ms, bout en bout 417.775 ms |
| 14418,5 | 10:14:55 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 12.9 m |
| 14422,2 | 10:14:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.032 [IA], normal, bande IA 31, T8 27.856 ms, bout en bout 421.628 ms |
| 14422,3 | 10:14:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 12.9 min d |
| 14426,0 | 10:14:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.026 [IA], normal, bande IA 31, T8 31.640 ms, bout en bout 425.412 ms |
| 14426,1 | 10:14:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 14430,0 | 10:14:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.045 [IA], normal, bande IA 31, T8 35.581 ms, bout en bout 429.354 ms |
| 14430,0 | 10:14:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 12 |
| 14433,7 | 10:14:56 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.033 [IA], normal, bande IA 31, T8 39.344 ms, bout en bout 433.117 ms |
| 14433,8 | 10:14:56 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 12.9 min d |
| 14437,4 | 10:14:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.069 [IA], normal, bande IA 31, T8 43.041 ms, bout en bout 436.814 ms |
| 14437,5 | 10:14:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 14441,3 | 10:14:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 46.921 ms, bout en bout 440.693 ms |
| 14441,3 | 10:14:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 14445,4 | 10:14:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.230 [IA], normal, bande IA 34, T8 51.003 ms, bout en bout 444.776 ms |
| 14445,4 | 10:14:56 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 14500,0 | 10:15:00 | SIM | INJ | envoie evt-0044 GATE_RELEASE |
| 14500,4 | 10:15:00 | A | T0 | recu evt-0044 GATE_RELEASE (transit 0.342 ms) porte=G12 cause=reparee |
| 14500,4 | 10:15:00 | SIM | INJ | envoie evt-0045 QUEUE_LEVEL |
| 14500,4 | 10:15:00 | A | T0 | porte G12 liberee |
| 14520,6 | 10:15:01 | A | T0 | recu evt-0045 QUEUE_LEVEL (transit 0.145 ms) zone=S1 personnes=130 |
| 15000,3 | 10:15:30 | SIM | INJ | envoie evt-0046 QUEUE_LEVEL |
| 15000,7 | 10:15:30 | A | T0 | recu evt-0046 QUEUE_LEVEL (transit 0.374 ms) zone=S1 personnes=93 |
| 15394,3 | 10:15:53 | C | T8 | attente a la securite : 9.3 min |
| 15394,4 | 10:15:53 | D | T2 | zone S1 : 93 personnes, attente 9.3 min publiee |
| 15400,9 | 10:15:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.048 [IA], normal, bande IA 31, T8 6.543 ms, bout en bout 400.195 ms |
| 15401,0 | 10:15:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.3 min de |
| 15408,7 | 10:15:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.969 [IA], PRIORITAIRE, bande IA 48, T8 14.417 ms, bout en bout 408.069 ms |
| 15408,8 | 10:15:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 15415,4 | 10:15:54 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.025 [IA], normal, bande IA 30, T8 21.132 ms, bout en bout 414.784 ms |
| 15415,5 | 10:15:54 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 9.3 mi |
| 15419,9 | 10:15:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.029 [IA], normal, bande IA 31, T8 25.598 ms, bout en bout 419.250 ms |
| 15420,0 | 10:15:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.3 min de |
| 15423,6 | 10:15:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.022 [IA], normal, bande IA 30, T8 29.308 ms, bout en bout 422.960 ms |
| 15423,7 | 10:15:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 15427,1 | 10:15:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.033 [IA], normal, bande IA 31, T8 32.819 ms, bout en bout 426.471 ms |
| 15427,2 | 10:15:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 15431,9 | 10:15:55 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 37.568 ms, bout en bout 431.220 ms |
| 15431,9 | 10:15:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 9.3 min de |
| 15436,5 | 10:15:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.058 [IA], normal, bande IA 31, T8 42.133 ms, bout en bout 435.785 ms |
| 15436,6 | 10:15:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 15440,3 | 10:15:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.034 [IA], normal, bande IA 31, T8 45.964 ms, bout en bout 439.616 ms |
| 15440,3 | 10:15:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 15443,9 | 10:15:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.181 [IA], normal, bande IA 33, T8 49.622 ms, bout en bout 443.274 ms |
| 15444,0 | 10:15:56 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 15500,1 | 10:16:00 | SIM | INJ | envoie evt-0047 QUEUE_LEVEL |
| 15500,3 | 10:16:00 | A | T0 | recu evt-0047 QUEUE_LEVEL (transit 0.198 ms) zone=S1 personnes=88 |
| 15833,2 | 10:16:20 | SIM | INJ | envoie evt-0048 FLIGHT_DELAY |
| 15833,6 | 10:16:20 | A | T0 | recu evt-0048 FLIGHT_DELAY (transit 0.336 ms) vol=TU721 retard_min=20 passagers=200 correspondances=14 |
| 15839,3 | 10:16:20 | C | T8 | DECISION TU721 (retard) : porte G37, risque 0.690 [IA], PRIORITAIRE, bande IA 43, T8 5.623 ms, bout en bout 5.737 ms |
| 15839,3 | 10:16:20 | D | T6 | TU721 attend un bus (bande 43), dernier bus utile a 11:34:44 |
| 15839,3 | 10:16:20 | D | T6 | TU721 : bus B3 obtenu a 10:16:20 apres 0.0 min d'attente |
| 15839,4 | 10:16:20 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 15999,8 | 10:16:30 | SIM | INJ | envoie evt-0049 QUEUE_LEVEL |
| 16000,3 | 10:16:30 | A | T0 | recu evt-0049 QUEUE_LEVEL (transit 0.436 ms) zone=S1 personnes=65 |
| 16394,1 | 10:16:53 | C | T8 | attente a la securite : 6.5 min |
| 16394,2 | 10:16:53 | D | T2 | zone S1 : 65 personnes, attente 6.5 min publiee |
| 16400,2 | 10:16:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.043 [IA], normal, bande IA 31, T8 6.147 ms, bout en bout 399.956 ms |
| 16400,3 | 10:16:54 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 6.5 min de |
| 16407,4 | 10:16:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.952 [IA], PRIORITAIRE, bande IA 48, T8 13.309 ms, bout en bout 407.118 ms |
| 16407,4 | 10:16:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 16411,4 | 10:16:54 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.019 [IA], normal, bande IA 30, T8 17.378 ms, bout en bout 411.187 ms |
| 16411,5 | 10:16:54 | D | T7 | NOTIFICATION TU713 : 16 passagers en correspondance, debarquement porte G15, a pied vers G24 par G15>H>S1>G22>G24 (8.1 min de marche, 6.5 mi |
| 16415,5 | 10:16:54 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.019 [IA], normal, bande IA 30, T8 21.485 ms, bout en bout 415.294 ms |
| 16415,6 | 10:16:54 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 6.5 min de |
| 16418,8 | 10:16:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.021 [IA], normal, bande IA 30, T8 24.702 ms, bout en bout 418.511 ms |
| 16418,8 | 10:16:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 6 |
| 16422,4 | 10:16:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.035 [IA], normal, bande IA 31, T8 28.353 ms, bout en bout 422.162 ms |
| 16422,5 | 10:16:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 6. |
| 16426,4 | 10:16:55 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.026 [IA], normal, bande IA 31, T8 32.338 ms, bout en bout 426.147 ms |
| 16426,4 | 10:16:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 6.5 min de |
| 16430,0 | 10:16:55 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.044 [IA], normal, bande IA 31, T8 35.937 ms, bout en bout 429.745 ms |
| 16430,0 | 10:16:55 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 16433,8 | 10:16:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.032 [IA], normal, bande IA 31, T8 39.709 ms, bout en bout 433.517 ms |
| 16433,8 | 10:16:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 16437,2 | 10:16:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.107 [IA], normal, bande IA 32, T8 43.098 ms, bout en bout 436.906 ms |
| 16437,2 | 10:16:56 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 16441,2 | 10:16:56 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.610 [IA], PRIORITAIRE, bande IA 42, T8 47.172 ms, bout en bout 440.981 ms |
| 16441,2 | 10:16:56 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 16500,2 | 10:17:00 | SIM | INJ | envoie evt-0050 GATE_RELEASE |
| 16500,4 | 10:17:00 | A | T0 | recu evt-0050 GATE_RELEASE (transit 0.174 ms) porte=G33 cause=reparee |
| 16500,4 | 10:17:00 | A | T0 | porte G33 liberee |
| 16500,4 | 10:17:00 | SIM | INJ | envoie evt-0051 QUEUE_LEVEL |
| 16520,6 | 10:17:01 | A | T0 | recu evt-0051 QUEUE_LEVEL (transit 0.150 ms) zone=S1 personnes=65 |
| 16683,1 | 10:17:11 | SIM | INJ | envoie evt-0052 FLIGHT_DELAY |
| 16683,4 | 10:17:11 | A | T0 | recu evt-0052 FLIGHT_DELAY (transit 0.238 ms) vol=TU713 retard_min=45 passagers=150 correspondances=16 |
| 16690,1 | 10:17:11 | C | T8 | DECISION TU713 (retard) : porte G15, risque 0.473 [IA], PRIORITAIRE, bande IA 39, T8 6.593 ms, bout en bout 6.711 ms |
| 16690,1 | 10:17:11 | D | T6 | TU713 attend un bus (bande 39), dernier bus utile a 11:35:06 |
| 16690,1 | 10:17:11 | D | T6 | TU713 : bus B4 obtenu a 10:17:11 apres 0.0 min d'attente |
| 16690,1 | 10:17:11 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 17000,0 | 10:17:30 | SIM | INJ | envoie evt-0053 QUEUE_LEVEL |
| 17001,0 | 10:17:30 | A | T0 | recu evt-0053 QUEUE_LEVEL (transit 0.948 ms) zone=S1 personnes=96 |
| 17049,8 | 10:17:33 | SIM | INJ | envoie evt-0054 FLIGHT_DELAY |
| 17050,1 | 10:17:33 | A | T0 | recu evt-0054 FLIGHT_DELAY (transit 0.300 ms) vol=TU711 retard_min=55 passagers=180 correspondances=31 |
| 17057,0 | 10:17:33 | C | T8 | DECISION TU711 (retard) : porte G10, risque 0.269 [IA], normal, bande IA 35, T8 6.712 ms, bout en bout 6.919 ms |
| 17057,1 | 10:17:33 | D | T7 | NOTIFICATION TU711 : 31 passagers en correspondance, debarquement porte G10, a pied vers G20 par G10>H>S1>G20 (8.1 min de marche, 9.6 min de |
| 17183,2 | 10:17:41 | SIM | INJ | envoie evt-0055 FLIGHT_DELAY |
| 17183,5 | 10:17:41 | A | T0 | recu evt-0055 FLIGHT_DELAY (transit 0.323 ms) vol=TU722 retard_min=25 passagers=220 correspondances=32 |
| 17190,6 | 10:17:41 | C | T8 | DECISION TU722 (retard) : porte G38, risque 0.767 [IA], PRIORITAIRE, bande IA 45, T8 6.937 ms, bout en bout 7.083 ms |
| 17190,6 | 10:17:41 | D | T6 | TU722 attend un bus (bande 45), dernier bus utile a 11:42:12 |
| 17190,6 | 10:17:41 | D | T6 | TU722 : bus B5 obtenu a 10:17:41 apres 0.0 min d'attente |
| 17190,7 | 10:17:41 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 17394,0 | 10:17:53 | C | T8 | attente a la securite : 9.6 min |
| 17394,2 | 10:17:53 | D | T2 | zone S1 : 96 personnes, attente 9.6 min publiee |
| 17400,8 | 10:17:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.342 [IA], PRIORITAIRE, bande IA 36, T8 6.821 ms, bout en bout 399.867 ms |
| 17400,9 | 10:17:54 | D | T6 | TU711 attend un bus (bande 36), dernier bus utile a 11:46:06 |
| 17407,5 | 10:17:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.971 [IA], PRIORITAIRE, bande IA 48, T8 13.440 ms, bout en bout 406.486 ms |
| 17407,6 | 10:17:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 17413,6 | 10:17:54 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.614 [IA], PRIORITAIRE, bande IA 42, T8 19.561 ms, bout en bout 412.608 ms |
| 17413,7 | 10:17:54 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 17418,5 | 10:17:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.026 [IA], normal, bande IA 30, T8 24.511 ms, bout en bout 417.557 ms |
| 17418,6 | 10:17:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 9.6 min de |
| 17423,1 | 10:17:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.025 [IA], normal, bande IA 30, T8 29.039 ms, bout en bout 422.085 ms |
| 17423,1 | 10:17:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 9 |
| 17426,6 | 10:17:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.033 [IA], normal, bande IA 31, T8 32.609 ms, bout en bout 425.655 ms |
| 17426,7 | 10:17:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 9. |
| 17431,1 | 10:17:55 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.027 [IA], normal, bande IA 31, T8 37.056 ms, bout en bout 430.102 ms |
| 17431,1 | 10:17:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 9.6 min de |
| 17435,3 | 10:17:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.061 [IA], normal, bande IA 31, T8 41.307 ms, bout en bout 434.354 ms |
| 17435,4 | 10:17:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 17438,6 | 10:17:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.038 [IA], normal, bande IA 31, T8 44.554 ms, bout en bout 437.600 ms |
| 17438,6 | 10:17:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 17442,1 | 10:17:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.198 [IA], normal, bande IA 34, T8 48.042 ms, bout en bout 441.088 ms |
| 17442,1 | 10:17:56 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 17445,7 | 10:17:56 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.706 [IA], PRIORITAIRE, bande IA 43, T8 51.681 ms, bout en bout 444.727 ms |
| 17445,8 | 10:17:56 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 17449,5 | 10:17:56 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.828 [IA], PRIORITAIRE, bande IA 46, T8 55.453 ms, bout en bout 448.499 ms |
| 17449,5 | 10:17:56 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 17499,9 | 10:18:00 | SIM | INJ | envoie evt-0056 QUEUE_LEVEL |
| 17500,3 | 10:18:00 | A | T0 | recu evt-0056 QUEUE_LEVEL (transit 0.280 ms) zone=S1 personnes=102 |
| 18000,1 | 10:18:30 | SIM | INJ | envoie evt-0057 QUEUE_LEVEL |
| 18000,4 | 10:18:30 | A | T0 | recu evt-0057 QUEUE_LEVEL (transit 0.179 ms) zone=S1 personnes=161 |
| 18394,1 | 10:18:53 | C | T8 | attente a la securite : 16.1 min |
| 18394,2 | 10:18:53 | D | T2 | zone S1 : 161 personnes, attente 16.1 min publiee |
| 18400,7 | 10:18:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.559 [IA], PRIORITAIRE, bande IA 41, T8 6.673 ms, bout en bout 400.413 ms |
| 18407,7 | 10:18:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.946 [IA], PRIORITAIRE, bande IA 48, T8 13.604 ms, bout en bout 407.343 ms |
| 18407,8 | 10:18:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 18415,0 | 10:18:54 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.727 [IA], PRIORITAIRE, bande IA 44, T8 20.906 ms, bout en bout 414.646 ms |
| 18415,1 | 10:18:54 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 18420,1 | 10:18:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.030 [IA], normal, bande IA 31, T8 25.974 ms, bout en bout 419.713 ms |
| 18420,2 | 10:18:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 16.1 min d |
| 18423,9 | 10:18:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.034 [IA], normal, bande IA 31, T8 29.783 ms, bout en bout 423.523 ms |
| 18423,9 | 10:18:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 18427,6 | 10:18:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.049 [IA], normal, bande IA 31, T8 33.530 ms, bout en bout 427.270 ms |
| 18427,7 | 10:18:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 16 |
| 18431,1 | 10:18:55 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.035 [IA], normal, bande IA 31, T8 37.062 ms, bout en bout 430.801 ms |
| 18431,2 | 10:18:55 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 16.1 min d |
| 18434,4 | 10:18:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.146 [IA], normal, bande IA 33, T8 40.355 ms, bout en bout 434.095 ms |
| 18434,5 | 10:18:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 18437,7 | 10:18:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.039 [IA], normal, bande IA 31, T8 43.651 ms, bout en bout 437.391 ms |
| 18437,8 | 10:18:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 18441,0 | 10:18:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.370 [IA], PRIORITAIRE, bande IA 37, T8 46.945 ms, bout en bout 440.684 ms |
| 18441,1 | 10:18:56 | D | T7 | NOTIFICATION TU720 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H |
| 18445,0 | 10:18:56 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.845 [IA], PRIORITAIRE, bande IA 46, T8 50.980 ms, bout en bout 444.719 ms |
| 18445,1 | 10:18:56 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 18449,4 | 10:18:56 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.890 [IA], PRIORITAIRE, bande IA 47, T8 55.296 ms, bout en bout 449.036 ms |
| 18449,4 | 10:18:56 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 18500,2 | 10:19:00 | SIM | INJ | envoie evt-0058 QUEUE_LEVEL |
| 18500,5 | 10:19:00 | A | T0 | recu evt-0058 QUEUE_LEVEL (transit 0.334 ms) zone=S1 personnes=155 |
| 19000,4 | 10:19:30 | SIM | INJ | envoie evt-0059 QUEUE_LEVEL |
| 19000,7 | 10:19:30 | A | T0 | recu evt-0059 QUEUE_LEVEL (transit 0.322 ms) zone=S1 personnes=116 |
| 19394,3 | 10:19:53 | C | T8 | attente a la securite : 11.6 min |
| 19394,4 | 10:19:53 | D | T2 | zone S1 : 116 personnes, attente 11.6 min publiee |
| 19401,8 | 10:19:54 | C | T8 | DECISION TU711 (file) : porte G10, risque 0.455 [IA], PRIORITAIRE, bande IA 39, T8 7.504 ms, bout en bout 401.032 ms |
| 19410,8 | 10:19:54 | C | T8 | DECISION TU712 (file) : porte G11, risque 0.957 [IA], PRIORITAIRE, bande IA 48, T8 16.566 ms, bout en bout 410.095 ms |
| 19410,9 | 10:19:54 | D | T7 | NOTIFICATION TU712 [PRIORITAIRE] : 20 passagers en correspondance, debarquement porte G11, bus B1 vers G22 par G11>G12>H>S1>G22 (9.3 min de  |
| 19417,4 | 10:19:55 | C | T8 | DECISION TU713 (file) : porte G15, risque 0.675 [IA], PRIORITAIRE, bande IA 43, T8 23.107 ms, bout en bout 416.635 ms |
| 19417,4 | 10:19:55 | D | T7 | NOTIFICATION TU713 [PRIORITAIRE] : 16 passagers en correspondance, debarquement porte G15, bus B4 vers G24 par G15>H>S1>G22>G24 (8.1 min de  |
| 19422,0 | 10:19:55 | C | T8 | DECISION TU714 (file) : porte G30, risque 0.041 [IA], normal, bande IA 31, T8 27.743 ms, bout en bout 421.272 ms |
| 19422,1 | 10:19:55 | D | T7 | NOTIFICATION TU714 : 21 passagers en correspondance, debarquement porte G30, a pied vers G26 par G30>H>S1>G26 (7.9 min de marche, 11.6 min d |
| 19426,8 | 10:19:55 | C | T8 | DECISION TU715 (file) : porte G31, risque 0.033 [IA], normal, bande IA 31, T8 32.513 ms, bout en bout 426.042 ms |
| 19426,8 | 10:19:55 | D | T7 | NOTIFICATION TU715 : 37 passagers en correspondance, debarquement porte G31, a pied vers G28 par G31>G30>H>S1>G26>G28 (10.7 min de marche, 1 |
| 19430,2 | 10:19:55 | C | T8 | DECISION TU716 (file) : porte G32, risque 0.046 [IA], normal, bande IA 31, T8 35.987 ms, bout en bout 429.515 ms |
| 19430,3 | 10:19:55 | D | T7 | NOTIFICATION TU716 : 32 passagers en correspondance, debarquement porte G32, a pied vers G20 par G32>G31>G30>H>S1>G20 (8.3 min de marche, 11 |
| 19434,2 | 10:19:56 | C | T8 | DECISION TU717 (file) : porte G18, risque 0.042 [IA], normal, bande IA 31, T8 39.960 ms, bout en bout 433.489 ms |
| 19434,3 | 10:19:56 | D | T7 | NOTIFICATION TU717 : 20 passagers en correspondance, debarquement porte G18, a pied vers G22 par G18>H>S1>G22 (8.6 min de marche, 11.6 min d |
| 19437,6 | 10:19:56 | C | T8 | DECISION TU718 (file) : porte G34, risque 0.075 [IA], normal, bande IA 31, T8 43.355 ms, bout en bout 436.884 ms |
| 19437,7 | 10:19:56 | D | T7 | NOTIFICATION TU718 : 39 passagers en correspondance, debarquement porte G34, a pied vers G24 par G34>G33>G32>G31>G30>H>S1>G22>G24 (13.4 min  |
| 19441,5 | 10:19:56 | C | T8 | DECISION TU719 (file) : porte G35, risque 0.037 [IA], normal, bande IA 31, T8 47.301 ms, bout en bout 440.830 ms |
| 19441,6 | 10:19:56 | D | T7 | NOTIFICATION TU719 : 25 passagers en correspondance, debarquement porte G35, a pied vers G26 par G35>G34>G33>G32>G31>G30>H>S1>G26 (13.6 min  |
| 19445,6 | 10:19:56 | C | T8 | DECISION TU720 (file) : porte G36, risque 0.228 [IA], normal, bande IA 34, T8 51.309 ms, bout en bout 444.838 ms |
| 19445,6 | 10:19:56 | D | T7 | NOTIFICATION TU720 : 32 passagers en correspondance, debarquement porte G36, bus B2 vers G28 par G36>G35>G34>G33>G32>G31>G30>H>S1>G26>G28 (1 |
| 19450,0 | 10:19:57 | C | T8 | DECISION TU721 (file) : porte G37, risque 0.788 [IA], PRIORITAIRE, bande IA 45, T8 55.785 ms, bout en bout 449.314 ms |
| 19450,1 | 10:19:57 | D | T7 | NOTIFICATION TU721 [PRIORITAIRE] : 14 passagers en correspondance, debarquement porte G37, bus B3 vers G20 par G37>G36>G35>G34>G33>G32>G31>G |
| 19453,9 | 10:19:57 | C | T8 | DECISION TU722 (file) : porte G38, risque 0.861 [IA], PRIORITAIRE, bande IA 46, T8 59.684 ms, bout en bout 453.212 ms |
| 19454,0 | 10:19:57 | D | T7 | NOTIFICATION TU722 [PRIORITAIRE] : 32 passagers en correspondance, debarquement porte G38, bus B5 vers G22 par G38>G37>G36>G35>G34>G33>G32>G |
| 20523,6 | 10:21:01 | C | NET | liaison avec A perdue |
| 20523,8 | 10:21:01 | D | NET | liaison avec A perdue |
| 20869,5 | 10:21:22 | C | NET | liaison avec D perdue |

## Temps événement → décision

*Événement → décision* : de la réception par A (T0) à la décision de C (T8). *Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente devant T0 quand les événements arrivent plus vite que son intervalle minimal. Le budget est vérifié sur cette seconde mesure. 
Budget du cadrage : 400 ms pour un retard ou une panne de porte ; pour la file de sécurité, 750 ms (période d'échantillonnage de T2, 500 ms, plus la deadline de T8, 250 ms).

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0003 | FLIGHT_DELAY | vol=TU711 retard_min=25 passagers=180 correspond | TU711 (retard) → G10, risque 0,052, normal | IA | 6,7 | 7,1 | 6,8 | 400 | oui |
| evt-0004 | QUEUE_LEVEL | zone=S1 personnes=69 | TU711 (file) → G10, risque 0,043, normal | IA | 399,3 | 399,7 | 399,3 | 750 | oui |
| evt-0007 | FLIGHT_DELAY | vol=TU712 retard_min=20 passagers=180 correspond | TU712 (retard) → G11, risque 0,576, prioritaire | IA | 6,6 | 6,9 | 6,7 | 400 | oui |
| evt-0006 | QUEUE_LEVEL | zone=S1 personnes=111 | TU711 (file) → G10, risque 0,051, normal | IA | 401,6 | 401,9 | 401,8 | 750 | oui |
| evt-0006 | QUEUE_LEVEL | zone=S1 personnes=111 | TU712 (file) → G11, risque 0,787, prioritaire | IA | 412,6 | 412,9 | 412,7 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU711 (file) → G10, risque 0,068, normal | IA | 400,6 | 400,8 | 400,7 | 750 | oui |
| evt-0009 | QUEUE_LEVEL | zone=S1 personnes=149 | TU712 (file) → G11, risque 0,835, prioritaire | IA | 408,7 | 408,9 | 408,7 | 750 | oui |
| evt-0011 | FLIGHT_DELAY | vol=TU713 retard_min=15 passagers=150 correspond | TU713 (retard) → G12, risque 0,066, normal | IA | 6,5 | 6,9 | 6,6 | 400 | oui |
| evt-0015 | FLIGHT_DELAY | vol=TU714 retard_min=15 passagers=240 correspond | TU714 (retard) → G30, risque 0,032, normal | IA | 7,3 | 7,7 | 7,4 | 400 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU711 (file) → G10, risque 0,044, normal | IA | 402,2 | 402,3 | 402,3 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU712 (file) → G11, risque 0,669, prioritaire | IA | 410,6 | 410,8 | 410,7 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU713 (file) → G12, risque 0,035, normal | IA | 418,2 | 418,3 | 418,3 | 750 | oui |
| evt-0014 | QUEUE_LEVEL | zone=S1 personnes=86 | TU714 (file) → G30, risque 0,026, normal | IA | 423,4 | 423,5 | 423,4 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU711 (file) → G10, risque 0,044, normal | IA | 400,7 | 401,0 | 400,8 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU712 (file) → G11, risque 0,477, prioritaire | IA | 408,6 | 408,9 | 408,7 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU713 (file) → G12, risque 0,037, normal | IA | 414,3 | 414,6 | 414,4 | 750 | oui |
| evt-0017 | QUEUE_LEVEL | zone=S1 personnes=59 | TU714 (file) → G30, risque 0,020, normal | IA | 419,5 | 419,8 | 419,5 | 750 | oui |
| evt-0019 | FLIGHT_DELAY | vol=TU715 retard_min=25 passagers=150 correspond | TU715 (retard) → G31, risque 0,025, normal | IA | 11,6 | 12,0 | 11,7 | 400 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU711 (file) → G10, risque 0,051, normal | IA | 400,5 | 400,7 | 400,6 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU712 (file) → G11, risque 0,755, prioritaire | IA | 408,8 | 409,1 | 409,0 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU713 (file) → G12, risque 0,040, normal | IA | 415,4 | 415,6 | 415,5 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU714 (file) → G30, risque 0,032, normal | IA | 421,6 | 421,8 | 421,7 | 750 | oui |
| evt-0020 | QUEUE_LEVEL | zone=S1 personnes=98 | TU715 (file) → G31, risque 0,028, normal | IA | 426,5 | 426,7 | 426,5 | 750 | oui |
| evt-0023 | FLIGHT_DELAY | vol=TU716 retard_min=30 passagers=220 correspond | TU716 (retard) → G32, risque 0,038, normal | IA | 6,5 | 6,9 | 6,6 | 400 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU711 (file) → G10, risque 0,044, normal | IA | 401,2 | 401,5 | 401,3 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU712 (file) → G11, risque 0,843, prioritaire | IA | 409,8 | 410,1 | 410,0 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU713 (file) → G12, risque 0,055, normal | IA | 417,0 | 417,3 | 417,1 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU714 (file) → G30, risque 0,030, normal | IA | 422,8 | 423,0 | 422,9 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU715 (file) → G31, risque 0,034, normal | IA | 429,1 | 429,4 | 429,3 | 750 | oui |
| evt-0022 | QUEUE_LEVEL | zone=S1 personnes=160 | TU716 (file) → G32, risque 0,049, normal | IA | 434,8 | 435,0 | 434,8 | 750 | oui |
| evt-0024 | GATE_DOWN | porte=G12 cause=panne | TU713 (porte_hs) → G15, risque 0,031, normal | IA | 10,9 | 11,1 | 10,9 | 400 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU711 (file) → G10, risque 0,051, normal | IA | 400,5 | 400,6 | 400,6 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU712 (file) → G11, risque 0,811, prioritaire | IA | 408,0 | 408,1 | 408,1 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU713 (file) → G15, risque 0,031, normal | IA | 416,8 | 416,9 | 416,9 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU714 (file) → G30, risque 0,033, normal | IA | 421,1 | 421,2 | 421,2 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU715 (file) → G31, risque 0,030, normal | IA | 424,7 | 424,8 | 424,8 | 750 | oui |
| evt-0026 | QUEUE_LEVEL | zone=S1 personnes=125 | TU716 (file) → G32, risque 0,049, normal | IA | 429,0 | 429,2 | 429,1 | 750 | oui |
| evt-0028 | FLIGHT_DELAY | vol=TU717 retard_min=15 passagers=240 correspond | TU717 (retard) → G33, risque 0,031, normal | IA | 5,2 | 5,4 | 5,2 | 400 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU711 (file) → G10, risque 0,048, normal | IA | 401,7 | 402,0 | 401,8 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU712 (file) → G11, risque 0,439, prioritaire | IA | 409,8 | 410,1 | 409,9 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU713 (file) → G15, risque 0,024, normal | IA | 416,9 | 417,2 | 417,0 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU714 (file) → G30, risque 0,026, normal | IA | 422,0 | 422,4 | 422,1 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU715 (file) → G31, risque 0,026, normal | IA | 425,6 | 426,0 | 425,7 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU716 (file) → G32, risque 0,043, normal | IA | 429,9 | 430,2 | 430,0 | 750 | oui |
| evt-0029 | QUEUE_LEVEL | zone=S1 personnes=44 | TU717 (file) → G33, risque 0,023, normal | IA | 434,1 | 434,4 | 434,2 | 750 | oui |
| evt-0032 | FLIGHT_DELAY | vol=TU718 retard_min=30 passagers=150 correspond | TU718 (retard) → G34, risque 0,087, normal | IA | 7,0 | 7,4 | 7,1 | 400 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 399,7 | 400,0 | 399,9 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,520, prioritaire | IA | 407,3 | 407,6 | 407,5 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 413,8 | 414,1 | 413,9 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 418,1 | 418,4 | 418,2 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 421,9 | 422,2 | 422,0 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 425,7 | 426,0 | 425,8 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G33, risque 0,023, normal | IA | 430,1 | 430,4 | 430,2 | 750 | oui |
| evt-0031 | QUEUE_LEVEL | zone=S1 personnes=65 | TU718 (file) → G34, risque 0,077, normal | IA | 433,7 | 434,0 | 433,8 | 750 | oui |
| evt-0034 | FLIGHT_DELAY | vol=TU712 retard_min=45 passagers=180 correspond | TU712 (retard) → G11, risque 0,952, prioritaire | IA | 7,4 | 7,8 | 7,5 | 400 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU711 (file) → G10, risque 0,054, normal | IA | 403,0 | 403,4 | 403,2 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU712 (file) → G11, risque 0,955, prioritaire | IA | 412,0 | 412,5 | 412,2 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU713 (file) → G15, risque 0,033, normal | IA | 421,0 | 421,4 | 421,1 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU714 (file) → G30, risque 0,034, normal | IA | 427,9 | 428,4 | 428,0 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU715 (file) → G31, risque 0,033, normal | IA | 434,3 | 434,7 | 434,4 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU716 (file) → G32, risque 0,039, normal | IA | 440,5 | 440,9 | 440,6 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU717 (file) → G33, risque 0,035, normal | IA | 447,3 | 447,8 | 447,5 | 750 | oui |
| evt-0035 | QUEUE_LEVEL | zone=S1 personnes=115 | TU718 (file) → G34, risque 0,138, normal | IA | 452,9 | 453,3 | 452,9 | 750 | oui |
| evt-0036 | GATE_DOWN | porte=G33 cause=panne | TU717 (porte_hs) → G18, risque 0,035, normal | IA | 7,9 | 8,3 | 8,0 | 400 | oui |
| evt-0038 | FLIGHT_DELAY | vol=TU719 retard_min=10 passagers=150 correspond | TU719 (retard) → G35, risque 0,040, normal | IA | 6,3 | 6,5 | 6,4 | 400 | oui |
| evt-0039 | FLIGHT_DELAY | vol=TU718 retard_min=25 passagers=150 correspond | TU718 (retard) → G34, risque 0,075, normal | IA | 8,0 | 8,4 | 8,1 | 400 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU711 (file) → G10, risque 0,067, normal | IA | 400,9 | 401,2 | 401,0 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU712 (file) → G11, risque 0,945, prioritaire | IA | 408,2 | 408,5 | 408,3 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU713 (file) → G15, risque 0,049, normal | IA | 414,7 | 415,1 | 414,8 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU714 (file) → G30, risque 0,047, normal | IA | 420,6 | 420,9 | 420,7 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU715 (file) → G31, risque 0,033, normal | IA | 425,6 | 425,9 | 425,7 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU716 (file) → G32, risque 0,074, normal | IA | 430,5 | 430,9 | 430,6 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU717 (file) → G18, risque 0,050, normal | IA | 434,4 | 434,7 | 434,4 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU718 (file) → G34, risque 0,129, normal | IA | 437,9 | 438,2 | 438,0 | 750 | oui |
| evt-0040 | QUEUE_LEVEL | zone=S1 personnes=151 | TU719 (file) → G35, risque 0,041, normal | IA | 441,9 | 442,2 | 441,9 | 750 | oui |
| evt-0043 | FLIGHT_DELAY | vol=TU720 retard_min=10 passagers=220 correspond | TU720 (retard) → G36, risque 0,340, prioritaire | IA | 6,5 | 6,8 | 6,5 | 400 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU711 (file) → G10, risque 0,049, normal | IA | 401,1 | 401,5 | 401,3 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU712 (file) → G11, risque 0,949, prioritaire | IA | 412,7 | 413,1 | 412,8 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU713 (file) → G15, risque 0,031, normal | IA | 417,8 | 418,1 | 417,9 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU714 (file) → G30, risque 0,032, normal | IA | 421,6 | 422,0 | 421,7 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU715 (file) → G31, risque 0,026, normal | IA | 425,4 | 425,8 | 425,5 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU716 (file) → G32, risque 0,045, normal | IA | 429,4 | 429,7 | 429,4 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU717 (file) → G18, risque 0,033, normal | IA | 433,1 | 433,5 | 433,2 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU718 (file) → G34, risque 0,069, normal | IA | 436,8 | 437,2 | 436,9 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU719 (file) → G35, risque 0,039, normal | IA | 440,7 | 441,1 | 440,8 | 750 | oui |
| evt-0042 | QUEUE_LEVEL | zone=S1 personnes=129 | TU720 (file) → G36, risque 0,230, normal | IA | 444,8 | 445,1 | 444,8 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU711 (file) → G10, risque 0,048, normal | IA | 400,2 | 400,6 | 400,3 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU712 (file) → G11, risque 0,969, prioritaire | IA | 408,1 | 408,5 | 408,2 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU713 (file) → G15, risque 0,025, normal | IA | 414,8 | 415,2 | 414,9 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU714 (file) → G30, risque 0,029, normal | IA | 419,2 | 419,6 | 419,3 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU715 (file) → G31, risque 0,022, normal | IA | 423,0 | 423,3 | 423,0 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU716 (file) → G32, risque 0,033, normal | IA | 426,5 | 426,9 | 426,5 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU717 (file) → G18, risque 0,027, normal | IA | 431,2 | 431,6 | 431,3 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU718 (file) → G34, risque 0,058, normal | IA | 435,8 | 436,2 | 435,9 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU719 (file) → G35, risque 0,034, normal | IA | 439,6 | 440,0 | 439,7 | 750 | oui |
| evt-0046 | QUEUE_LEVEL | zone=S1 personnes=93 | TU720 (file) → G36, risque 0,181, normal | IA | 443,3 | 443,7 | 443,3 | 750 | oui |
| evt-0048 | FLIGHT_DELAY | vol=TU721 retard_min=20 passagers=200 correspond | TU721 (retard) → G37, risque 0,690, prioritaire | IA | 5,7 | 6,1 | 5,8 | 400 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU711 (file) → G10, risque 0,043, normal | IA | 400,0 | 400,4 | 400,1 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU712 (file) → G11, risque 0,952, prioritaire | IA | 407,1 | 407,6 | 407,2 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU713 (file) → G15, risque 0,019, normal | IA | 411,2 | 411,6 | 411,3 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU714 (file) → G30, risque 0,019, normal | IA | 415,3 | 415,7 | 415,4 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU715 (file) → G31, risque 0,021, normal | IA | 418,5 | 419,0 | 418,6 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU716 (file) → G32, risque 0,035, normal | IA | 422,2 | 422,6 | 422,2 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU717 (file) → G18, risque 0,026, normal | IA | 426,1 | 426,6 | 426,2 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU718 (file) → G34, risque 0,044, normal | IA | 429,7 | 430,2 | 429,8 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU719 (file) → G35, risque 0,032, normal | IA | 433,5 | 434,0 | 433,6 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU720 (file) → G36, risque 0,107, normal | IA | 436,9 | 437,4 | 437,0 | 750 | oui |
| evt-0049 | QUEUE_LEVEL | zone=S1 personnes=65 | TU721 (file) → G37, risque 0,610, prioritaire | IA | 441,0 | 441,4 | 441,0 | 750 | oui |
| evt-0052 | FLIGHT_DELAY | vol=TU713 retard_min=45 passagers=150 correspond | TU713 (retard) → G15, risque 0,473, prioritaire | IA | 6,7 | 7,0 | 6,8 | 400 | oui |
| evt-0054 | FLIGHT_DELAY | vol=TU711 retard_min=55 passagers=180 correspond | TU711 (retard) → G10, risque 0,269, normal | IA | 6,9 | 7,2 | 7,0 | 400 | oui |
| evt-0055 | FLIGHT_DELAY | vol=TU722 retard_min=25 passagers=220 correspond | TU722 (retard) → G38, risque 0,767, prioritaire | IA | 7,1 | 7,4 | 7,2 | 400 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU711 (file) → G10, risque 0,342, prioritaire | IA | 399,9 | 400,8 | — | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU712 (file) → G11, risque 0,971, prioritaire | IA | 406,5 | 407,4 | 406,6 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU713 (file) → G15, risque 0,614, prioritaire | IA | 412,6 | 413,6 | 412,7 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU714 (file) → G30, risque 0,026, normal | IA | 417,6 | 418,5 | 417,6 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU715 (file) → G31, risque 0,025, normal | IA | 422,1 | 423,0 | 422,1 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU716 (file) → G32, risque 0,033, normal | IA | 425,7 | 426,6 | 425,7 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU717 (file) → G18, risque 0,027, normal | IA | 430,1 | 431,1 | 430,2 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU718 (file) → G34, risque 0,061, normal | IA | 434,4 | 435,3 | 434,4 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU719 (file) → G35, risque 0,038, normal | IA | 437,6 | 438,6 | 437,7 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU720 (file) → G36, risque 0,198, normal | IA | 441,1 | 442,0 | 441,2 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU721 (file) → G37, risque 0,706, prioritaire | IA | 444,7 | 445,7 | 444,8 | 750 | oui |
| evt-0053 | QUEUE_LEVEL | zone=S1 personnes=96 | TU722 (file) → G38, risque 0,828, prioritaire | IA | 448,5 | 449,5 | 448,5 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU711 (file) → G10, risque 0,559, prioritaire | IA | 400,4 | 400,6 | — | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU712 (file) → G11, risque 0,946, prioritaire | IA | 407,3 | 407,5 | 407,5 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU713 (file) → G15, risque 0,727, prioritaire | IA | 414,6 | 414,8 | 414,8 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU714 (file) → G30, risque 0,030, normal | IA | 419,7 | 420,0 | 419,9 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU715 (file) → G31, risque 0,034, normal | IA | 423,5 | 423,7 | 423,6 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU716 (file) → G32, risque 0,049, normal | IA | 427,3 | 427,5 | 427,3 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU717 (file) → G18, risque 0,035, normal | IA | 430,8 | 431,0 | 430,9 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU718 (file) → G34, risque 0,146, normal | IA | 434,1 | 434,3 | 434,2 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU719 (file) → G35, risque 0,039, normal | IA | 437,4 | 437,6 | 437,5 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU720 (file) → G36, risque 0,370, prioritaire | IA | 440,7 | 440,9 | 440,7 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU721 (file) → G37, risque 0,845, prioritaire | IA | 444,7 | 444,9 | 444,8 | 750 | oui |
| evt-0057 | QUEUE_LEVEL | zone=S1 personnes=161 | TU722 (file) → G38, risque 0,890, prioritaire | IA | 449,0 | 449,2 | 449,1 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU711 (file) → G10, risque 0,455, prioritaire | IA | 401,0 | 401,4 | — | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU712 (file) → G11, risque 0,957, prioritaire | IA | 410,1 | 410,4 | 410,2 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU713 (file) → G15, risque 0,675, prioritaire | IA | 416,6 | 417,0 | 416,7 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU714 (file) → G30, risque 0,041, normal | IA | 421,3 | 421,6 | 421,4 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU715 (file) → G31, risque 0,033, normal | IA | 426,0 | 426,4 | 426,1 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU716 (file) → G32, risque 0,046, normal | IA | 429,5 | 429,8 | 429,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU717 (file) → G18, risque 0,042, normal | IA | 433,5 | 433,8 | 433,6 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU718 (file) → G34, risque 0,075, normal | IA | 436,9 | 437,2 | 436,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU719 (file) → G35, risque 0,037, normal | IA | 440,8 | 441,2 | 440,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU720 (file) → G36, risque 0,228, normal | IA | 444,8 | 445,2 | 444,9 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU721 (file) → G37, risque 0,788, prioritaire | IA | 449,3 | 449,7 | 449,4 | 750 | oui |
| evt-0059 | QUEUE_LEVEL | zone=S1 personnes=116 | TU722 (file) → G38, risque 0,861, prioritaire | IA | 453,2 | 453,5 | 453,2 | 750 | oui |

**147 / 147 décisions dans leur budget.**

![Chronologie](chronologie.png)


# Les questions du jury : `demo_1`

Chiffres de cette exécution (journaux et mesures du dossier), de l'analyse du M5 (`results/m5.md`) et de la campagne M8 (`results/m8.md`).

## 1. Quelle tâche était critique ?

**T5, l'alerte critique.** À 10:08:00, la porte G12 tombe en panne (evt-0002). T5 est la tâche la plus urgente du système : deadline 50 ms, priorité 80, juste sous T0 qui reçoit les événements. Le chemin critique de cet événement, tel qu'il s'est déroulé :

| Instant (ms après réception) | Tâche | Ce qui se passe |
|---|---|---|
| 0,000 | T0 | A reçoit l'événement (acquisition) : « recu evt-0002 GATE_DOWN (transit 0.147 ms) porte=G12 cause=passerelle en panne » |
| 0,084 | T5 | A retire la porte des portes attribuables (alerte critique) : « ALERTE G12 hors service : retiree des portes attribuables » |
| 0,202 | T4 | A réserve une nouvelle porte sous le moniteur : « [thread 1] porte G15 reservee pour TU701 (la plus proche de G22) » |
| 7,916 | T8 | C décide, après avis de l'IA : « DECISION TU701 (porte_hs) : porte G15, risque 0.835 [IA], PRIORITAIRE, bande IA 46, T8 … » |
| 7,973 | T7 | D notifie les passagers en correspondance : « NOTIFICATION TU701 [PRIORITAIRE] : 35 passagers en correspondance, debarquement porte G… » |

## 2. Quelle était sa deadline ?

Les deadlines du cadrage (`rapport/01-cadrage.md`), le temps de réponse mesuré dans cette exécution, et celui que l'analyse du M5 garantit au pire :

| Tâche | Rôle | Priorité | Deadline D (ms) | R mesuré, max (ms) | R analyse M5 (ms) | Marge mesurée (ms) |
|---|---|---|---|---|---|---|
| T0 | Acquisition des événements | 85 | 20 | 0,046 | 5,2 | 20,0 |
| T5 | Alerte critique (porte HS) | 80 | 50 | 0,122 | 7,2 | 49,9 |
| T1 | Surveillance des vols | 75 | 100 | 0,480 | 12,2 | 99,5 |
| T4 | Allocation des portes | 74 | 100 | 0,045 | 78,2 | 100,0 |
| T8 | Décision (attente IA comprise) | 70 | 250 | 8,120 | 17,2 | 241,9 |
| T2 | Files de sécurité | 55 | 500 | 0,612 | 52,2 | 499,4 |
| T6 | Chemin du groupe (bande IA) | 40 | 300 | 0,130 | 28,2 | 299,9 |
| T7 | Notification (bande IA) | 40 | 500 | 0,017 | 54,2 | 500,0 |
| T9 | Vidage du journal | 10 | 1000 | 10,583 | 59,1 | 989,4 |

Aucune tâche ne dépasse sa deadline, et chaque R mesuré reste sous le R de l'analyse, qui est une borne. T8 inclut l'attente de la réponse de l'IA.

## 3. Pourquoi a-t-elle été exécutée avant une autre ?

- **Bande haute : Deadline Monotonic.** Plus la deadline est courte, plus la priorité SCHED_FIFO est haute : T0 (20 ms) 85, T5 (50 ms) 80, T1 et T4 (100 ms) 75 et 74, T8 (250 ms) 70, T2 (500 ms) 55. Lors de la panne, T5 (80) passe avant T4 (74), qui passe avant T8 (70) : l'ordre du tableau ci-dessus. Le M5 a comparé RM, DM et EDF : DM tient jusqu'à U = 0,9 sur le nœud A, RM manque T5 dès U = 0,6 (sa deadline, 50 ms, est plus courte que sa période, 200 ms).
- **Bande IA (30 à 49) : le risque.** T6 et T7 traitent les groupes de passagers avec la priorité 30 + 19 × risque, calculée par l'IA (TU701 : risque 0,958 → bande 48). Un groupe à risque élevé passe devant, sans jamais dépasser une tâche de la bande haute (M6 : 75 passagers sur 75 en correspondance avec l'IA, 40 sur 75 en ordre fixe).

## 4. Quelle ressource était protégée par le sémaphore ?

- **Les portes (nœud A).** Un moniteur : un mutex à héritage de priorité protège l'état des portes, un sémaphore compte les portes libres. T4 y réserve, T5 y retire une porte en panne. Le M4 a montré la course sans lui : deux vols sur la même porte.
  - Ici : « [thread 1] porte G15 reservee pour TU701 (la plus proche de G22) ».
  - État final : G10:TU702 G11:TU703 G12:HS G15:TU701 G18:libre ; contrôle du moniteur : cohérent.
- **Les bus (nœud D).** Un sémaphore compté (5 bus, `NB_BUS`) : un groupe de passagers en attend un, au plus jusqu'au dernier bus utile. Les T6 en attente sont réveillés par ordre de priorité, donc de risque.
  - Ici : « TU701 : bus B1 obtenu a 10:05:00 apres 0.0 min d'attente ».

## 5. Quel a été le temps de réponse ?

De l'envoi de l'événement à la décision de C, mesuré sur `CLOCK_MONOTONIC`, commune à tous les processus :

| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |
|---|---|---|---|---|---|---|---|---|---|
| evt-0001 | FLIGHT_DELAY | vol=TU701 retard_min=25 passagers=240 correspond | TU701 (retard) → G12, risque 0,849, prioritaire | IA | 8,2 | 8,6 | 8,3 | 400 | oui |
| evt-0002 | GATE_DOWN | porte=G12 cause=passerelle en panne | TU701 (porte_hs) → G15, risque 0,835, prioritaire | IA | 7,9 | 8,1 | 8,0 | 400 | oui |
| evt-0003 | QUEUE_LEVEL | zone=S1 personnes=150 | TU701 (file) → G15, risque 0,958, prioritaire | IA | 415,0 | 415,4 | 415,2 | 750 | oui |

La décision « file » attend l'échantillon suivant de la file (T2, toutes les 500 ms) : son budget est 750 ms.

## 6. Que se passe-t-il si le nombre d'événements double ?

| Scénario | Exécutions | Événements par exécution | Retard, porte : médiane (ms) | Max (ms) | Dans le budget | Échéances manquées |
|---|---|---|---|---|---|---|
| charge_x1 | 3 | 29 | 7,9 | 39,7 | 228 / 228 | 0 |
| charge_x2 (double) | 3 | 59 | 7,2 | 12,8 | 441 / 441 | 0 |

- **Doubler ne change rien de visible.** L'analyse du M5 suppose déjà le pire : chaque tâche sporadique libérée à son intervalle minimal. U = 0,33 dans ce cas, et DM tient jusqu'à U = 0,9. Tant que les événements respectent ces intervalles, en doubler le nombre reste dans ce qui est garanti.
- **Beaucoup plus** (M8, jusqu'à 189 événements/s, x128) : T0 ne prend qu'un événement toutes les 20 ms (50/s). En ordre d'arrivée, des retards attendaient derrière des mesures de file : 811,9 ms au pire, hors budget, **sans aucune échéance manquée**. Corrigé par le tri à l'entrée de T0 : 177,1 ms au pire.

## 7. Et si l'IA ne répond pas ?

C attend l'IA au plus 200 ms (`sem_clockwait`), puis applique sa règle de repli : plus de 20 correspondances et moins de 40 min de marge, prioritaire. Scénario `ia_coupee`, 3 exécutions : décision à 201,2 ms au pire, 9 / 9 dans le budget, 0 échéance manquée. Les décisions de porte sont les mêmes qu'avec l'IA ; seul l'ordre des groupes dans la bande IA redevient l'ordre fixe.


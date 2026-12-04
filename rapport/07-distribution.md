# 7. Distribution sur TCP (M7)

Objectif du milestone : faire tourner A, C et D en **trois processus séparés**, reliés par
TCP, sans changer une seule décision et sans mettre de réseau dans une tâche critique. Puis
mesurer ce que coûte une liaison : aller-retour, latence en fonction du débit, pertes,
reprise après une panne.

Tout se relance par `sudo make m7` (environ 5 minutes). Le rapport est `results/m7.md`, la
courbe `results/m7/latence.png`. Les mesures de chaque processus sont dans `results/m7/*.md`,
leurs journaux dans `results/m7/*.log`. L'essai de surcharge fait avant le plafond de
réception est dans `results/m7_sans_plafond.md`.

## 7.1 Qui parle à qui

```
                  injecteur (sim/injecteur.py)
                          │ TCP 5000
                          ▼
   ┌──────────── A (--role a) ────────────┐       B (Python, TCP 5001)
   │ T0, T1, T4, T5, moniteur des portes  │              ▲
   └───▲───────────────▲──────────────────┘              │ RISK_REQ / RISK
       │ 6001          │ 6001                            │
       │               │                    ┌────────────┴───────────┐
       │               └────────────────────┤ C (--role c) : T8      │
       │                                    └────────────▲───────────┘
       │                                                 │ 6002
   ┌───┴──────────── D (--role d) ───────────────────────┴──┐
   │ T2, T6 (pool de 4), T7, bus                             │
   └─────────────────────────────────────────────────────────┘
```

Le programme reste unique (`build/airport`). `--role all` garde les trois nœuds dans un
processus (M3 à M6) ; `--role a|c|d` n'en démarre qu'un et ouvre les liaisons décrites par
`--noeuds A=127.0.0.1:6001,C=127.0.0.1:6002,D=127.0.0.1:6003`.

| Message | Va vers | Exemple |
|---|---|---|
| `EVENT` (retard, porte HS) | C | A reçoit l'événement de l'injecteur, T0 le route vers C |
| `QUEUE_LEVEL` | D | A → D, échantillonné par T2 |
| `GATE_REQ` | A | C demande une porte ; **A reste le seul propriétaire des portes** |
| `GATE_ACK` | C | A répond à C : porte accordée, ou refus |
| `RISK` | C | B → C (connexion directe, inchangée) |
| `GROUP_REQ` | D | C → D : groupe en correspondance, avec sa bande IA |

Le routage est une table (`node_a_edge/routage.c`) : si le destinataire est dans le
processus, le message va dans la file de la tâche, comme avant ; sinon il part par
`reseau_envoyer`. Les tâches ne savent pas si leur correspondant est local ou distant.

**Une connexion par paire**, ouverte par le nœud de plus grande lettre (C vers A, D vers A
et C). Le premier message est un PING de présentation qui dit qui parle. Le côté qui se
connecte retente toutes les 200 ms tant que le pair ne répond pas, et après une coupure.

## 7.2 Pas de réseau dans une tâche critique

| Thread | Priorité SCHED_FIFO | Ce qu'il fait |
|---|---|---|
| Réception (un par connexion) | 84 | Découpe le flux en lignes, décode le JSON, dépose dans la file de la tâche. Répond PONG à un PING. |
| Envoi (un par pair) | 83 | Retire de la file sortante du pair, encode, écrit sur la socket |
| Écoute | 84 | `accept`, puis un thread de réception par connexion |
| Sonde | 20 | Dépose un PING toutes les 100 ms sur chaque liaison sortante |

- **Envoi** : une tâche (T4, T8…) dépose le message dans la file sortante du pair et
  repart. La file ne bloque jamais : pleine, elle jette et compte la perte. L'écriture sur
  la socket, qui peut bloquer, est faite par le thread d'envoi, avec `SO_SNDTIMEO` = 100 ms.
- **Réception** : TCP est un flux, pas une suite de messages. `net_lire_ligne` garde un
  tampon par connexion, découpe aux fins de ligne et gère les lectures partielles (une ligne
  coupée en deux `recv`, ou deux lignes dans un seul).
- `TCP_NODELAY` sur chaque socket : sans lui, l'algorithme de Nagle retarde les petits
  messages jusqu'à 40 ms.
- Les threads réseau sont au-dessus de la bande haute, comme des gestionnaires
  d'interruption : leur travail est court (section 7.5), et un message reçu doit atteindre
  la file de sa tâche sans attendre derrière elle.

**Horloge du scénario.** Seul A reçoit l'injecteur. C et D avancent leur horloge de scénario
à partir des messages reçus (champ `t_scenario`, à la seconde), sans jamais reculer
(`horloge_scenario_avancer`). `CLOCK_MONOTONIC` est commune à tous les processus d'une
machine : les temps de bout en bout restent mesurables d'un processus à l'autre.

**Fin d'exécution.** A s'arrête après l'injection et le délai de grâce. C et D voient la
liaison avec A se fermer, attendent 300 ms et font leur bilan.

## 7.3 Mêmes décisions une fois réparti

C'est le critère de fin du plan. TU701 en un processus puis réparti :

| Cause | Porte | Risque | Bande IA | Bout en bout, un processus | Bout en bout, réparti |
|---|---|---|---|---|---|
| retard | G12 | 0,538 | 40 | 7,7 ms | 7,4 ms |
| porte_hs | G15 | 0,514 | 40 | 3,8 ms | 8,8 ms |
| file | G15 | 0,844 | 46 | 434 ms | 424 ms |

Même porte, même risque, même bande, même bus (B1) pour le groupe, 35 / 35 passagers, même
état final des portes. Le réseau ajoute de l'ordre de 0,1 ms par saut (section 7.4). C'est
moins que les écarts d'une exécution à l'autre, qui viennent surtout de l'attente de l'IA
(4 à 8 ms). La décision « file » attend
l'échantillonnage de la file par T2 (période 500 ms) dans les deux cas.

`trois_vols` réparti, avec la bande IA guidée, rend le même résultat qu'au M6 : 75 / 75
passagers, TU701 servi avant TU703.

## 7.4 Latence en fonction du débit

`build/banc_reseau` (`tests/banc_reseau.c`) se présente à C comme un pair X et lui envoie
des PING à débit fixe, à dates absolues. Le thread de réception de C répond PONG. Le banc est
en SCHED_FIFO 82 sur le même cœur que les nœuds.

![Latence en fonction du débit](../results/m7/latence.png)

| Débit visé (msg/s) | Débit tenu | Aller-retour médian | 99e centile | Pertes |
|---|---|---|---|---|
| 10 | 10 | 0,140 ms | 0,280 ms | 0 |
| 100 | 100 | 0,115 ms | 0,249 ms | 0 |
| 1 000 | 1 000 | 0,058 ms | 0,162 ms | 0 |
| 2 000 | 2 000 | 0,044 ms | 0,126 ms | 0 |
| 5 000 | 5 000 | 2 225 ms | 4 430 ms | 0 |
| 20 000 | 3 815 | 8 975 ms | 9 942 ms | 0 |
| 100 000 | 2 382 | 16 104 ms | 16 820 ms | 0 |

Les chiffres complets (aller simple, maximum) sont dans `results/m7.md`. Entre nœuds, les sondes
toutes les 100 ms donnent 0,05 à 0,16 ms d'aller-retour médian et 0,15 à 0,63 ms au 99e centile,
selon la liaison et l'exécution.

- **Jusqu'au plafond (2 000 msg/s)**, l'aller-retour reste sous 0,15 ms en médiane et sous
  0,3 ms au 99e centile. Il *baisse* quand le débit monte : à 10 msg/s le cœur s'endort entre
  deux messages et chaque réveil coûte ; à 2 000 msg/s les threads restent chauds.
- **Au-delà**, le thread de réception de C s'endort au lieu de lire. Les messages attendent
  dans les tampons TCP : la latence devient un temps de file d'attente (secondes). Quand les
  tampons sont pleins, l'écriture du banc bloque et le débit tenu retombe. **Aucune perte** :
  TCP ne jette rien, et la file sortante de C ne déborde pas.

## 7.5 Le plafond de réception

Le plafond n'était pas prévu au départ. Le premier banc montait jusqu'à 200 000 msg/s sans
limite. Résultat (`results/m7_sans_plafond.md`) :

- le cœur sature vers 40 000 msg/s ;
- **T1 de A a manqué 121 échéances**, avec un temps de réponse de 5 s. Le thread de
  réception de C (84), son thread d'envoi (83) et le banc (82) passaient tous devant T1 (75),
  alors que seul C recevait le flot ;
- T0 (85, au-dessus du thread de réception) n'a rien vu.

Un thread de réception prioritaire est une source d'activations comme une autre : sans
intervalle minimal, l'analyse de temps de réponse ne le borne pas. D'où le plafond, dans
`recevoir()` (`common/reseau.c`) :

- au plus `RESEAU_DEBIT_MAX` = 2 000 messages par seconde et par liaison, avec une rafale
  de `RESEAU_RAFALE` = 50 (algorithme GCRA, un seau à jetons sans compteur) ;
- au-delà, le thread dort jusqu'à la date permise au lieu de lire la socket ;
- le contrôle de flux de TCP freine alors l'émetteur. Rien n'est perdu ; le message attend.

Le thread de réception devient une tâche sporadique de Tmin = 0,5 ms. Sur une fenêtre de
100 ms, une liaison lui impose au plus 50 + 200 = 250 messages. Le coût par message est
mesuré : temps CPU du thread divisé par le nombre de messages, colonnes *C réception* et
*C envoi* du bilan des liaisons. Sous le flot du banc : 19,2 µs pour recevoir un PING et
21,4 µs pour envoyer le PONG. Au pire, une liaison coûte donc 250 × 40,6 µs ≈ 10 ms par
fenêtre de 100 ms, soit 10 % du cœur. Ce terme s'ajoute à l'interférence de l'analyse du M5,
comme une tâche de plus au-dessus de T1..T8 (T0, à 85, n'est pas concerné) :

- T1 (D = 100 ms) garde une marge de plus de 80 ms ;
- T5 (D = 50 ms) subit au plus (50 + 100) × 40,6 µs ≈ 6 ms.

Le même banc, poussé à 100 000 msg/s avec le plafond, ne fait plus manquer aucune échéance. Le
R max de T1 monte à 21 ms pendant le banc (1 ms sans), ce qui reste dans la borne.

2 000 msg/s, c'est des centaines de fois le trafic du scénario (quelques messages par
seconde, plus 10 sondes). Le plafond ne gêne donc pas le fonctionnement normal. Il ne sert
qu'en cas de flot anormal : pair défaillant, boucle de messages, attaque.

## 7.6 Panne et reprise

Après le banc, D est tué par `kill -9`, puis relancé 1,5 s plus tard :

- A et C voient la coupure tout de suite : le noyau ferme les sockets du processus tué, la
  lecture rend 0, `liaison avec D perdue`.
- D relancé se reconnecte à A et à C. Le bilan des liaisons montre **2 connexions** de D
  vues par A et par C.
- TCP ne rejoue rien. Les messages déposés pour D pendant la coupure sont perdus et
  comptés (`Perdus (non connecté)`). Ici il n'y en a pas, car rien n'était en vol.
- TU701 rejoué ensuite sur le système recousu donne les mêmes décisions et 35 / 35
  passagers.

## 7.7 Limites

- **Une seule machine.** Les trois processus partagent la boucle locale et le cœur 0. Les
  latences mesurées sont celles de la pile TCP du noyau et de l'ordonnanceur, pas d'un vrai
  réseau. Sur deux machines, il faudrait :
  - ajouter le temps de propagation et la gigue du réseau ;
  - synchroniser les horloges (PTP) pour mesurer un aller simple ; l'aller-retour, lui,
    reste mesurable sans synchronisation.
- **Pas de reprise d'état.** Un D relancé repart vide : les groupes en attente d'un bus
  avant la panne sont oubliés. Il faudrait que C renvoie les `GROUP_REQ` non acquittés, ou
  journaliser l'état de D.
- **Pas d'accusé de réception applicatif.** Un message accepté par TCP peut être perdu si
  le processus récepteur meurt avant de le traiter. Pour `GATE_REQ`, ce n'est pas grave :
  C a un délai d'attente de la réponse et un repli. Pour `GROUP_REQ`, voir le point
  précédent.
- **Plafond uniforme.** Le même plafond s'applique à toutes les liaisons. Un plafond par
  type de message, ou une file par priorité, protégerait mieux `GATE_REQ` d'un flot de
  `QUEUE_LEVEL`.
- **Une passe par configuration.** Les latences sont des ordres de grandeur sur WSL 2, pas
  des statistiques.

## 7.8 Fichiers

| Fichier | Rôle |
|---|---|
| `common/net.c`, `common/net.h` | TCP : écoute, connexion avec `TCP_NODELAY`, envoi d'une ligne, lecture ligne par ligne avec lectures partielles |
| `common/reseau.c`, `common/reseau.h` | Liaisons entre nœuds : présentation, reconnexion, threads d'envoi et de réception, plafond GCRA, sondes, bilan |
| `common/protocole.c` | Types `PING` et `PONG` |
| `common/horloge.c` | `horloge_scenario_avancer` : horloge de scénario de C et D |
| `node_a_edge/routage.c` | Table de routage local ou distant |
| `node_a_edge/main.c` | Options `--role all\|a\|c\|d`, `--noeuds`, `--sonde` |
| `tests/banc_reseau.c` | Banc de latence en fonction du débit |
| `scripts/run_distrib.sh`, `tools/m7_rapport.py` | Campagne et rapport (`results/m7.md`) |

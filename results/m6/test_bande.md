### Correspondance risque -> priorite (common/bandes.h)

| Risque | Ordre fixe | Ordre guidé |
|---|---|---|
| 0.84 | 40 | 46 |
| 0.74 | 40 | 44 |
| 0.17 | 40 | 33 |
| 0.00 | 40 | 30 |
| 1.00 | 40 | 49 |
| inconnu (repli) | 40 | 40 |

Bornage d'une priorite recue : 99 -> 49, 70 -> 49, -5 -> 30, NaN -> 30 (jamais hors de 30..49).

### Ordre de reveil sur un semaphore (200 essais, coeur 0)

Ordre d'endormissement : TU702, TU703, TU701 (le plus a risque arrive en dernier).

| Bande | Priorités | Ordre attendu | Essais conformes | Autre ordre observé |
|---|---|---|---|---|
| fixe | 40, 40, 40 | TU702, TU703, TU701 | 200 / 200 | — |
| guidée par le risque | 33, 44, 46 | TU701, TU703, TU702 | 200 / 200 | — |

Les deux ordres sont respectes a chaque essai.

#!/usr/bin/env python3
"""
simulateur.py - ordonnancement RM, DM et EDF sur un processeur (chapitres 6 et 7).

Analyse
  - facteur d'utilisation U et borne de Liu et Layland n(2^(1/n) - 1) ;
  - temps de reponse par iteration (priorites fixes), avec gigue J, blocage B et
    auto-suspension S :  R = C + B + S + somme_hp ceil((R + J_j + S_j) / T_j) C_j,
    puis R + J ;
  - EDF : U <= 1 si D = T, sinon test de la demande processeur dbf(L) <= L.

Simulation
  - evenements discrets, temps entiers en microsecondes, preemptive, un processeur ;
  - activations synchrones a t = 0 (instant critique), une tache sporadique est
    simulee a son intervalle minimal (pire cas) ;
  - un job en retard continue (il n'est pas abandonne) : l'effet domino est visible ;
  - les jobs de deadline <= horizon sont comptes ; un job non termine a l'horizon
    alors que sa deadline est passee est une echeance manquee.

Usage
  python tools/simulateur.py test
  python tools/simulateur.py analyse enonce
  python tools/simulateur.py simule cours_ab --politique RM --png rm.png
  python tools/simulateur.py spec noeud_a --u 0.8          (pour build/sched)
  python tools/simulateur.py rapport --reel results/m5/reel --sortie results/m5
"""
from __future__ import annotations

import argparse
import csv
import math
import os
import sys
from dataclasses import dataclass, replace
from functools import reduce

POLITIQUES = ("RM", "DM", "EDF")


# ---------------------------------------------------------------------------
# Taches et jeux de taches
# ---------------------------------------------------------------------------

@dataclass(frozen=True)
class Tache:
    nom: str
    C: float            # ms, pire temps d'execution
    T: float            # ms, periode ou intervalle minimal
    D: float            # ms, echeance relative
    J: float = 0.0      # ms, gigue d'activation
    B: float = 0.0      # ms, blocage par une tache moins prioritaire
    S: float = 0.0      # ms, auto-suspension (attente bornee)


def jeu(spec: list[tuple]) -> list[Tache]:
    return [Tache(n, c, t, d if d is not None else t) for n, c, t, d in spec]


JEUX = {
    # Exemple de l'enonce : U = 0,65, R = 5, 15, 40 ms
    "enonce": jeu([("t1", 5, 20, None), ("t2", 10, 50, None), ("t3", 20, 100, None)]),
    # Exemple du cours : ordonnancable par EDF (U = 0,97), pas par RM
    "cours_ab": jeu([("A", 2, 5, None), ("B", 4, 7, None)]),
    # Meme cas avec C x 0,95 (U = 0,92) : marge pour le surcout de la machine virtuelle
    "cours_ab_95": jeu([("A", 1.9, 5, None), ("B", 3.8, 7, None)]),
    # Noeud A (C estimes du M3) : T5 a D = 50 ms << Tmin = 200 ms
    "noeud_a": jeu([("T0", 1, 20, 20), ("T5", 2, 200, 50), ("T1", 5, 100, 100),
                    ("T4", 3, 100, 100), ("T9", 5, 1000, 1000)]),
}
# Noeud A, C x 4 : U = 0,58, sous la borne de Liu et Layland, et pourtant RM echoue
JEUX["noeud_a_x4"] = [replace(t, C=t.C * 4) for t in JEUX["noeud_a"]]

# Programme airport sur un coeur, dans l'ordre des priorites du code (DM, main.c).
# C = budgets estimes du M3 ; gigue de reveil J = 4 ms (E0) ; B = 0,1 ms (M4) ;
# S : attente bornee d'une porte par T4 (60 ms). T8 est traitee a part (segments).
AIRPORT = [
    Tache("C-ia-recep", 0.1, 100, 100, J=4, B=0.1),
    Tache("T0", 1, 20, 20, J=4, B=0.1),
    Tache("T5", 2, 200, 50, J=4, B=0.1),
    Tache("T1", 5, 100, 100, J=4, B=0.1),
    Tache("T4", 3, 100, 100, J=4, B=0.1, S=60),
    Tache("T8", 2, 100, 250, J=4, B=0.1),
    Tache("T6", 10, 100, 300, J=4, B=0.1),
    Tache("T2", 20, 500, 500, J=4, B=0.1),
    Tache("T7", 2, 100, 500, J=4, B=0.1),
    Tache("T9", 5, 1000, 1000, J=4),
]
T8_GARDE_MS = 30         # le dernier segment de T8 dispose de D - 30 ms ... D (decision.c)


def utilisation(taches) -> float:
    return sum(t.C / t.T for t in taches)


def borne_ll(n: int) -> float:
    return n * (2 ** (1 / n) - 1)


def mettre_a_echelle(taches, facteur: float):
    return [replace(t, C=t.C * facteur) for t in taches]


def a_charge(taches, u: float):
    return mettre_a_echelle(taches, u / utilisation(taches))


def ordre(taches, politique: str):
    """Ordre de priorite decroissant (RM : periode, DM : echeance ; egalite : rang)."""
    cle = {"RM": lambda it: (it[1].T, it[0]), "DM": lambda it: (it[1].D, it[0])}[politique]
    return [t for _, t in sorted(enumerate(taches), key=cle)]


# ---------------------------------------------------------------------------
# Analyse
# ---------------------------------------------------------------------------

def temps_reponse(taches_ordonnees, limite: float | None = None):
    """RTA pour des priorites fixes : liste de (R, iterations). R = inf si divergence
    (R depasse 20 fois la plus grande periode : surcharge)."""
    if limite is None:
        limite = 20 * max(t.T for t in taches_ordonnees)
    resultats = []
    for i, t in enumerate(taches_ordonnees):
        hp = taches_ordonnees[:i]
        r = t.C + t.B + t.S + sum(h.C for h in hp)
        iterations = [r]
        while True:
            nouveau = t.C + t.B + t.S + sum(math.ceil((r + h.J + h.S) / h.T - 1e-9) * h.C for h in hp)
            if abs(nouveau - r) < 1e-9:
                break
            r = nouveau
            iterations.append(r)
            if r > limite:
                r = math.inf
                break
        resultats.append((r + t.J if r != math.inf else r, iterations))
    return resultats


def hyperperiode(taches) -> int:
    """PPCM des periodes, en microsecondes."""
    return reduce(lambda a, b: a * b // math.gcd(a, b), (round(t.T * 1000) for t in taches))


def dbf(taches, L: float) -> float:
    return sum(max(0, math.floor((L - t.D) / t.T) + 1) * t.C for t in taches if L >= t.D)


def test_edf(taches):
    """(ordonnancable, explication). Test exact pour des taches synchrones sans gigue."""
    u = utilisation(taches)
    if u > 1 + 1e-12:
        return False, f"U = {fmt(u, 3)} > 1"
    if all(abs(t.D - t.T) < 1e-9 for t in taches):
        return True, f"D = T et U = {fmt(u, 3)} ≤ 1"
    h = hyperperiode(taches) / 1000
    borne = h + max(t.D for t in taches)
    if u < 1:
        la = max(max(t.D for t in taches), sum((t.T - t.D) * t.C / t.T for t in taches) / (1 - u))
        borne = min(borne, la)
    points = sorted({k * t.T + t.D for t in taches for k in range(int(borne // t.T) + 1)
                     if k * t.T + t.D <= borne})
    for L in points:
        if dbf(taches, L) > L + 1e-9:
            return False, f"dbf({fmt(L, 3)}) = {fmt(dbf(taches, L), 3)} > {fmt(L, 3)}"
    return True, f"dbf(L) ≤ L pour les {len(points)} échéances jusqu'à L = {fmt(borne, 3)} ms"


# ---------------------------------------------------------------------------
# Simulation
# ---------------------------------------------------------------------------

@dataclass
class Job:
    tache: int
    k: int
    liberation: int     # us
    echeance: int       # us
    reste: int          # us
    debut: int | None = None
    fin: int | None = None


def simuler(taches, politique: str, horizon_ms: float | None = None):
    """Renvoie (jobs, segments). segments : (indice de tache, debut_us, fin_us)."""
    n = len(taches)
    C = [round(t.C * 1000) for t in taches]
    T = [round(t.T * 1000) for t in taches]
    D = [round(t.D * 1000) for t in taches]
    horizon = round(horizon_ms * 1000) if horizon_ms else hyperperiode(taches)
    if politique == "EDF":
        cle_fixe = None
    else:
        rang = {id(t): r for r, t in enumerate(ordre(taches, politique))}
        cle_fixe = [rang[id(t)] for t in taches]

    prochaine = [0] * n                     # prochaine activation de chaque tache
    compteur = [0] * n
    attente: list[list[Job]] = [[] for _ in range(n)]   # jobs en attente, FIFO par tache
    jobs: list[Job] = []
    segments: list[list[int]] = []
    t = 0
    while t < horizon:
        for i in range(n):                  # activations a l'instant t
            while prochaine[i] <= t and prochaine[i] < horizon:
                j = Job(i, compteur[i], prochaine[i], prochaine[i] + D[i], C[i])
                attente[i].append(j)
                jobs.append(j)
                compteur[i] += 1
                prochaine[i] += T[i]
        candidats = [attente[i][0] for i in range(n) if attente[i]]
        suivante = min((p for p in prochaine if p < horizon), default=horizon)
        if not candidats:
            t = suivante
            continue
        if cle_fixe is None:
            job = min(candidats, key=lambda j: (j.echeance, j.tache))
        else:
            job = min(candidats, key=lambda j: cle_fixe[j.tache])
        # un job non termine a l'horizon et dont la deadline y est passee est manque
        fin = min(t + job.reste, suivante)
        if job.debut is None:
            job.debut = t
        if segments and segments[-1][0] == job.tache and segments[-1][2] == t:
            segments[-1][2] = fin
        else:
            segments.append([job.tache, t, fin])
        job.reste -= fin - t
        t = fin
        if job.reste == 0:
            job.fin = t
            attente[job.tache].pop(0)
    return jobs, segments, horizon


def statistiques(taches, jobs, horizon):
    """Par tache : activations comptees, R max (ms), echeances manquees."""
    stats = []
    for i, t in enumerate(taches):
        compte = [j for j in jobs if j.tache == i and j.echeance <= horizon]
        manquees = [j for j in compte if j.fin is None or j.fin > j.echeance]
        rs = [(j.fin - j.liberation) / 1000 for j in compte if j.fin is not None]
        stats.append({"tache": t.nom, "activations": len(compte), "manquees": len(manquees),
                      "R_max": max(rs) if rs else math.inf,
                      "non_termines": sum(1 for j in compte if j.fin is None)})
    return stats


# ---------------------------------------------------------------------------
# Execution reelle (build/sched) : lecture des CSV
# ---------------------------------------------------------------------------

def lire_jobs_reels(chemin):
    with open(chemin, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def stats_reelles(lignes, noms):
    stats = []
    for nom in noms:
        ls = [l for l in lignes if l["tache"] == nom]
        rs = [float(l["R_ms"]) for l in ls if l["R_ms"] != ""]
        stats.append({"tache": nom, "activations": len(ls),
                      "manquees": sum(int(l["manquee"]) for l in ls),
                      "R_max": max(rs) if rs else math.inf,
                      "non_termines": sum(1 for l in ls if l["R_ms"] == "")})
    return stats


def plus_long_trou(segments, horizon_ms):
    """Plus long intervalle sans aucune tache en execution, dans [0, horizon] (ms)."""
    fin, trou = 0, 0
    for _, a, b in sorted(segments, key=lambda s: s[1]):
        if a > horizon_ms * 1000:
            break
        trou = max(trou, a - fin)
        fin = max(fin, b)
    return trou / 1000


def lire_segments_reels(chemin, noms):
    segs = []
    with open(chemin, newline="", encoding="utf-8") as f:
        for l in csv.DictReader(f):
            segs.append([noms.index(l["tache"]), round(float(l["debut_ms"]) * 1000),
                         round(float(l["fin_ms"]) * 1000)])
    return segs


# ---------------------------------------------------------------------------
# Chronogrammes et courbes (matplotlib)
# ---------------------------------------------------------------------------

SERIES = ["#257de0", "#f47230", "#00b894", "#f2a600", "#ee7fac", "#008a17", "#6a4ce2", "#ec4647"]
CRITIQUE = "#dc3c3d"
ENCRE, ENCRE_2, GRILLE = "#191919", "#666666", "#e6e6e6"


def _plt():
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.rcParams.update({"font.size": 9, "axes.edgecolor": ENCRE_2, "axes.labelcolor": ENCRE,
                         "xtick.color": ENCRE_2, "ytick.color": ENCRE, "axes.titleweight": "bold"})
    return plt


def _chronogramme(ax, taches, segments, jobs_info, fenetre_ms, titre):
    """jobs_info : liste (indice, liberation_ms, echeance_ms, manquee)."""
    n = len(taches)
    for i in range(n):
        y = n - 1 - i
        for s in segments:
            if s[0] != i:
                continue
            a, b = s[1] / 1000, s[2] / 1000
            if b <= 0 or a >= fenetre_ms:
                continue
            ax.broken_barh([(a, min(b, fenetre_ms) - a)], (y - 0.3, 0.6), facecolors=SERIES[i % 8],
                           edgecolor="white", linewidth=0.6)
        for (k, lib, ech, manquee) in jobs_info:
            if k != i:
                continue
            if lib < fenetre_ms:
                ax.annotate("", xy=(lib, y + 0.42), xytext=(lib, y - 0.42),
                            arrowprops=dict(arrowstyle="-|>", color=ENCRE_2, lw=0.8, mutation_scale=7))
            if ech <= fenetre_ms:
                ax.plot([ech, ech], [y - 0.42, y + 0.42], color=CRITIQUE if manquee else ENCRE_2,
                        lw=1.6 if manquee else 0.8, ls="-" if manquee else ":")
                if manquee:
                    ax.text(ech, y + 0.47, "× manquée", color=CRITIQUE, ha="center", va="bottom",
                            fontsize=7.5, fontweight="bold")
    ax.set_yticks(range(n))
    ax.set_yticklabels([t.nom for t in reversed(taches)])
    ax.set_ylim(-0.7, n - 0.1)
    ax.set_xlim(0, fenetre_ms)
    ax.set_xlabel("temps (ms) ; flèche : activation ; pointillé : échéance")
    ax.grid(axis="x", color=GRILLE, lw=0.6)
    ax.set_axisbelow(True)
    for cote in ("top", "right"):
        ax.spines[cote].set_visible(False)
    ax.set_title(titre, loc="left", fontsize=9.5)


def chronogrammes(panneaux, fichier, largeur=10):
    """panneaux : liste (taches, segments, jobs_info, fenetre_ms, titre)."""
    plt = _plt()
    hauteurs = [0.55 * len(p[0]) + 0.9 for p in panneaux]
    fig, axes = plt.subplots(len(panneaux), 1, figsize=(largeur, sum(hauteurs)),
                             gridspec_kw={"height_ratios": hauteurs}, squeeze=False)
    for ax, p in zip(axes[:, 0], panneaux):
        _chronogramme(ax, *p)
    fig.tight_layout()
    fig.savefig(fichier, dpi=150)
    plt.close(fig)


def infos_sim(jobs, horizon):
    return [(j.tache, j.liberation / 1000, j.echeance / 1000,
             j.echeance <= horizon and (j.fin is None or j.fin > j.echeance)) for j in jobs]


def infos_reelles(lignes, noms):
    return [(noms.index(l["tache"]), float(l["liberation_ms"]), float(l["echeance_ms"]),
             l["manquee"] == "1") for l in lignes]


def courbes_charge(resultats, fichier):
    """resultats[source][politique] = liste (U, taux de jobs manques en %)."""
    plt = _plt()
    sources = list(resultats)
    fig, axes = plt.subplots(1, len(sources), figsize=(5 * len(sources), 3.6), sharey=True, squeeze=False)
    from matplotlib.ticker import FuncFormatter
    virgule = FuncFormatter(lambda v, _: f"{v:g}".replace(".", ","))
    for ax, source in zip(axes[0], sources):
        etiquettes = []
        for i, pol in enumerate(POLITIQUES):
            pts = resultats[source].get(pol)
            if not pts:
                continue
            xs, ys = zip(*pts)
            ax.plot(xs, ys, color=SERIES[i], lw=2, marker="o", ms=4, label=pol)
            etiquettes.append([ys[-1], pol, xs[-1]])
        etiquettes.sort()                       # ecarter les etiquettes trop proches
        for k in range(1, len(etiquettes)):
            etiquettes[k][0] = max(etiquettes[k][0], etiquettes[k - 1][0] + 5)
        for y, pol, x in etiquettes:
            ax.text(x + 0.015, y, pol, color=ENCRE, va="center", fontsize=8.5)
        ax.xaxis.set_major_formatter(virgule)
        ax.axvline(1.0, color=ENCRE_2, lw=0.8, ls=":")
        ax.text(1.0, ax.get_ylim()[1] if ax.get_ylim()[1] > 0 else 1, " U = 1", color=ENCRE_2,
                va="top", fontsize=8)
        ax.set_title(source, loc="left", fontsize=9.5)
        ax.set_xlabel("facteur d'utilisation U")
        ax.grid(color=GRILLE, lw=0.6)
        ax.set_axisbelow(True)
        for cote in ("top", "right"):
            ax.spines[cote].set_visible(False)
    axes[0][0].set_ylabel("jobs ayant manqué leur échéance (%)")
    axes[0][-1].legend(frameon=False, loc="upper left")
    fig.tight_layout()
    fig.savefig(fichier, dpi=150)
    plt.close(fig)


# ---------------------------------------------------------------------------
# Sorties texte
# ---------------------------------------------------------------------------

def fmt(x, n=1):
    if x == math.inf:
        return "∞"
    s = f"{x:.{n}f}".rstrip("0").rstrip(".") if n else f"{x:.0f}"
    return s.replace(".", ",")


def tableau(entetes, lignes):
    out = ["| " + " | ".join(entetes) + " |", "|" + "|".join("---" for _ in entetes) + "|"]
    out += ["| " + " | ".join(str(c) for c in l) + " |" for l in lignes]
    return "\n".join(out)


def texte_analyse(taches, politiques=("RM", "DM")):
    n = len(taches)
    u = utilisation(taches)
    lignes = [f"U = {' + '.join(f'{fmt(t.C, 3)}/{fmt(t.T)}' for t in taches)} = **{fmt(u, 3)}** ; "
              f"borne de Liu et Layland pour {n} tâches : {fmt(borne_ll(n), 3)}."]
    for pol in politiques:
        o = ordre(taches, pol)
        rta = temps_reponse(o)
        lignes.append("")
        lignes.append(f"**{pol}** (priorités : {' > '.join(t.nom for t in o)})")
        lignes.append("")
        lignes.append(tableau(["Tâche", "C", "T", "D", "Itérations de R", "R", "R ≤ D"],
                              [[t.nom, fmt(t.C, 3), fmt(t.T), fmt(t.D),
                                " → ".join(fmt(x, 2) for x in it[:8]) + (" …" if len(it) > 8 else ""),
                                f"**{fmt(r, 2)}**", "oui" if r <= t.D + 1e-9 else "**NON**"]
                               for t, (r, it) in zip(o, rta)]))
    ok, pourquoi = test_edf(taches)
    lignes.append("")
    lignes.append(f"**EDF** : {'ordonnançable' if ok else '**non ordonnançable**'} ({pourquoi}).")
    return "\n".join(lignes)


# ---------------------------------------------------------------------------
# Commandes
# ---------------------------------------------------------------------------

def cmd_test(_):
    e = JEUX["enonce"]
    r = [round(x) for x, _ in temps_reponse(ordre(e, "RM"))]
    assert r == [5, 15, 40], r
    st = statistiques(e, *_sans_segments(simuler(e, "RM")))
    assert [s["R_max"] for s in st] == [5, 15, 40], st
    assert abs(utilisation(e) - 0.65) < 1e-12
    ab = JEUX["cours_ab"]
    assert temps_reponse(ordre(ab, "RM"))[1][0] > 7
    assert sum(s["manquees"] for s in statistiques(ab, *_sans_segments(simuler(ab, "RM")))) > 0
    assert sum(s["manquees"] for s in statistiques(ab, *_sans_segments(simuler(ab, "EDF")))) == 0
    assert test_edf(ab)[0] and not test_edf(mettre_a_echelle(ab, 1.1))[0]
    a4 = mettre_a_echelle(JEUX["noeud_a"], 4)
    r_rm = dict(zip([t.nom for t in ordre(a4, "RM")], [x for x, _ in temps_reponse(ordre(a4, "RM"))]))
    r_dm = dict(zip([t.nom for t in ordre(a4, "DM")], [x for x, _ in temps_reponse(ordre(a4, "DM"))]))
    assert r_rm["T5"] > 50 and r_dm["T5"] <= 50, (r_rm, r_dm)
    s_rm = statistiques(a4, *_sans_segments(simuler(a4, "RM")))
    assert [s["R_max"] for s in s_rm if s["tache"] == "T5"][0] == r_rm["T5"]
    print("simulateur : tous les tests passent (R = 5, 15, 40 ; A/B : RM echoue, EDF passe ;"
          f" noeud A x4 : T5 R = {fmt(r_rm['T5'])} ms en RM, {fmt(r_dm['T5'])} ms en DM)")


def _sans_segments(res):
    jobs, _, horizon = res
    return jobs, horizon


def cmd_analyse(a):
    taches = JEUX[a.jeu]
    if a.u:
        taches = a_charge(taches, a.u)
    elif a.facteur != 1:
        taches = mettre_a_echelle(taches, a.facteur)
    print(texte_analyse(taches))


def cmd_simule(a):
    taches = JEUX[a.jeu]
    if a.u:
        taches = a_charge(taches, a.u)
    elif a.facteur != 1:
        taches = mettre_a_echelle(taches, a.facteur)
    jobs, segs, horizon = simuler(taches, a.politique, a.horizon)
    for s in statistiques(taches, jobs, horizon):
        print(f"{s['tache']:>4} : {s['activations']:4d} jobs, R max {fmt(s['R_max'], 3):>8} ms, "
              f"{s['manquees']} echeance(s) manquee(s)")
    if a.png:
        chronogrammes([(taches, segs, infos_sim(jobs, horizon), a.fenetre or horizon / 1000,
                        f"{a.jeu} - {a.politique} (simulation)")], a.png)


def cmd_spec(a):
    taches = JEUX[a.jeu]
    if a.u:
        taches = a_charge(taches, a.u)
    elif a.facteur != 1:
        taches = mettre_a_echelle(taches, a.facteur)
    print(",".join(f"{t.nom}:{t.C:.4f}:{t.T:g}:{t.D:g}" for t in taches))


CHARGES = [0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2]
HORIZON_CHARGE_MS = 2000


def cmd_rapport(a):
    os.makedirs(a.sortie, exist_ok=True)
    reel = a.reel if a.reel and os.path.isdir(a.reel) else None
    md = ["# Mesures du M5 : RM, DM et EDF", "",
          "Produit par `tools/simulateur.py rapport` (`make m5`). Simulation : un processeur, "
          "activations synchrones (instant critique), temps en microsecondes. Exécution réelle : "
          "`build/sched`, threads épinglés sur le CPU 0, SCHED_FIFO ; EDF réel par changement "
          "dynamique des priorités SCHED_FIFO (voir le rapport).", ""]

    def charger(jeu_nom, politique, suffixe=""):
        if not reel:
            return None
        base = os.path.join(reel, f"{jeu_nom}{suffixe}_{politique.lower()}")
        if not os.path.exists(base + "_jobs.csv"):
            return None
        lignes = lire_jobs_reels(base + "_jobs.csv")
        segs = lire_segments_reels(base + "_segments.csv", [t.nom for t in jeu_taches[jeu_nom]]) \
            if os.path.exists(base + "_segments.csv") else []
        return lignes, segs

    jeu_taches = JEUX

    def section(titre, jeu_nom, politiques, duree, fenetre, png, texte):
        taches = jeu_taches[jeu_nom]
        md.extend([f"## {titre}", "", texte, "", texte_analyse(taches), "",
                   f"Simulation et exécution réelle sur la même durée : {fmt(duree)} ms.", ""])
        lignes_tab, panneaux = [], []
        for pol in politiques:
            jobs, segs, horizon = simuler(taches, pol, duree)
            st = statistiques(taches, jobs, horizon)
            r_ana = dict(zip([t.nom for t in ordre(taches, pol)],
                             [x for x, _ in temps_reponse(ordre(taches, pol))])) if pol != "EDF" else {}
            mesure = charger(jeu_nom, pol)
            st_r = stats_reelles(mesure[0], [t.nom for t in taches]) if mesure else None
            for k, s in enumerate(st):
                lignes_tab.append([pol, s["tache"], fmt(r_ana[s["tache"]], 2) if r_ana else "—",
                                   fmt(s["R_max"], 2), s["manquees"],
                                   fmt(st_r[k]["R_max"], 3) if st_r else "—",
                                   st_r[k]["manquees"] if st_r else "—",
                                   s["activations"]])
            panneaux.append((taches, segs, infos_sim(jobs, horizon), fenetre, f"{pol} — simulation"))
            if mesure and mesure[1]:
                panneaux.append((taches, mesure[1], infos_reelles(mesure[0], [t.nom for t in taches]),
                                 fenetre, f"{pol} — exécution réelle (CPU 0, SCHED_FIFO)"))
        md.append(tableau(["Politique", "Tâche", "R analyse (ms)", "R max simulé (ms)",
                           "Manquées (sim.)", "R max réel (ms)", "Manquées (réel)", "Jobs"],
                          lignes_tab))
        chronogrammes(panneaux, os.path.join(a.sortie, png))
        md.extend(["", f"![{titre}]({png})", ""])

    section("1. Exemple de l'énoncé", "enonce", ("RM", "DM", "EDF"), 1000, 100, "chrono_enonce.png",
            "t1 (C 5, T 20), t2 (10, 50), t3 (20, 100), D = T. RM et DM donnent le même ordre.")
    section("2. Cas du cours : A (C 2, T 5), B (C 4, T 7)", "cours_ab", ("RM", "EDF"), 700, 35,
            "chrono_cours_ab.png",
            "U = 2/5 + 4/7 = 0,971 : au-dessus de la borne RM pour 2 tâches (0,828), sous 1.")
    section("2 bis. Même cas avec C × 0,95", "cours_ab_95", ("RM", "EDF"), 700, 35,
            "chrono_cours_ab_95.png",
            "A (1,9 ; 5), B (3,8 ; 7) : U = 0,923. Toujours au-dessus de la borne RM, mais avec "
            "7,7 % de marge pour le surcoût de la machine virtuelle.")
    section("3. Nœud A, C multipliés par 4", "noeud_a_x4", ("RM", "DM"), 2000, 200, "chrono_noeud_a.png",
            "C du nœud A × 4 : U = 0,58, sous la borne de Liu et Layland (0,743). Mais la borne "
            "suppose D = T ; T5 a D = 50 ms pour un intervalle minimal de 200 ms.")

    # 4. Montee en charge
    resultats = {"Simulation": {}, "Exécution réelle (CPU 0)": {}}
    lignes_tab = []
    base = JEUX["noeud_a"]
    for pol in POLITIQUES:
        for u in CHARGES:
            taches = a_charge(base, u)
            jobs, _, horizon = simuler(taches, pol, HORIZON_CHARGE_MS)
            st = statistiques(taches, jobs, horizon)
            total = sum(s["activations"] for s in st)
            manq = sum(s["manquees"] for s in st)
            touchees = ", ".join(s["tache"] for s in st if s["manquees"]) or "—"
            resultats["Simulation"].setdefault(pol, []).append((u, 100 * manq / total))
            cel_r = ["—", "—", "—"]
            if reel:
                f = os.path.join(reel, f"charge_{pol.lower()}_{int(round(u * 100))}_jobs.csv")
                if os.path.exists(f):
                    st_r = stats_reelles(lire_jobs_reels(f), [t.nom for t in taches])
                    tot_r = sum(s["activations"] for s in st_r)
                    man_r = sum(s["manquees"] for s in st_r)
                    resultats["Exécution réelle (CPU 0)"].setdefault(pol, []).append(
                        (u, 100 * man_r / tot_r if tot_r else 0))
                    fs = f.replace("_jobs.csv", "_segments.csv")
                    trou = plus_long_trou(lire_segments_reels(fs, [t.nom for t in taches]),
                                          HORIZON_CHARGE_MS) if os.path.exists(fs) and u >= 1 else None
                    cel_r = [f"{man_r} / {tot_r}",
                             ", ".join(s["tache"] for s in st_r if s["manquees"]) or "—",
                             fmt(trou, 1) if trou is not None else "—"]
            lignes_tab.append([pol, fmt(u, 1), f"{manq} / {total}", touchees] + cel_r)
    if not resultats["Exécution réelle (CPU 0)"]:
        del resultats["Exécution réelle (CPU 0)"]
    courbes_charge(resultats, os.path.join(a.sortie, "charge.png"))
    md.extend(["## 4. Montée en charge", "",
               f"Tâches du nœud A, tous les C multipliés par le même facteur pour atteindre U ; "
               f"{HORIZON_CHARGE_MS} ms simulées ou exécutées (deux hyperpériodes), "
               "jobs comptés si leur échéance tombe dans la fenêtre.", "",
               tableau(["Politique", "U", "Manquées (sim.)", "Tâches touchées (sim.)",
                        "Manquées (réel)", "Tâches touchées (réel)",
                        "Plus long arrêt du CPU 0 (réel, ms)"], lignes_tab),
               "", "![Montée en charge](charge.png)", ""])

    # 5. Programme airport sur un coeur
    md.extend(["## 5. Programme airport sur un cœur (priorités du code)", "",
               "C = budgets estimés du M3 ; gigue J = 4 ms ; blocage B = 0,1 ms ; T4 peut "
               "attendre une porte 60 ms (auto-suspension, comptée comme gigue pour les tâches "
               "moins prioritaires). T8 est analysée par segments (voir le rapport).", ""])
    rta = temps_reponse(AIRPORT)
    md.append(f"U = {fmt(utilisation(AIRPORT), 3)}.")
    md.append("")
    md.append(tableau(["Tâche", "C", "T ou Tmin", "D", "J", "S", "R analyse", "R ≤ D"],
                      [[t.nom, fmt(t.C, 2), fmt(t.T), fmt(t.D), fmt(t.J), fmt(t.S), f"**{fmt(r, 2)}**",
                        "oui" if r <= t.D else "**NON**"] for t, (r, _) in zip(AIRPORT, rta)]))
    hp8 = AIRPORT[:5]
    r_garde = temps_reponse(hp8 + [Tache("T8 (dernier segment)", 2, 100, T8_GARDE_MS, B=0.1)])[-1][0]
    md.extend(["", f"Dernier segment de T8 (après la dernière attente, bornée à D − {T8_GARDE_MS} ms) : "
                   f"R = {fmt(r_garde, 2)} ms ≤ {T8_GARDE_MS} ms : "
                   f"{'tenu' if r_garde <= T8_GARDE_MS else 'NON tenu'}.", ""])
    with open(os.path.join(a.sortie, "m5.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(md) + "\n")
    print(f"rapport : {os.path.join(a.sortie, 'm5.md')}" + ("" if reel else " (sans mesures reelles)"))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = p.add_subparsers(dest="cmd", required=True)
    sp.add_parser("test").set_defaults(fn=cmd_test)
    for nom, fn in (("analyse", cmd_analyse), ("simule", cmd_simule), ("spec", cmd_spec)):
        q = sp.add_parser(nom)
        q.add_argument("jeu", choices=sorted(JEUX))
        q.add_argument("--facteur", type=float, default=1.0)
        q.add_argument("--u", type=float, help="mettre les C a l'echelle pour atteindre U")
        if nom == "simule":
            q.add_argument("--politique", choices=POLITIQUES, default="RM")
            q.add_argument("--horizon", type=float, help="ms (defaut : hyperperiode)")
            q.add_argument("--png")
            q.add_argument("--fenetre", type=float, help="ms affichees sur le chronogramme")
        q.set_defaults(fn=fn)
    q = sp.add_parser("rapport")
    q.add_argument("--reel", help="dossier des CSV de build/sched")
    q.add_argument("--sortie", default="results/m5")
    q.set_defaults(fn=cmd_rapport)
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Figure d'architecture du rapport : rapport/figures/architecture.png.

Les quatre noeuds, leurs taches avec leur priorite SCHED_FIFO, les ressources protegees et
les messages qui circulent. Noeuds C/POSIX en bleu, Python en orange.

Usage : python tools/figure_architecture.py [--sortie rapport/figures/architecture.png]
"""
from __future__ import annotations

import argparse
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch  # noqa: E402

BLEU, ORANGE = "#257de0", "#f47230"
ENCRE, ENCRE_DOUCE, FOND = "#1f2328", "#59636e", "#ffffff"
FOND_C, FOND_PY, FOND_SIM = "#eaf2fc", "#fdeee6", "#f3f4f6"


def boite(ax, x, y, l, h, titre, lignes, couleur, fond, colonnes=(0, 0, 0, 0)):
    """lignes : textes, ou tuples places aux decalages de colonnes (valeurs alignees)."""
    ax.add_patch(FancyBboxPatch((x, y), l, h, boxstyle="round,pad=0,rounding_size=1.2",
                                linewidth=1.6, edgecolor=couleur, facecolor=fond))
    ax.text(x + 1.6, y + h - 2.0, titre, fontsize=11.5, fontweight="bold", color=ENCRE, va="top")
    for i, ligne in enumerate(lignes):
        yy = y + h - 6.4 - i * 3.3
        morceaux = ligne if isinstance(ligne, tuple) else (ligne,)
        for dx, m in zip(colonnes, morceaux):
            ax.text(x + 1.6 + dx, yy, m, fontsize=9, color=ENCRE, va="top")


def fleche(ax, a, b, double=False, courbe=0.0):
    ax.add_patch(FancyArrowPatch(a, b, arrowstyle="<|-|>" if double else "-|>", mutation_scale=13,
                                 linewidth=1.3, color=ENCRE_DOUCE, shrinkA=1, shrinkB=1,
                                 connectionstyle=f"arc3,rad={courbe}"))


def note(ax, x, y, texte, ha="center"):
    ax.text(x, y, texte, fontsize=8.6, color=ENCRE_DOUCE, ha=ha, va="center", linespacing=1.35)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--sortie", default="rapport/figures/architecture.png")
    a = ap.parse_args()

    fig, ax = plt.subplots(figsize=(14, 8.6), dpi=150)
    ax.set_xlim(0, 145)
    ax.set_ylim(0, 90)
    ax.axis("off")
    fig.patch.set_facecolor(FOND)

    boite(ax, 2, 62, 27, 20, "Injecteur", ["sim/injecteur.py", "rejoue un scénario JSON",
                                            "accéléré : 1 min = 1 s"], ENCRE_DOUCE, FOND_SIM)
    boite(ax, 112, 64, 32, 20, "Cloud simulé · Python", ["T10 : données, entraînement",
                                                        "hors ligne, sans deadline",
                                                        "produit cloud/model.joblib"], ORANGE, FOND_PY)
    boite(ax, 37, 47, 48, 37, "A · Vols et portes · C", [
        ("T0", "acquisition", "prio 85", "D 20 ms"),
        ("T5", "alerte porte HS", "prio 80", "D 50 ms"),
        ("T1", "surveillance des vols", "prio 75", "D 100 ms"),
        ("T4", "allocation (×3)", "prio 74", "D 100 ms"),
        ("T9", "vidage du journal", "prio 10", "D 1 s"),
        "",
        "Moniteur des portes : mutex à héritage",
        "de priorité + sémaphore des portes libres"], BLEU, FOND_C, colonnes=(0, 4.5, 26, 35))
    boite(ax, 92, 28, 26, 28, "C · Décision · C", [
        ("T8", "décision"), ("", "prio 70, D 250 ms"), "",
        "attend l'IA 200 ms au plus", "(sem_clockwait),", "puis règle de repli"],
        BLEU, FOND_C, colonnes=(0, 4.5))
    boite(ax, 122, 28, 22, 28, "B · IA · Python", [
        ("T3", "risque de"), ("", "correspondance"), ("", "manquée"), "",
        "forêt aléatoire", "TCP 5001"], ORANGE, FOND_PY, colonnes=(0, 4.5))
    boite(ax, 37, 4, 54, 30, "D · Passagers · C", [
        ("T2", "files de sécurité", "prio 55", "D 500 ms"),
        ("T6", "chemin du groupe (×4)", "bande IA", "D 300 ms"),
        ("T7", "notification", "bande IA", "D 500 ms"),
        "",
        "Bande IA : priorité 30 + 19 × risque (30 à 49)",
        "Sémaphore compté : 5 bus, réveil par priorité"], BLEU, FOND_C, colonnes=(0, 4.5, 28, 40))

    fleche(ax, (29, 72), (37, 72))
    note(ax, 33, 75, "TCP 5000")
    note(ax, 15.5, 55.5, "FLIGHT_DELAY, GATE_DOWN,\nGATE_RELEASE, QUEUE_LEVEL")
    fleche(ax, (85, 52), (92, 52), double=True)
    note(ax, 98.5, 61.5, "EVENT, GATE_ACK →\n← GATE_REQ")
    fleche(ax, (118, 42), (122, 42), double=True)
    note(ax, 120, 23.5, "PREDICT_REQ →\n← RISK")
    fleche(ax, (133, 64), (133, 56))
    note(ax, 137.5, 60, "modèle")
    fleche(ax, (58, 47), (58, 34))
    note(ax, 51, 40.5, "QUEUE_LEVEL")
    fleche(ax, (102, 28), (91, 19), double=True, courbe=-0.25)
    note(ax, 95, 11, "← GROUP_REQ (bande IA)\nEVENT (file) →", ha="left")

    ax.text(71, 88.5, "A, C et D : un seul programme build/airport, --role all (un processus) ou "
            "--role a|c|d (un processus par nœud, reliés par TCP). Tout sur le cœur 0, SCHED_FIFO.",
            fontsize=9.5, color=ENCRE, ha="center", va="center")
    ax.text(71, 0.5, "Bleu : C/POSIX, chemin critique avec deadlines.   Orange : Python, conseil ou "
            "hors ligne : jamais sur le chemin d'une deadline sans délai maximal.",
            fontsize=9, color=ENCRE_DOUCE, ha="center", va="bottom")

    sortie = Path(a.sortie)
    sortie.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(sortie, bbox_inches="tight", facecolor=FOND)
    print(f"figure_architecture : {sortie}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""M6 : rassemble les passes de scripts/run_m6.sh en un rapport (results/m6.md).

Lit, pour chaque passe, le fichier de mesures ecrit par airport (--mesures) : tableau des
taches, decisions de C, groupes en correspondance de D ; plus le code de sortie et le bilan
du noeud B. Produit :
    - le tableau fixe contre guide sur les trois metriques du plan :
      temps de reponse des vols a haut risque, correspondances tenues, deadlines manquees ;
    - le detail par groupe et par passe ;
    - la bande haute (R max, depassements) pour montrer que l'IA n'y touche pas ;
    - results/m6/chronologie.png : attente du bus et transfert, ordre fixe contre guide.

Usage : python tools/m6_rapport.py [--dossier results/m6] [--sortie results/m6.md]
"""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

RACINE = Path(__file__).resolve().parent.parent

# nom de la passe, scenario, libelle, ordre de la bande, etat de l'IA
PASSES = [
    ("fixe", "trois_vols", "Ordre fixe", "fixe (arrivée)", "normale"),
    ("ia", "trois_vols", "Ordre guidé par l'IA", "guidé par le risque", "normale"),
    ("ia_coupee", "trois_vols", "IA coupée", "guidé, risque inconnu → 40", "muette (aucune réponse)"),
    ("ia_lente", "trois_vols", "IA lente", "guidé, risque inconnu → 40", "+300 ms par inférence"),
    ("fixe_tu701_premier", "trois_vols_tu701_premier", "Contrôle : ordre fixe, TU701 annoncé en premier",
     "fixe (arrivée)", "normale"),
]
HAUTE = ["T0", "T5", "T1", "T4", "T8", "T2"]
BANDE_IA = ["T6", "T7"]
A_RISQUE = ["TU701", "TU703"]

# Palette categorielle du projet (M5) ; texte en encre neutre.
BLEU, ORANGE, VERT = "#257de0", "#f47230", "#00b894"
CRITIQUE = "#dc3c3d"
ENCRE, ENCRE_DOUCE, GRILLE = "#1f2328", "#59636e", "#d8dee4"


def sec(hms: str) -> float | None:
    m = re.fullmatch(r"(\d+):(\d+)(?::(\d+))?", hms.strip())
    if not m:
        return None
    return int(m[1]) * 3600 + int(m[2]) * 60 + int(m[3] or 0)


def hm(s: float) -> str:
    s = int(round(s))
    return f"{s // 3600:02d}:{s // 60 % 60:02d}"


def fmt(x: float, n: int = 1) -> str:
    return f"{x:.{n}f}".replace(".", ",")


def tables(texte: str) -> dict[str, list[dict[str, str]]]:
    """Tableaux Markdown d'un fichier de mesures, ranges sous le titre ### qui les precede."""
    res: dict[str, list[dict[str, str]]] = {}
    titre, entete = None, None
    for ligne in texte.splitlines():
        if ligne.startswith("### "):
            titre, entete = ligne[4:].strip(), None
            continue
        if not ligne.startswith("|") or titre is None:
            entete = None if not ligne.startswith("|") else entete
            continue
        cellules = [c.strip() for c in ligne.strip().strip("|").split("|")]
        if entete is None:
            entete = cellules
            res.setdefault(titre, [])
        elif set(ligne.replace("|", "").strip()) <= {"-"}:
            continue
        else:
            res[titre].append(dict(zip(entete, cellules)))
    return res


def lire_passe(dossier: Path, nom: str) -> dict | None:
    f = dossier / f"{nom}.md"
    if not f.exists():
        return None
    texte = f.read_text(encoding="utf-8")
    t = tables(texte)
    taches = {r["Tâche"].split(" ")[0]: r for r in t.get("Taches", [])}
    tenues = re.search(r"Correspondances tenues : (\d+) / (\d+)", texte)
    code = (dossier / f"{nom}.code").read_text().strip() if (dossier / f"{nom}.code").exists() else "?"
    b = (dossier / f"{nom}_b.txt")
    bilan_b = ""
    if b.exists():
        lignes = [l for l in b.read_text(encoding="utf-8").splitlines() if "prediction" in l]
        bilan_b = lignes[-1].removeprefix("B : ") if lignes else ""
    return {
        "taches": taches,
        "decisions": t.get("Decisions", []),
        "groupes": {r["Vol"]: r for r in t.get("Groupes en correspondance", [])},
        "tenues": (int(tenues[1]), int(tenues[2])) if tenues else (0, 0),
        "code": code,
        "b": bilan_b,
    }


def evenements(scenario: str) -> tuple[dict[str, float], list[float]]:
    sc = json.loads((RACINE / "scenarios" / f"{scenario}.json").read_text(encoding="utf-8"))
    t = {e["payload"]["vol"]: sec(e["t"]) for e in sc["evenements"] if e["type"] == "FLIGHT_DELAY"}
    bus = sorted(sec(h) for h in sc.get("bus_occupes", "").split(",") if h)
    return t, bus


def depassements(p: dict, noms: list[str]) -> int:
    return sum(int(p["taches"][n]["Dépassements"]) for n in noms if n in p["taches"])


def reponse(p: dict, vol: str, t_evt: dict[str, float]) -> str:
    g = p["groupes"].get(vol)
    if not g or sec(g["Notification"]) is None:
        return "—"
    minutes = (sec(g["Notification"]) - t_evt[vol]) / 60
    reel = g["Événement → notification (ms)"]
    reel_s = fmt(float(reel) / 1000, 1) if reel not in ("—", "") else "—"
    issue = "tenue" if g["Correspondance"] == "tenue" else "**manquée**"
    return f"{g['Transport']}, {fmt(minutes, 1)} min ({reel_s} s), {issue}"


def chronologie(passes: dict[str, dict], dossier: Path) -> Path | None:
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        return None
    panneaux = [("fixe", "Ordre fixe : premier arrivé, premier servi"),
                ("ia", "Ordre guidé par le risque (bande IA)")]
    panneaux = [(n, t) for n, t in panneaux if passes.get(n)]
    if not panneaux:
        return None
    t_evt, bus = evenements("trois_vols")
    vols = ["TU701", "TU703", "TU702"]
    fig, axes = plt.subplots(len(panneaux), 1, figsize=(10, 2.3 * len(panneaux) + 0.9), sharex=True)
    axes = [axes] if len(panneaux) == 1 else list(axes)
    x0, x1 = sec("10:14"), sec("12:22")
    for ax, (nom, titre) in zip(axes, panneaux):
        p = passes[nom]
        for y, vol in enumerate(vols):
            g = p["groupes"].get(vol)
            if not g:
                continue
            dem, ob = sec(g["Demande du bus"]), sec(g["Bus obtenu"])
            pret, arr = sec(g["Groupe prêt"]), sec(g["Arrivée porte de départ"])
            ferm, notif = sec(g["Fermeture"]), sec(g["Notification"])
            if dem is not None:
                fin = ob if ob is not None else notif
                ax.barh(y, fin - dem, left=dem, height=0.34, color=BLEU, edgecolor="white", linewidth=2)
            en_bus = g["Transport"].startswith("bus")
            connu = ob if en_bus and ob is not None else notif     # transport connu du groupe
            debut = max(pret, connu) if connu is not None else pret
            ax.barh(y, arr - debut, left=debut, height=0.34, color=ORANGE if en_bus else VERT,
                    edgecolor="white", linewidth=2)
            ax.plot([ferm, ferm], [y - 0.3, y + 0.3], color=ENCRE, linewidth=2)
            tenue = g["Correspondance"] == "tenue"
            if not tenue:
                ax.plot(arr, y, marker="X", markersize=9, color=CRITIQUE, markeredgecolor="white")
            ax.text(max(arr, ferm) + 90, y, f"{g['Passagers']} pass. : {'tenue' if tenue else 'manquée'}",
                    va="center", fontsize=9, color=ENCRE)
        for k, b in enumerate(bus[:2]):
            ax.axvline(b, color=ENCRE_DOUCE, linewidth=1, linestyle=(0, (3, 3)), zorder=0)
            ax.text(b + (-40 if k == 0 else 40), len(vols) - 0.45, "un bus se libère",
                    fontsize=8, color=ENCRE_DOUCE, ha="right" if k == 0 else "left")
        ax.axvline(t_evt["TU701"], color=ENCRE_DOUCE, linewidth=1, zorder=0)
        ax.text(t_evt["TU701"] + 40, len(vols) - 0.45, "3 retards annoncés", fontsize=8,
                color=ENCRE_DOUCE)
        ax.set_yticks(range(len(vols)))
        ax.set_yticklabels([f"{v} ({p['groupes'][v]['Risque'].replace('.', ',')})"
                            if v in p["groupes"] else v for v in vols], fontsize=9, color=ENCRE)
        ax.set_ylim(-0.6, len(vols) - 0.2)
        ax.invert_yaxis()
        ax.set_title(titre, loc="left", fontsize=10, color=ENCRE)
        for cote in ("top", "right", "left"):
            ax.spines[cote].set_visible(False)
        ax.spines["bottom"].set_color(GRILLE)
        ax.tick_params(axis="both", colors=ENCRE_DOUCE, length=0)
        ax.grid(axis="x", color=GRILLE, linewidth=0.6)
        ax.set_axisbelow(True)
    graduations = list(range(int(sec("10:15")), int(x1), 900))
    axes[-1].set_xticks(graduations)
    axes[-1].set_xticklabels([hm(s) for s in graduations])
    axes[-1].set_xlim(x0, x1)
    axes[-1].set_xlabel("Heure de l'aéroport (scénario)", color=ENCRE_DOUCE, fontsize=9)
    from matplotlib.lines import Line2D
    from matplotlib.patches import Patch
    legende = [Patch(color=BLEU, label="Attente d'un bus (sémaphore)"),
               Patch(color=ORANGE, label="Transfert en bus"),
               Patch(color=VERT, label="Transfert à pied"),
               Line2D([0], [0], color=ENCRE, linewidth=2, label="Fermeture de l'embarquement"),
               Line2D([0], [0], marker="X", color="white", markerfacecolor=CRITIQUE, markersize=9,
                      label="Arrivée après la fermeture")]
    fig.legend(handles=legende, loc="upper center", ncol=5, fontsize=8, frameon=False,
               bbox_to_anchor=(0.5, 1.0))
    fig.tight_layout(rect=(0, 0, 1, 0.94))
    sortie = dossier / "chronologie.png"
    fig.savefig(sortie, dpi=150)
    plt.close(fig)
    return sortie


def main() -> int:
    a = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    a.add_argument("--dossier", type=Path, default=RACINE / "results" / "m6")
    a.add_argument("--sortie", type=Path, default=RACINE / "results" / "m6.md")
    args = a.parse_args()

    passes = {nom: lire_passe(args.dossier, nom) for nom, *_ in PASSES}
    l: list[str] = []
    l.append("# M6 — Ordonnancement guidé par l'IA dans une bande de priorités\n")
    sc = json.loads((RACINE / "scenarios" / "trois_vols.json").read_text(encoding="utf-8"))
    l.append(f"Scénario `trois_vols` : {sc['description']}\n")
    l.append("Bandes SCHED_FIFO sur un cœur : haute 50..99 (T0, T5, T1, T4, T8, T2, priorités DM "
             "fixes), IA 30..49 (T6, T7, attente d'un bus), basse 1..29 (T9). Ordre fixe : tous les "
             "groupes à 40. Ordre guidé : 30 + 19 × risque. Risque inconnu (IA coupée ou lente) : 40.\n")

    test = args.dossier / "test_bande.md"
    if test.exists():
        l.append("## 1. Le mécanisme : ordre de réveil sur un sémaphore\n")
        l.append(test.read_text(encoding="utf-8").strip() + "\n")

    l.append("## 2. Ordre fixe contre ordre guidé : les trois métriques\n")
    l.append("Temps de réponse : de l'annonce du retard (10:15) à la notification du groupe, en "
             "minutes de scénario (et en secondes réelles, accélération × 120). Deadlines critiques : "
             "dépassements des tâches de la bande haute (T0, T5, T1, T4, T8, T2).\n")
    l.append("| Exécution | Ordre de la bande IA | IA | TU701 (transport, réponse, correspondance) | "
             "TU703 (transport, réponse, correspondance) | Correspondances tenues | "
             "Deadlines critiques manquées | Deadlines manquées dans la bande IA | Code de sortie |")
    l.append("|---|---|---|---|---|---|---|---|---|")
    for nom, scenario, libelle, ordre, ia in PASSES:
        p = passes[nom]
        if not p:
            l.append(f"| {libelle} | {ordre} | {ia} | non exécutée | | | | | |")
            continue
        t_evt, _ = evenements(scenario)
        s, t = p["tenues"]
        l.append(f"| {libelle} | {ordre} | {ia} | {reponse(p, 'TU701', t_evt)} | "
                 f"{reponse(p, 'TU703', t_evt)} | **{s} / {t}** | {depassements(p, HAUTE)} | "
                 f"{depassements(p, BANDE_IA)} | {p['code']} |")
    l.append("")

    img = chronologie(passes, args.dossier)
    if img:
        l.append("## 3. Chronologie des trois groupes\n")
        l.append(f"![Chronologie, ordre fixe contre ordre guidé]({img.relative_to(args.sortie.parent).as_posix()})\n")

    l.append("## 4. Détail par passe\n")
    for nom, scenario, libelle, ordre, ia in PASSES:
        p = passes[nom]
        if not p:
            continue
        l.append(f"### {libelle}\n")
        l.append("| Vol | Risque (source) | Prioritaire | Bande IA | Transport | Rang bus | Bus obtenu | "
                 "Groupe prêt | Arrivée porte de départ | Fermeture | Correspondance |")
        l.append("|---|---|---|---|---|---|---|---|---|---|---|")
        sources = {d["Vol"]: d for d in p["decisions"]}
        for vol, g in p["groupes"].items():
            d = sources.get(vol, {})
            risque = (f"{g['Risque'].replace('.', ',')} (IA)" if g["Risque"] != "—"
                      else d.get("Source", "?").replace("delai IA depasse", "délai IA dépassé"))
            l.append(f"| {vol} | {risque} | {d.get('Prioritaire', '?')} | "
                     f"{g['Bande IA']} | {g['Transport']} | {g['Rang bus']} | {g['Bus obtenu']} | "
                     f"{g['Groupe prêt']} | {g['Arrivée porte de départ']} | {g['Fermeture']} | "
                     f"{g['Correspondance']} |")
        if p["b"]:
            l.append(f"\nNœud B : {p['b']}")
        l.append("")

    l.append("## 5. Bande haute : l'IA n'y touche pas\n")
    l.append("R max mesuré (ms) et dépassements, par passe. T8 attend l'IA au plus "
             "min(200 ms, échéance − 30 ms), puis applique la règle de repli.\n")
    l.append("| Exécution | " + " | ".join(f"{t} R max (D)" for t in HAUTE) + " | Dépassements |")
    l.append("|---|" + "---|" * (len(HAUTE) + 1))
    for nom, _, libelle, *_ in PASSES:
        p = passes[nom]
        if not p:
            continue
        cel = []
        for t in HAUTE:
            r = p["taches"].get(t)
            cel.append(f"{r['R max (ms)'].replace('.', ',')} ({r['D (ms)']})" if r and r["R max (ms)"] != "—"
                       else "—")
        l.append(f"| {libelle} | " + " | ".join(cel) + f" | {depassements(p, HAUTE)} |")
    l.append("")

    args.sortie.write_text("\n".join(l), encoding="utf-8")
    print(f"rapport : {args.sortie}" + (f", figure : {img}" if img else ""))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

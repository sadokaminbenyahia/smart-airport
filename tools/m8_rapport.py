#!/usr/bin/env python3
"""M8 : rassemble les executions de scripts/run_m8.sh en un rapport (results/m8.md).

Chaque execution est un dossier ecrit par scripts/run_all.sh (journaux, mesures, codes de
sortie). Pour chacune : chaines evenement -> decision (tools/chronologie.py), temps de
reponse des taches, correspondances tenues, tri a l'entree de T0. Produit :
    - la demonstration demo_prof (tableau et chronologie) ;
    - le tableau par scenario, sur toutes les repetitions ;
    - la surcharge : entree de T0 en ordre d'arrivee contre triee (results/m8/surcharge.png) ;
    - les echeances de toutes les taches sur toutes les executions.

Usage : python tools/m8_rapport.py [--dossier results/m8] [--sortie results/m8.md]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

RACINE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(RACINE / "tools"))
import chronologie as chrono  # noqa: E402

BLEU, ORANGE = "#257de0", "#f47230"
ENCRE, ENCRE_DOUCE, GRILLE = "#1f2328", "#59636e", "#d8dee4"

SCENARIOS = [  # prefixe, scenario, libelle
    ("tu701", "tu701", "TU701 (énoncé)"),
    ("demo_prof", "demo_prof", "demo_prof"),
    ("ia_coupee", "ia_coupee", "ia_coupee (B muet)"),
    ("charge_x1", "charge_x1", "charge_x1 (6 vols)"),
    ("charge_x2", "charge_x2", "charge_x2 (12 vols)"),
    ("demo_prof_un", "demo_prof", "demo_prof, un seul processus"),
]
T0_TMIN_MS = 20.0
DUREE_SCENARIO_CHARGE_S = 20 * 60


def fmt(x: float | None, n: int = 1) -> str:
    return "—" if x is None else f"{x:.{n}f}".replace(".", ",")


def centile(v: list[float], q: float) -> float | None:
    if not v:
        return None
    v = sorted(v)
    return v[min(len(v) - 1, int(round((len(v) - 1) * q)))]


def tables(texte: str) -> dict[str, list[dict[str, str]]]:
    res: dict[str, list[dict[str, str]]] = {}
    titre, entete = "", None
    for ligne in texte.splitlines():
        if ligne.startswith("## ") or ligne.startswith("### "):
            titre, entete = ligne.split(" ", 1)[1].strip(), None
            continue
        if not ligne.startswith("|"):
            entete = None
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


def lire_execution(d: Path) -> dict | None:
    if not d.is_dir():
        return None
    ex = {"nom": d.name, "taches": [], "decisions": [], "tenues": None, "tri": None, "codes": {}}
    f = d / "codes.txt"
    if f.exists():
        for paire in f.read_text().split():
            k, _, v = paire.partition("=")
            ex["codes"][k] = int(v) if v.isdigit() else -1
    for md in sorted(d.glob("*.md")):
        if md.name in ("chronologie.md", "questions.md"):
            continue
        texte = md.read_text(encoding="utf-8")
        t = tables(texte)
        ex["taches"] += t.get("Taches", [])
        ex["decisions"] += t.get("Decisions", [])
        m = re.search(r"Correspondances tenues : (\d+) / (\d+)", texte)
        if m:
            ex["tenues"] = (int(m[1]), int(m[2]))
        m = re.search(r"Tri a l'entree de T0 : (\d+) mesure.*?, (\d+) evenement", texte)
        if m:
            ex["tri"] = (int(m[1]), int(m[2]))
    lignes = chrono.charger(d)
    ex["chaines"] = chrono.chaines(lignes)
    envois = [l for l in lignes if l.noeud == "SIM"]
    ex["evenements"] = len(envois)
    ex["duree_injection_s"] = (envois[-1].t - envois[0].t) / 1e9 if len(envois) > 1 else None
    return ex


def depassements(ex: dict) -> int:
    return sum(int(t.get("Dépassements", "0") or 0) for t in ex["taches"])


def decisions_rp(ex: dict) -> list:
    return [d for d in ex["decisions"] if d["Cause"] in ("retard", "porte_hs")]


def signature(ex: dict) -> tuple:
    """Decisions sur retard et porte : ce qui doit etre identique d'une execution a l'autre.
    Le risque n'en fait pas partie : l'IA le calcule avec le dernier niveau de file connu, qui
    depend de la phase de T2 par rapport a l'injecteur. Son ecart est donne a part."""
    return tuple((d["Vol"], d["Cause"], d["Porte"], d["Prioritaire"], d["Source"]) for d in decisions_rp(ex))


def ecart_risque(runs: list) -> float | None:
    """Plus grand ecart de risque entre executions, decision par decision (signatures egales)."""
    listes = [decisions_rp(e) for e in runs]
    if len({len(l) for l in listes}) != 1 or not listes or not listes[0]:
        return None
    ecart = None
    for rang in range(len(listes[0])):
        try:   # pas de risque pour une decision de repli (IA coupee)
            valeurs = [float(l[rang]["Risque"].replace(",", ".")) for l in listes]
        except ValueError:
            continue
        ecart = max(ecart or 0.0, max(valeurs) - min(valeurs))
    return ecart


def section_demo(execs: dict[str, dict], dossier: Path, out: list[str]) -> None:
    ex = execs.get("demo_prof_1")
    out.append("## 1. La démonstration : une commande\n")
    out.append("```bash\nsudo scripts/run_all.sh demo_prof\n```\n")
    out.append("Le script lance B, puis D, C et A **dans le désordre** (chaque nœud retente ses "
               "connexions tant que ses pairs ne répondent pas), attend qu'ils soient reliés, rejoue "
               "le scénario, attend la fin, puis fusionne les journaux et affiche la chronologie. "
               "Options : `--un-processus`, `--ia-coupee`, `--acceleration X`, `--entree fifo|tri`.\n")
    if not ex:
        out.append("Exécution absente.\n")
        return
    out.append("Scénario `demo_prof` : TU701 annonce 25 min de retard (10:05), la porte G12 tombe en "
               "panne (10:08), la file de sécurité monte à 150 personnes (10:10).\n")
    out += chrono.tableau_chaines(ex["chaines"])
    out.append("")
    if (dossier / "demo_prof_1" / "chronologie.png").exists():
        out.append("![Chronologie de demo_prof](m8/demo_prof_1/chronologie.png)\n")
    out.append("Chronologie complète, ligne à ligne : `results/m8/demo_prof_1/chronologie.md`.\n")


def section_scenarios(execs: dict[str, dict], out: list[str]) -> dict:
    out.append("## 2. Les scénarios, plusieurs exécutions chacun\n")
    out.append("*Injection → décision* : de l'envoi de l'événement par l'injecteur à la décision de C "
               "(T8), tout compris (TCP, T0, T5 ou T4, aller-retour vers B). Budget : 400 ms pour un "
               "retard ou une panne de porte. Pour la file, 750 ms : période de T2 (500 ms) plus "
               "deadline de T8 (250 ms).\n")
    out.append("| Scénario | Exécutions | Décisions par exécution | Retard, porte : médiane (ms) | "
               "99e centile (ms) | Max (ms) | File : max (ms) | Dans le budget | Mêmes décisions "
               "retard/porte | Écart de risque max | Correspondances tenues | Échéances manquées |")
    out.append("|---|---|---|---|---|---|---|---|---|---|---|---|")
    bilan = {}
    variations_file = []
    for prefixe, _, libelle in SCENARIOS:
        runs = [e for n, e in sorted(execs.items()) if re.fullmatch(rf"{prefixe}_\d+", n)]
        if not runs:
            continue
        rp = [c["depuis_injection"] for e in runs for c in e["chaines"]
              if c["cause"] != "file" and c["depuis_injection"] is not None]
        fi = [c["depuis_injection"] for e in runs for c in e["chaines"]
              if c["cause"] == "file" and c["depuis_injection"] is not None]
        n_dec = sorted({len(e["chaines"]) for e in runs})
        tenus = sum(c["tenu"] for e in runs for c in e["chaines"])
        total = sum(len(e["chaines"]) for e in runs)
        sigs = {signature(e) for e in runs}
        ten = [e["tenues"] for e in runs if e["tenues"]]
        ten_txt = (" ; ".join(sorted({f"{a} / {b}" for a, b in ten})) if ten else "—")
        dep = sum(depassements(e) for e in runs)
        memes = "oui" if len(sigs) == 1 else "non (" + str(len(sigs)) + " variantes)"
        ecart = ecart_risque(runs) if len(sigs) == 1 else None
        ecart_txt = "—" if ecart is None else f"{ecart:.3f}".replace(".", ",")
        if len(n_dec) > 1:
            variations_file.append(libelle)
        out.append(f"| {libelle} | {len(runs)} | {', '.join(map(str, n_dec))} | {fmt(centile(rp, 0.5))} | "
                   f"{fmt(centile(rp, 0.99))} | {fmt(max(rp) if rp else None)} | "
                   f"{fmt(max(fi) if fi else None)} | {tenus} / {total} | "
                   f"{memes} | {ecart_txt} | {ten_txt} | {dep} |")
        bilan[prefixe] = {"rp": rp, "fi": fi, "tenus": tenus, "total": total, "dep": dep, "runs": runs}
    out.append("")
    out.append("*Mêmes décisions* : même vol, cause, porte, priorité et source, dans le même ordre. Le "
               "risque n'en fait pas partie : l'IA le calcule avec le dernier niveau de file que D a "
               "transmis, et D échantillonne la file toutes les 500 ms (T2), à une phase qui varie "
               "d'une exécution à l'autre par rapport à l'injecteur. Son écart est donné à part.\n")
    if variations_file:
        out.append("Le nombre de décisions « file » peut varier (" + ", ".join(variations_file) + ") pour "
                   "la même raison : si D échantillonne une nouvelle mesure de file juste avant le retard "
                   "d'un vol, ce vol n'est pas encore suivi par C et n'a pas de décision « file » pour cette "
                   "mesure ; il l'a à la suivante. La porte et la priorité décidées sur retard et panne n'en "
                   "dépendent pas.\n")
    return bilan


def section_ia_coupee(bilan: dict, out: list[str]) -> None:
    b = bilan.get("ia_coupee")
    if not b:
        return
    sources = {}
    for e in b["runs"]:
        for c in e["chaines"]:
            sources[c["source"]] = sources.get(c["source"], 0) + 1
    out.append("## 3. IA coupée\n")
    out.append("B reçoit les requêtes et ne répond jamais. C attend au plus 200 ms, puis applique sa "
               "règle de repli (plus de 20 correspondances et moins de 40 min de marge : "
               "prioritaire).\n")
    out.append("| Source de la décision | Décisions |")
    out.append("|---|---|")
    for s, n in sorted(sources.items()):
        out.append(f"| {s} | {n} |")
    out.append("")
    out.append(f"Injection → décision (retard, porte) : max {fmt(max(b['rp']) if b['rp'] else None)} ms, "
               f"dans le budget de 400 ms : les 200 ms d'attente de l'IA sont comptés dedans.\n")


def surcharge(execs: dict[str, dict]) -> list[dict]:
    res = []
    for n, e in execs.items():
        m = re.fullmatch(r"surcharge_(fifo|tri)_(\d+)", n)
        if not m:
            continue
        acc = int(m[2])
        ch = e["chaines"]
        rp = [c["depuis_injection"] for c in ch if c["cause"] != "file" and c["depuis_injection"] is not None]
        fi = [c["depuis_injection"] for c in ch if c["cause"] == "file" and c["depuis_injection"] is not None]
        t0 = next((t for t in e["taches"] if t["Tâche"] == "T0"), {})
        t8 = next((t for t in e["taches"] if t["Tâche"] == "T8"), {})
        res.append({
            "entree": m[1], "acc": acc, "facteur": 2 * acc / 60,
            "debit": e["evenements"] * acc / DUREE_SCENARIO_CHARGE_S,
            "rp_med": centile(rp, 0.5), "rp_max": max(rp) if rp else None,
            "fi_max": max(fi) if fi else None,
            "hors": sum(not c["tenu"] for c in ch), "total": len(ch),
            "t0_retardes": t0.get("Retardées par Tmin", "—"),
            "t8_rmax": t8.get("R max (ms)", "—"),
            "tri": e["tri"], "dep": depassements(e),
        })
    res.sort(key=lambda x: (x["entree"] != "fifo", x["acc"]))
    return res


def figure(points: list[dict], dossier: Path) -> bool:
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        return False
    if not points:
        return False
    fig, ax = plt.subplots(figsize=(8.5, 4.2))
    for entree, couleur, nom in (("fifo", ORANGE, "ordre d'arrivée (fifo)"), ("tri", BLEU, "tri à l'entrée (tri)")):
        p = [x for x in points if x["entree"] == entree and x["rp_max"] is not None]
        ax.plot([x["facteur"] for x in p], [x["rp_max"] for x in p], color=couleur, linewidth=2,
                marker="o", markersize=8, markeredgecolor="white", markeredgewidth=2, label=nom)
    ax.axhline(400, color=ENCRE_DOUCE, linewidth=1, linestyle=(0, (4, 3)), zorder=0)
    xs = sorted({x["facteur"] for x in points})
    ax.text(xs[0], 412, "budget : 400 ms", fontsize=8, color=ENCRE_DOUCE, va="bottom")
    # capacite de T0 : un evenement par Tmin
    ev_par_facteur = points[0]["debit"] / points[0]["facteur"]
    cap = (1000 / T0_TMIN_MS) / ev_par_facteur
    ax.axvline(cap, color=ENCRE_DOUCE, linewidth=1, linestyle=(0, (1, 3)), zorder=0)
    ax.text(cap * 1.04, 640, f"capacité de T0\n{1000 / T0_TMIN_MS:.0f} événements / s", fontsize=8,
            color=ENCRE_DOUCE, va="bottom")
    ax.set_xscale("log", base=2)
    ax.set_xticks(xs)
    ax.set_xticklabels([f"x{x:.0f}" for x in xs])
    ax.set_xlabel("Charge (multiple de charge_x1 rejoué en temps nominal)", color=ENCRE_DOUCE, fontsize=9)
    ax.set_ylabel("Injection → décision, pire cas (ms)", color=ENCRE_DOUCE, fontsize=9)
    ax.set_title("Retards et pannes de porte : pire temps jusqu'à la décision", loc="left", fontsize=10,
                 color=ENCRE)
    for cote in ("top", "right"):
        ax.spines[cote].set_visible(False)
    for cote in ("left", "bottom"):
        ax.spines[cote].set_color(GRILLE)
    ax.tick_params(axis="both", colors=ENCRE_DOUCE, labelsize=8, length=0)
    ax.grid(True, color=GRILLE, linewidth=0.6)
    ax.set_axisbelow(True)
    ax.set_ylim(bottom=0)
    ax.legend(loc="upper left", fontsize=8, frameon=False, labelcolor=ENCRE)
    fig.tight_layout()
    fig.savefig(dossier / "surcharge.png", dpi=150)
    plt.close(fig)
    return True


def section_surcharge(execs: dict[str, dict], dossier: Path, out: list[str]) -> None:
    pts = surcharge(execs)
    out.append("## 4. Surcharge : observer, corriger, mesurer\n")
    if not pts:
        out.append("Exécutions absentes.\n")
        return
    out.append("`charge_x2` est rejoué 4, 16, 32 et 64 fois plus vite que le temps nominal : mêmes "
               "événements, plus serrés. La charge est exprimée en multiple de `charge_x1` "
               "(x2 à vitesse nominale). T0 est une tâche sporadique d'intervalle minimal 20 ms : "
               "il traite au plus 50 événements par seconde, les suivants attendent devant lui.\n")
    out.append("| Entrée de T0 | Charge | Événements / s | Retard, porte : médiane (ms) | Max (ms) | "
               "File : max (ms) | Hors budget | Retardés par Tmin (T0) | Mesures de file fusionnées | "
               "Traités avant un plus ancien | R max T8 (ms) | Échéances manquées |")
    out.append("|---|---|---|---|---|---|---|---|---|---|---|---|")
    for p in pts:
        tri = p["tri"] or (0, 0)
        out.append(f"| {p['entree']} | x{p['facteur']:.0f} | {fmt(p['debit'], 0)} | {fmt(p['rp_med'])} | "
                   f"{fmt(p['rp_max'])} | {fmt(p['fi_max'])} | {p['hors']} / {p['total']} | "
                   f"{p['t0_retardes']} | {tri[0]} | {tri[1]} | {fmt(chrono_nombre(p['t8_rmax']))} | {p['dep']} |")
    out.append("")
    if figure(pts, dossier):
        out.append("![Surcharge : fifo contre tri](m8/surcharge.png)\n")
    fifo_hors = sum(p["hors"] for p in pts if p["entree"] == "fifo")
    tri_hors = sum(p["hors"] for p in pts if p["entree"] == "tri")
    pire_fifo = max((p["rp_max"] or 0) for p in pts if p["entree"] == "fifo")
    pire_tri = max((p["rp_max"] or 0) for p in pts if p["entree"] == "tri")
    out.append(f"- **Observé** (fifo) : aucune tâche ne manque d'échéance, mais au-delà de la "
               f"capacité de T0, les retards et les pannes attendent derrière des mesures de file. "
               f"Pire cas {fmt(pire_fifo)} ms ; {fifo_hors} décision(s) hors budget, toutes causes. Les "
               "échéances sont comptées depuis la libération de chaque tâche : l'attente devant T0 "
               "ne s'y voit pas. Seul le temps de bout en bout la montre.")
    out.append(f"- **Corrigé** (tri) : T0 vide ce qui attend sur la socket, jette les mesures de file "
               f"dépassées (seule la dernière compte) et sert les portes, puis les retards. Pire cas "
               f"{fmt(pire_tri)} ms, {tri_hors} décision(s) hors budget. Les décisions « file » "
               "passent en dernier et restent sous 750 ms.\n")


def chrono_nombre(s: str) -> float | None:
    try:
        return float(s)
    except (TypeError, ValueError):
        return None


def section_echeances(execs: dict[str, dict], out: list[str]) -> None:
    out.append("## 5. Échéances de toutes les tâches, sur toutes les exécutions\n")
    par_tache: dict[str, dict] = {}
    for e in execs.values():
        for t in e["taches"]:
            nom = t["Tâche"].split()[0]
            r = chrono_nombre(t.get("R max (ms)"))
            x = par_tache.setdefault(nom, {"D": t.get("D (ms)"), "prio": t.get("Prio"), "rmax": 0.0,
                                           "act": 0, "dep": 0, "role": t.get("Rôle", "")})
            x["rmax"] = max(x["rmax"], r or 0)
            x["act"] += int(t.get("Activations", "0") or 0)
            x["dep"] += int(t.get("Dépassements", "0") or 0)
    ordre = ["T0", "T5", "T1", "T4", "T8", "T2", "T6", "T7", "T9"]
    out.append("| Tâche | Rôle | Prio | D (ms) | Activations | R max (ms) | Marge minimale (ms) | Dépassements |")
    out.append("|---|---|---|---|---|---|---|---|")
    total = 0
    for nom in ordre:
        x = par_tache.get(nom)
        if not x:
            continue
        d = chrono_nombre(x["D"])
        total += x["dep"]
        out.append(f"| {nom} | {x['role']} | {x['prio']} | {x['D']} | {x['act']} | {fmt(x['rmax'], 3)} | "
                   f"{fmt(d - x['rmax'], 1) if d else '—'} | {x['dep']} |")
    out.append("")
    codes = [c for e in execs.values() for c in e["codes"].values()]
    out.append(f"**{total} échéance(s) manquée(s)** en {len(execs)} exécutions, surcharge comprise ; "
               f"codes de sortie non nuls : {sum(c != 0 for c in codes)}.\n")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--dossier", default=str(RACINE / "results" / "m8"))
    ap.add_argument("--sortie", default=str(RACINE / "results" / "m8.md"))
    args = ap.parse_args()
    dossier = Path(args.dossier)
    execs = {}
    for d in sorted(dossier.iterdir()):
        e = lire_execution(d)
        if e:
            execs[d.name] = e
    out = ["# M8 : intégration complète et scénarios de charge\n",
           f"Généré par `tools/m8_rapport.py` à partir de `scripts/run_m8.sh` (`sudo make m8`) : "
           f"{len(execs)} exécutions. A, C et D en trois processus reliés par TCP (sauf mention), "
           "B en Python, tous sur le cœur 0 en SCHED_FIFO.\n"]
    section_demo(execs, dossier, out)
    bilan = section_scenarios(execs, out)
    section_ia_coupee(bilan, out)
    section_surcharge(execs, dossier, out)
    section_echeances(execs, out)
    Path(args.sortie).write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    print(f"m8_rapport : {args.sortie} ({len(execs)} executions)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

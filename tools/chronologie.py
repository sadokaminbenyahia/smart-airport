#!/usr/bin/env python3
"""M8 : fusionne les journaux d'une execution et affiche la chronologie.

Chaque processus airport ecrit son journal avec des instants relatifs a son propre depart
(+ms), et annonce au demarrage la date CLOCK_MONOTONIC de ce depart (« origine du
journal »). L'injecteur ecrit la date CLOCK_MONOTONIC de chaque envoi. CLOCK_MONOTONIC est
commune a tous les processus d'une machine : les instants se ramenent sur un seul axe.

Sorties :
    - la chronologie (terminal et chronologie.md) : qui a fait quoi, dans l'ordre reel ;
    - le temps evenement -> decision pour chaque decision de C, rapproche de l'evenement
      qui l'a declenchee, avec le budget du cadrage (400 ms pour retard et porte) ;
    - chronologie.png : un couloir par noeud, evenements, portes, decisions, notifications.

Usage : python tools/chronologie.py --dossier results/m8/demo_prof [--court] [--sans-image]
Le dossier contient les journaux ecrits par scripts/run_all.sh : injecteur.txt, et
a.log, c.log, d.log (reparti) ou all.log (un seul processus).
"""
from __future__ import annotations

import argparse
import re
from dataclasses import dataclass
from pathlib import Path

BUDGET_MS = 400.0                 # evenement -> decision (rapport/01-cadrage.md, 1.5)
BUDGET_FILE_MS = 750.0            # file : periode de T2 (500 ms) + D de T8 (250 ms)

# Palette categorielle du projet ; texte en encre neutre.
BLEU, ORANGE, AQUA, JAUNE = "#257de0", "#f47230", "#00b894", "#f2a600"
ENCRE, ENCRE_DOUCE, GRILLE = "#1f2328", "#59636e", "#d8dee4"

NOEUD_TACHE = {"T0": "A", "T1": "A", "T4": "A", "T5": "A", "T8": "C", "C": "C",
               "T2": "D", "T6": "D", "T7": "D"}
CLES = ("recu evt", "ALERTE", "perd sa porte", "reservee", "aucune porte", "liberee",
        "DECISION", "attente a la securite", "NOTIFICATION", "attend un bus", "obtenu",
        "aucun bus", "DEPASSEMENT", "repli", "trop tard", "liaison avec", "perdu",
        "rejete", "publiee")

RE_JOURNAL = re.compile(r"^\[(?P<sc>[^\]]+)\]\s+(?P<ms>[+-]?\d+\.\d+) ms (?P<tache>\S+)\s+(?P<txt>.*)$")
RE_ORIGINE = re.compile(r"origine du journal (\d+) ns")
RE_ROLE = re.compile(r"airport : role \S+ \(noeud\(s\) (\w+)\)")
RE_ENVOI = re.compile(r"^\[(?P<sc>[\d:]+)\] envoye (?P<id>\S+) (?P<type>\S+)\s+-> (?P<dest>\S+)"
                      r".*t_mono_ns (?P<t>\d+)\)")
RE_RECU = re.compile(r"recu (?P<id>evt-\d+) (?P<type>\S+) \(transit (?P<transit>[\d.]+) ms\)\s*(?P<detail>.*)")
RE_DECISION = re.compile(r"DECISION (?P<vol>\S+) \((?P<cause>[^)]+)\) : porte (?P<porte>\S+), "
                         r"risque (?P<risque>\S+) \[(?P<source>[^\]]+)\], (?P<prio>\S+), bande IA "
                         r"(?P<bande>\d+), T8 (?P<r>[\d.]+) ms, bout en bout (?P<e2e>[\d.]+) ms")
CAUSE_TYPE = {"retard": "FLIGHT_DELAY", "porte_hs": "GATE_DOWN", "file": "QUEUE_LEVEL"}
RE_NOTIF = re.compile(r"(?P<vol>\S+) : notification (?P<ms>[\d.]+) ms apres l'evenement d'origine")


@dataclass
class Ligne:
    t: int            # CLOCK_MONOTONIC, ns
    sc: str           # heure du scenario
    noeud: str
    tache: str
    texte: str


def lire_airport(f: Path) -> list[Ligne]:
    texte = f.read_text(encoding="utf-8", errors="replace")
    o = RE_ORIGINE.search(texte)
    if not o:
        return []
    origine = int(o[1])
    r = RE_ROLE.search(texte)
    locaux = r[1] if r else "?"
    res = []
    for l in texte.splitlines():
        m = RE_JOURNAL.match(l)
        if not m or m["txt"].startswith("{"):
            continue
        tache = m["tache"]
        noeud = locaux if len(locaux) == 1 else NOEUD_TACHE.get(tache, locaux[0])
        res.append(Ligne(origine + int(round(float(m["ms"]) * 1e6)), m["sc"], noeud, tache, m["txt"]))
    return res


def lire_injecteur(f: Path) -> list[Ligne]:
    if not f.exists():
        return []
    res = []
    for l in f.read_text(encoding="utf-8", errors="replace").splitlines():
        m = RE_ENVOI.match(l)
        if m:
            res.append(Ligne(int(m["t"]), m["sc"], "SIM", "INJ", f"envoie {m['id']} {m['type']}"))
    return res


def charger(dossier: Path) -> list[Ligne]:
    lignes = lire_injecteur(dossier / "injecteur.txt")
    for f in sorted(dossier.glob("*.log")):
        lignes += lire_airport(f)
    lignes.sort(key=lambda x: x.t)
    return lignes


def proche(lignes: list[Ligne], t: float, tol_ns: float = 5e6) -> Ligne | None:
    meilleur = None
    for l in lignes:
        d = abs(l.t - t)
        if d <= tol_ns and (meilleur is None or d < abs(meilleur.t - t)):
            meilleur = l
    return meilleur


def chaines(lignes: list[Ligne]) -> list[dict]:
    """Une entree par decision de C : evenement declencheur, temps, notification.

    La decision donne son temps de bout en bout, compte depuis la reception de l'evenement
    par A (t_recu). L'instant de reception d'un evenement est l'envoi par l'injecteur plus
    le transit que T0 a mesure : on retrouve l'evenement dont la reception tombe a cet
    instant. (La ligne « recu » du journal est ecrite plus tard, apres l'attente de Tmin.)
    """
    envois = {l.texte.split()[1]: l for l in lignes if l.noeud == "SIM"}
    arrivees = []                       # (instant de reception, id, type, detail, envoi)
    for l in lignes:
        mr = RE_RECU.search(l.texte) if l.tache == "T0" else None
        if mr:
            e = envois.get(mr["id"])
            t = e.t + float(mr["transit"]) * 1e6 if e else l.t
            arrivees.append((t, mr["id"], mr["type"], mr["detail"].strip(), e))
    notifs = [(l, RE_NOTIF.search(l.texte)) for l in lignes if l.tache == "T7"]
    notifs = [(l, m) for l, m in notifs if m]
    res = []
    for l in lignes:
        m = RE_DECISION.search(l.texte) if l.tache == "T8" else None
        if not m:
            continue
        e2e = float(m["e2e"])
        t_evt = l.t - e2e * 1e6
        # Deux evenements recus au meme instant (panne et file a 10:10) : la cause de la
        # decision dit lequel l'a declenchee.
        attendu = CAUSE_TYPE.get(m["cause"])
        candidats = [x for x in arrivees if x[2] == attendu] or arrivees
        a = min(candidats, key=lambda x: abs(x[0] - t_evt), default=None)
        if a and abs(a[0] - t_evt) > 2e6:
            a = None
        envoi = a[4] if a else None
        notif = None                    # notification du meme vol, meme evenement d'origine
        for ln, mn in notifs:
            if mn["vol"] == m["vol"] and ln.t >= l.t - 1e6 and                     abs((ln.t - float(mn["ms"]) * 1e6) - t_evt) < 2e6:
                notif = float(mn["ms"])
                break
        budget = BUDGET_FILE_MS if m["cause"] == "file" else BUDGET_MS
        depuis = (l.t - envoi.t) / 1e6 if envoi else None
        res.append({
            "t": l.t, "t_evt": t_evt, "sc": l.sc, "vol": m["vol"], "cause": m["cause"],
            "porte": m["porte"], "risque": m["risque"], "source": m["source"], "prio": m["prio"],
            "bande": m["bande"], "r_t8": float(m["r"]), "e2e": e2e,
            "evt": a[1] if a else "?", "type": a[2] if a else "?", "detail": a[3] if a else "",
            "depuis_injection": depuis, "notification": notif, "budget": budget,
            "tenu": (depuis if depuis is not None else e2e) <= budget,
        })
    return res


def fmt(x: float | None, n: int = 1) -> str:
    return "—" if x is None else f"{x:.{n}f}".replace(".", ",")


def tableau_chaines(ch: list[dict]) -> list[str]:
    out = ["| Événement | Type | Détail | Décision | Source | Événement → décision (ms) | "
           "Injection → décision (ms) | Événement → notification (ms) | Budget (ms) | Tenu |",
           "|---|---|---|---|---|---|---|---|---|---|"]
    for c in ch:
        out.append(f"| {c['evt']} | {c['type']} | {c['detail'][:48]} | {c['vol']} ({c['cause']}) → "
                   f"{c['porte']}, risque {c['risque'].replace('.', ',')}, {c['prio'].lower()} | "
                   f"{c['source']} | {fmt(c['e2e'])} | {fmt(c['depuis_injection'])} | "
                   f"{fmt(c['notification'])} | {c['budget']:.0f} | {'oui' if c['tenu'] else '**non**'} |")
    return out


def image(lignes: list[Ligne], ch: list[dict], t0: int, sortie: Path, titre: str) -> bool:
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        from matplotlib.lines import Line2D
    except ImportError:
        return False
    couloirs = ["SIM", "A", "C", "D"]
    noms = {"SIM": "Injecteur", "A": "A  vols, portes", "C": "C  décision", "D": "D  passagers"}
    y = {n: len(couloirs) - 1 - i for i, n in enumerate(couloirs)}
    cat = [
        ("événement", BLEU, lambda l: l.noeud == "SIM" or (l.tache == "T0" and "recu evt" in l.texte)),
        ("porte (panne, réservation)", ORANGE,
         lambda l: l.tache in ("T4", "T5") and any(k in l.texte for k in ("ALERTE", "reservee", "aucune porte"))),
        ("décision", AQUA, lambda l: l.tache == "T8" and "DECISION" in l.texte),
        ("notification", JAUNE, lambda l: l.tache == "T7" and "NOTIFICATION" in l.texte),
    ]
    sec = lambda t: (t - t0) / 1e9
    fig, ax = plt.subplots(figsize=(11, 3.6))
    for c in ch:                                    # evenement recu par A -> decision de C
        ax.plot([sec(c["t_evt"]), sec(c["t"])], [y["A"], y["C"]], color=GRILLE, linewidth=1, zorder=1)
    for nom, couleur, test in cat:
        pts = [l for l in lignes if l.noeud in y and test(l)]
        ax.scatter([sec(l.t) for l in pts], [y[l.noeud] for l in pts], s=64, color=couleur,
                   edgecolors="white", linewidths=2, zorder=3, label=nom)
    if len(ch) <= 8:
        for c in ch:
            ax.annotate(f"{c['vol']} {c['cause']} → {c['porte']}\n{fmt(c['e2e'])} ms",
                        (sec(c["t"]), y["C"]), xytext=(4, 10), textcoords="offset points",
                        fontsize=7.5, color=ENCRE)
    x_max = max([sec(l.t) for l in lignes if l.noeud in y] + [1.0])
    ax.set_xlim(left=-0.03 * x_max, right=x_max * 1.12)
    ax.set_yticks([y[n] for n in couloirs])
    ax.set_yticklabels([noms[n] for n in couloirs], fontsize=9, color=ENCRE)
    ax.set_ylim(-0.6, len(couloirs) - 0.3)
    ax.set_xlabel("Temps réel depuis le premier événement injecté (s)", color=ENCRE_DOUCE, fontsize=9)
    ax.set_title(titre, loc="left", fontsize=10, color=ENCRE)
    for cote in ("top", "right", "left"):
        ax.spines[cote].set_visible(False)
    ax.spines["bottom"].set_color(GRILLE)
    ax.tick_params(axis="both", colors=ENCRE_DOUCE, length=0, labelsize=8)
    ax.grid(axis="x", color=GRILLE, linewidth=0.6)
    ax.set_axisbelow(True)
    poignees, libelles = ax.get_legend_handles_labels()
    poignees.append(Line2D([0], [0], color=GRILLE, linewidth=1))
    libelles.append("événement → décision")
    ax.legend(poignees, libelles, loc="upper center", bbox_to_anchor=(0.5, -0.22), ncol=5,
              fontsize=8, frameon=False)
    fig.tight_layout()
    fig.savefig(sortie, dpi=150)
    plt.close(fig)
    return True


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--dossier", required=True)
    ap.add_argument("--court", action="store_true", help="n'affiche que le tableau des decisions")
    ap.add_argument("--sans-image", action="store_true")
    args = ap.parse_args()
    dossier = Path(args.dossier)
    lignes = charger(dossier)
    if not lignes:
        print(f"chronologie : aucun journal exploitable dans {dossier}")
        return 1
    envois = [l for l in lignes if l.noeud == "SIM"]
    t0 = envois[0].t if envois else lignes[0].t
    ch = chaines(lignes)

    md = [f"# Chronologie : {dossier.name}\n",
          "Journaux de l'injecteur et des nœuds fusionnés sur `CLOCK_MONOTONIC`. Temps en ms "
          "depuis le premier événement injecté.\n"]
    vue = [l for l in lignes if l.noeud == "SIM" or any(k in l.texte for k in CLES)]
    vue = [l for l in vue if not (l.tache == "NET" and "liaison" in l.texte and l.t < t0)]
    if not args.court:
        print(f"\n=== Chronologie : {dossier.name} ===")
        print(f"{'t (ms)':>10}  {'heure':8}  nœud  tâche  ")
    md += ["| t (ms) | Heure | Nœud | Tâche | Message |", "|---|---|---|---|---|"]
    for l in vue:
        t = (l.t - t0) / 1e6
        if not args.court:
            print(f"{t:10.1f}  {l.sc:8}  {l.noeud:4}  {l.tache:5}  {l.texte[:135]}")
        md.append(f"| {fmt(t)} | {l.sc} | {l.noeud} | {l.tache} | {l.texte[:140].replace('|', '/')} |")
    md.append("")

    tenus = sum(c["tenu"] for c in ch)
    md.append("## Temps événement → décision\n")
    md.append("*Événement → décision* : de la réception par A (T0) à la décision de C (T8). "
              "*Injection → décision* : depuis l'envoi par l'injecteur ; compte en plus l'attente "
              "devant T0 quand les événements arrivent plus vite que son intervalle minimal. "
              "Le budget est vérifié sur cette seconde mesure. ")
    md.append(f"Budget "
              f"du cadrage : {BUDGET_MS:.0f} ms pour un retard ou une panne de porte ; pour la file "
              f"de sécurité, {BUDGET_FILE_MS:.0f} ms (période d'échantillonnage de T2, 500 ms, plus "
              "la deadline de T8, 250 ms).\n")
    md += tableau_chaines(ch)
    md.append(f"\n**{tenus} / {len(ch)} décisions dans leur budget.**\n")
    print(f"\n=== Temps evenement -> decision ({tenus} / {len(ch)} dans le budget) ===")
    print(f"{'evenement':10} {'type':13} {'decision':32} {'evt->dec':>10} {'inj->dec':>10} {'notif':>9}  budget")
    for c in ch:
        dec = f"{c['vol']} {c['cause']} -> {c['porte']}"
        print(f"{c['evt']:10} {c['type']:13} {dec:32} {fmt(c['e2e']):>8}ms "
              f"{fmt(c['depuis_injection']):>8}ms {fmt(c['notification']):>7}ms  "
              f"{c['budget']:.0f} {'ok' if c['tenu'] else 'DEPASSE'}")

    if not args.sans_image and image(lignes, ch, t0, dossier / "chronologie.png", f"Chronologie : {dossier.name}"):
        md.append("![Chronologie](chronologie.png)\n")
        print(f"\nchronologie : {dossier / 'chronologie.png'}")
    (dossier / "chronologie.md").write_text("\n".join(md) + "\n", encoding="utf-8")
    print(f"chronologie : {dossier / 'chronologie.md'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

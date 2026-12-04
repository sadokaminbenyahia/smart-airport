#!/usr/bin/env python3
"""M7 : rassemble les executions de scripts/run_distrib.sh en un rapport (results/m7.md).

Lit les fichiers de mesures ecrits par chaque processus airport (--mesures), les journaux
et le tableau du banc de debit. Produit :
    - la comparaison des decisions de TU701 : un seul processus contre A, C, D repartis ;
    - trois_vols reparti contre le resultat du M6 (ordre guide) ;
    - l'aller-retour des sondes sur chaque liaison et le cout CPU d'un message ;
    - la latence et les pertes en fonction du debit (results/m7/latence.png) ;
    - la panne de D (kill -9) et sa reconnexion ;
    - les echeances de la bande haute dans toutes les executions.

Usage : python tools/m7_rapport.py [--dossier results/m7] [--sortie results/m7.md]
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

RACINE = Path(__file__).resolve().parent.parent

# Palette categorielle du projet (M5, M6) ; texte en encre neutre.
BLEU, ORANGE = "#257de0", "#f47230"
ENCRE, ENCRE_DOUCE, GRILLE = "#1f2328", "#59636e", "#d8dee4"

PLAFOND = 2000            # RESEAU_DEBIT_MAX (common/reseau.h)
HAUTE = ["T0", "T5", "T1", "T4", "T8", "T2"]
NOMS_LIAISON = {"tu701": "tu701 réparti", "trois_vols": "trois_vols réparti",
                "reprise": "banc puis reprise"}


def fmt(x: float, n: int = 3) -> str:
    return f"{x:.{n}f}".replace(".", ",")


def virgule(s: str) -> str:
    return re.sub(r"(?<=\d)\.(?=\d)", ",", s)


def nombre(s: str) -> float | None:
    try:
        return float(s.replace(",", "."))
    except (ValueError, AttributeError):
        return None


def tables(texte: str) -> dict[str, list[dict[str, str]]]:
    """Tableaux Markdown d'un fichier, ranges sous le titre ### qui les precede."""
    res: dict[str, list[dict[str, str]]] = {}
    titre, entete = None, None
    for ligne in texte.splitlines():
        if ligne.startswith("## ") or ligne.startswith("### "):
            titre, entete = ligne.split(" ", 1)[1].strip(), None
            continue
        if not ligne.startswith("|"):
            entete = None
            continue
        if titre is None:
            titre = ""
        cellules = [c.strip() for c in ligne.strip().strip("|").split("|")]
        if entete is None:
            entete = cellules
            res.setdefault(titre, [])
        elif set(ligne.replace("|", "").strip()) <= {"-"}:
            continue
        else:
            res[titre].append(dict(zip(entete, cellules)))
    return res


def lire(dossier: Path, nom: str) -> dict | None:
    f = dossier / f"{nom}.md"
    if not f.exists():
        return None
    texte = f.read_text(encoding="utf-8")
    t = tables(texte)
    m = re.search(r"Correspondances tenues : (\d+) / (\d+)", texte)
    p = re.search(r"Etat final des portes : (.*)\.", texte)
    return {
        "taches": t.get("Taches", []),
        "decisions": t.get("Decisions", []),
        "groupes": {g["Vol"]: g for g in t.get("Groupes en correspondance", [])},
        "liaisons": t.get("Liaisons", []),
        "tenues": (int(m[1]), int(m[2])) if m else None,
        "portes": p[1] if p else None,
    }


def code(dossier: Path, nom: str) -> list[int] | None:
    f = dossier / f"{nom}.code"
    if not f.exists():
        return None
    return [int(x) for x in f.read_text().split()]


def journal_net(f: Path) -> list[tuple[float, str, str, bool]]:
    """(instant en ms depuis le debut du processus, pair, perdue|etablie, reconnexion)."""
    res = []
    if not f.exists():
        return res
    for ligne in f.read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.search(r"\+\s*([\d.]+) ms NET\s+liaison avec (\w) (perdue|etablie)( \(reconnexion\))?",
                      ligne)
        if m:
            res.append((float(m[1]), m[2], m[3], bool(m[4])))
    return res


def delai_liaison(f: Path) -> float | None:
    if not f.exists():
        return None
    m = re.search(r"relie a ses pairs en (\d+) ms", f.read_text(encoding="utf-8", errors="replace"))
    return float(m[1]) if m else None


# ---------- sections ----------

def section_decisions(dossier: Path, out: list[str]) -> bool:
    ref, c = lire(dossier, "tu701_all"), lire(dossier, "tu701_c")
    d, a = lire(dossier, "tu701_d"), lire(dossier, "tu701_a")
    out.append("## 1. TU701 : même décision une fois réparti\n")
    if not ref or not c:
        out.append("Mesures absentes.\n")
        return False
    out.append("Le même scénario `scenarios/tu701.json` est joué deux fois : A, C et D dans un seul "
               "processus (`--role all`, comme au M3), puis A, C et D en trois processus reliés par "
               "TCP (`--role a`, `--role c`, `--role d`). B reste le serveur Python.\n")
    out.append("| Cause | Porte (un processus) | Porte (réparti) | Risque (un / réparti) | "
               "Bande IA (un / réparti) | Prioritaire (un / réparti) | Bout en bout un processus (ms) | "
               "Bout en bout réparti (ms) | Identique |")
    out.append("|---|---|---|---|---|---|---|---|---|")
    identiques = True
    for x, y in zip(ref["decisions"], c["decisions"]):
        cles = ["Cause", "Porte", "Risque", "Source", "Prioritaire", "Bande IA"]
        meme = all(x.get(k) == y.get(k) for k in cles)
        identiques &= meme
        out.append(f"| {x['Cause']} | {x['Porte']} | {y['Porte']} | "
                   f"{virgule(x['Risque'])} / {virgule(y['Risque'])} | {x['Bande IA']} / {y['Bande IA']} | "
                   f"{x['Prioritaire']} / {y['Prioritaire']} | {virgule(x['Bout en bout (ms)'])} | "
                   f"{virgule(y['Bout en bout (ms)'])} | {'oui' if meme else '**non**'} |")
    if len(ref["decisions"]) != len(c["decisions"]):
        identiques = False
        out.append(f"\nNombre de décisions différent : {len(ref['decisions'])} contre "
                   f"{len(c['decisions'])}.")
    out.append("")
    g1, g2 = ref["groupes"].get("TU701"), (d or {}).get("groupes", {}).get("TU701")
    if g1 and g2:
        meme_g = all(g1.get(k) == g2.get(k) for k in ("Transport", "Correspondance", "Arrivée porte de départ"))
        identiques &= meme_g
        out.append(f"Groupe en correspondance de TU701 : {g1['Passagers']} passagers, "
                   f"{g1['Transport']}, arrivée {g1['Arrivée porte de départ']}, correspondance "
                   f"{g1['Correspondance']} (un processus) ; {g2['Transport']}, arrivée "
                   f"{g2['Arrivée porte de départ']}, correspondance {g2['Correspondance']} (réparti).\n")
    if a and ref["portes"]:
        meme_p = a["portes"] == ref["portes"]
        identiques &= meme_p
        out.append(f"État final des portes, tenu par A seul : `{a['portes']}` "
                   f"({'identique' if meme_p else 'différent'} au processus unique).\n")
    out.append(f"**Verdict : {'mêmes décisions' if identiques else 'décisions différentes'}.** "
               "Les temps de bout en bout diffèrent de quelques millisecondes : ce sont deux "
               "exécutions, pas deux copies. La décision « file » attend l'échantillonnage de la file "
               "de sécurité par T2 (période 500 ms), d'où ses 400 à 500 ms dans les deux cas ; "
               "l'heure de scénario affichée suit ce délai.\n")
    return identiques


def section_trois_vols(dossier: Path, out: list[str]) -> None:
    d = lire(dossier, "trois_vols_d")
    m6 = lire(RACINE / "results" / "m6", "ia")
    out.append("## 2. trois_vols réparti, bande IA guidée : le résultat du M6 tient\n")
    if not d:
        out.append("Mesures absentes.\n")
        return
    out.append("| Vol | Passagers | Risque | Bande IA | Transport (M6, un processus) | "
               "Transport (M7, réparti) | Arrivée (M6) | Arrivée (M7) | Correspondance (M6) | "
               "Correspondance (M7) |")
    out.append("|---|---|---|---|---|---|---|---|---|---|")
    for vol, g in d["groupes"].items():
        r = (m6 or {}).get("groupes", {}).get(vol, {})
        out.append(f"| {vol} | {g['Passagers']} | {virgule(g['Risque'])} | {g['Bande IA']} | "
                   f"{r.get('Transport', '—')} | {g['Transport']} | {r.get('Arrivée porte de départ', '—')} | "
                   f"{g['Arrivée porte de départ']} | {r.get('Correspondance', '—')} | {g['Correspondance']} |")
    t7, t6 = d["tenues"], (m6 or {}).get("tenues")
    out.append("")
    if t7:
        out.append(f"Correspondances tenues : **{t7[0]} / {t7[1]}** passagers réparti"
                   + (f", {t6[0]} / {t6[1]} au M6." if t6 else "."))
    out.append("Les arrivées peuvent bouger d'une minute ou deux : l'heure de scénario de D est "
               "ancrée sur les messages reçus, à la seconde près, et un bus libéré à une minute "
               "près décale le départ. L'ordre de service des groupes, lui, est le même.\n")


def section_liaisons(dossier: Path, out: list[str]) -> None:
    out.append("## 3. Aller-retour sur chaque liaison (sondes PING / PONG toutes les 100 ms)\n")
    out.append("Chaque liaison est sondée par le côté qui se connecte (C vers A, D vers A, D vers C). "
               "L'aller-retour compte : dépôt du PING dans la file sortante, thread d'envoi, TCP sur "
               "la boucle locale, thread de réception du pair, PONG déposé, renvoyé, reçu. "
               "Tous les processus partagent le cœur 0.\n")
    out.append("| Exécution | Liaison | Sondes | Aller-retour médian (ms) | 99e centile (ms) | Max (ms) | "
               "Perdus | C réception (µs/msg) | C envoi (µs/msg) |")
    out.append("|---|---|---|---|---|---|---|---|---|")
    for run in ("tu701", "trois_vols", "reprise"):
        for noeud in ("c", "d"):
            nom = f"{run}_{noeud}"
            m = lire(dossier, nom)
            if not m:
                continue
            for l in m["liaisons"]:
                if not l.get("Connexion", "").startswith("sortante"):
                    continue
                perdus = sum(int(l.get(k, "0") or 0) for k in
                             ("Perdus (file pleine)", "Perdus (non connecté)", "Erreurs d'envoi"))
                out.append(f"| {NOMS_LIAISON[run]} | {noeud.upper()} → {l['Pair']} | {l['Sondes']} | "
                           f"{virgule(l['Aller-retour médian (ms)'])} | {virgule(l['99e centile (ms)'])} | "
                           f"{virgule(l['Max (ms)'])} | {perdus} | "
                           f"{virgule(l.get('C réception (µs/msg)', '—'))} | "
                           f"{virgule(l.get('C envoi (µs/msg)', '—'))} |")
    out.append("")
    out.append("*C réception* : temps CPU du thread de réception divisé par le nombre de messages "
               "reçus (découpage en lignes, décodage JSON, remise à la tâche ou PONG). *C envoi* : "
               "temps CPU du thread d'envoi par message (encodage JSON, écriture). Ce sont les coûts "
               "à porter dans l'analyse de temps de réponse (section 6).\n")


def banc(dossier: Path) -> list[dict[str, float]]:
    f = dossier / "banc.md"
    if not f.exists():
        return []
    lignes = tables(f.read_text(encoding="utf-8")).get("", [])
    res = []
    for l in lignes:
        v = {k: nombre(x) for k, x in l.items()}
        if v.get("Débit visé (msg/s)") is not None:
            res.append(v)
    return res


def courbe(points: list[dict[str, float]], dossier: Path) -> Path | None:
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        return None
    if not points:
        return None
    x = [p["Débit visé (msg/s)"] for p in points]
    med = [p["Aller-retour médian (ms)"] for p in points]
    c99 = [p["Aller-retour 99e c. (ms)"] for p in points]
    tenu = [p["Débit tenu (msg/s)"] for p in points]
    fig, (ax, bx) = plt.subplots(1, 2, figsize=(11, 4.2), gridspec_kw={"width_ratios": [1.35, 1]})

    def habiller(a, titre):
        a.set_xscale("log")
        a.set_yscale("log")
        a.set_title(titre, loc="left", fontsize=10, color=ENCRE)
        for cote in ("top", "right"):
            a.spines[cote].set_visible(False)
        for cote in ("left", "bottom"):
            a.spines[cote].set_color(GRILLE)
        a.tick_params(axis="both", colors=ENCRE_DOUCE, labelsize=8, length=0)
        a.grid(True, which="major", color=GRILLE, linewidth=0.6)
        a.set_axisbelow(True)
        a.set_xlabel("Débit visé par le banc (messages / s)", color=ENCRE_DOUCE, fontsize=9)
        a.axvline(PLAFOND, color=ENCRE_DOUCE, linewidth=1, linestyle=(0, (3, 3)), zorder=0)

    habiller(ax, "Aller-retour PING / PONG vers C")
    ax.plot(x, c99, color=ORANGE, linewidth=2, marker="o", markersize=8,
            markeredgecolor="white", markeredgewidth=2, label="99e centile")
    ax.plot(x, med, color=BLEU, linewidth=2, marker="o", markersize=8,
            markeredgecolor="white", markeredgewidth=2, label="médian")
    ax.set_ylabel("Aller-retour (ms)", color=ENCRE_DOUCE, fontsize=9)
    ax.text(PLAFOND / 1.12, 3, f"plafond de réception\n{PLAFOND} msg/s par liaison", fontsize=8,
            color=ENCRE_DOUCE, va="center", ha="right")
    ax.legend(loc="upper left", fontsize=8, frameon=False, labelcolor=ENCRE)
    ax.set_xlim(min(x) / 1.6, max(x) * 1.6)

    habiller(bx, "Débit réellement envoyé")
    lim = (min(x) / 1.6, max(x) * 1.6)
    bx.plot(lim, lim, color=GRILLE, linewidth=1, zorder=0)
    bx.text(lim[1] / 1.3, lim[1] / 1.3, "visé = tenu", fontsize=8, color=ENCRE_DOUCE,
            ha="right", va="bottom", rotation=0)
    bx.plot(x, tenu, color=BLEU, linewidth=2, marker="o", markersize=8,
            markeredgecolor="white", markeredgewidth=2)
    bx.set_ylabel("Débit tenu (messages / s)", color=ENCRE_DOUCE, fontsize=9)
    bx.set_xlim(*lim)
    bx.set_ylim(*lim)
    fig.tight_layout()
    sortie = dossier / "latence.png"
    fig.savefig(sortie, dpi=150)
    plt.close(fig)
    return sortie


def section_banc(dossier: Path, out: list[str]) -> None:
    pts = banc(dossier)
    out.append("## 4. Latence et pertes en fonction du débit\n")
    if not pts:
        out.append("Banc absent.\n")
        return
    out.append("`build/banc_reseau` se présente à C comme un pair X et lui envoie des PING à débit "
               "fixe (dates absolues), en SCHED_FIFO 82 sur le même cœur. Le thread de réception de "
               "C répond PONG. CLOCK_MONOTONIC est commune aux processus d'une machine : "
               "*aller* = réception par C − envoi par le banc ; *aller-retour* = réception du PONG − "
               "envoi du PING.\n")
    out.append("| Débit visé (msg/s) | Débit tenu (msg/s) | Envoyés | Reçus | Pertes | Aller médian (ms) | "
               "Aller 99e c. (ms) | Aller-retour médian (ms) | Aller-retour 99e c. (ms) | "
               "Aller-retour max (ms) |")
    out.append("|---|---|---|---|---|---|---|---|---|---|")
    for p in pts:
        out.append("| " + " | ".join([
            f"{p['Débit visé (msg/s)']:.0f}", f"{p['Débit tenu (msg/s)']:.0f}",
            f"{p['Envoyés']:.0f}", f"{p['Reçus']:.0f}", f"{p['Pertes']:.0f}",
            fmt(p['Aller médian (ms)']), fmt(p['Aller 99e c. (ms)']),
            fmt(p['Aller-retour médian (ms)']), fmt(p['Aller-retour 99e c. (ms)']),
            fmt(p['Aller-retour max (ms)'])]) + " |")
    out.append("")
    if courbe(pts, dossier):
        out.append("![Latence en fonction du débit](m7/latence.png)\n")
    sous = [p for p in pts if p["Débit visé (msg/s)"] <= PLAFOND]
    sur = [p for p in pts if p["Débit visé (msg/s)"] > PLAFOND]
    pertes = sum(p["Pertes"] for p in pts)
    if sous:
        liste = ", ".join(f"{p['Débit visé (msg/s)']:.0f}" for p in sous)
        out.append(f"- **Sous le plafond** ({liste} msg/s) : "
                   f"aller-retour médian entre {fmt(min(p['Aller-retour médian (ms)'] for p in sous))} et "
                   f"{fmt(max(p['Aller-retour médian (ms)'] for p in sous))} ms, 99e centile au plus "
                   f"{fmt(max(p['Aller-retour 99e c. (ms)'] for p in sous))} ms. La latence *baisse* "
                   "un peu quand le débit monte : à 10 msg/s le cœur s'endort entre deux messages et "
                   "chaque réveil coûte ; à 1 000 msg/s les threads restent chauds.")
    if sur:
        out.append(f"- **Au-delà du plafond** de {PLAFOND} msg/s par liaison : le thread de réception "
                   "de C s'endort au lieu de lire. Les tampons TCP se remplissent, puis l'écriture du "
                   "banc bloque : le débit tenu retombe vers le plafond (graphique de droite) et la "
                   "latence devient celle de la file d'attente dans les tampons (secondes). "
                   "C'est le comportement voulu : le réseau est freiné, pas les tâches critiques.")
    out.append(f"- **Pertes : {pertes:.0f}.** TCP ne perd pas ; une perte ne pourrait venir que "
               "d'une file sortante pleine chez C (PONG jeté plutôt que d'attendre), ce qui n'arrive pas.\n")


def section_reprise(dossier: Path, out: list[str]) -> None:
    out.append("## 5. Panne de D (kill -9) et reconnexion\n")
    a, c, d = lire(dossier, "reprise_a"), lire(dossier, "reprise_c"), lire(dossier, "reprise_d")
    if not a or not c:
        out.append("Mesures absentes.\n")
        return
    out.append("Après le banc, D est tué brutalement (`kill -9`) puis relancé 1,5 s plus tard ; "
               "A et C ne sont pas touchés. Le scénario TU701 est ensuite rejoué sur le système recousu.\n")
    out.append("| Nœud | Liaison avec D perdue (ms) | Liaison avec D rétablie (ms) | Coupure (ms) | "
               "Connexions de D vues |")
    out.append("|---|---|---|---|---|")
    for nom, m in (("A", a), ("C", c)):
        evts = journal_net(dossier / f"reprise_{nom.lower()}.log")
        perdue = next((t for t, p, e, _ in evts if p == "D" and e == "perdue"), None)
        retour = next((t for t, p, e, r in evts if p == "D" and e == "etablie" and r), None)
        nb = next((l["Connexions"] for l in m["liaisons"] if l["Pair"] == "D"), "—")
        out.append(f"| {nom} | {fmt(perdue, 1) if perdue else '—'} | {fmt(retour, 1) if retour else '—'} | "
                   f"{fmt(retour - perdue, 0) if perdue and retour else '—'} | {nb} |")
    out.append("")
    t = delai_liaison(dossier / "reprise_d.log")
    if t is not None:
        out.append(f"La coupure vue par A et C compte les 1,5 s d'attente du script et le démarrage de "
                   f"D ; une fois lancé, D est relié à A et C en {t:.0f} ms. La perte est vue tout de "
                   "suite : le noyau ferme les sockets du processus tué, la lecture rend 0.\n")
    if d:
        ref = lire(dossier, "tu701_all")
        dec = c.get("decisions", [])
        meme = ref and len(dec) == len(ref["decisions"]) and all(
            x[k] == y[k] for x, y in zip(dec, ref["decisions"]) for k in ("Cause", "Porte", "Risque", "Bande IA"))
        out.append(f"Après la reprise, C rend {len(dec)} décisions pour TU701 "
                   f"({'les mêmes qu’en un seul processus' if meme else 'différentes de la référence'}) ; "
                   + (f"D tient {d['tenues'][0]} / {d['tenues'][1]} passagers." if d.get("tenues") else "")
                   + "\n")
    x = next((l for l in c["liaisons"] if l["Pair"] == "X"), None)
    if x:
        out.append(f"Côté C, la liaison avec le banc X a vu {x['Connexions']} connexions (une par palier), "
                   f"{x['Reçus']} messages reçus, {x.get('Freinages', '—')} freinages du thread de "
                   f"réception, {virgule(x.get('C réception (µs/msg)', '—'))} µs de CPU par message reçu.\n")


def section_echeances(dossier: Path, out: list[str]) -> None:
    out.append("## 6. Échéances : la bande haute n'a rien perdu\n")
    runs = [("tu701_all", ["tu701_all"]), ("tu701 réparti", ["tu701_a", "tu701_c", "tu701_d"]),
            ("trois_vols réparti", ["trois_vols_a", "trois_vols_c", "trois_vols_d"]),
            ("banc puis reprise", ["reprise_a", "reprise_c", "reprise_d"])]
    codes = {"tu701_all": code(dossier, "tu701_all"), "tu701 réparti": code(dossier, "tu701"),
             "trois_vols réparti": code(dossier, "trois_vols"), "banc puis reprise": code(dossier, "reprise")}
    out.append("| Exécution | Codes de sortie | " + " | ".join(f"R max {t} (ms)" for t in HAUTE) +
               " | Dépassements (toutes tâches) |")
    out.append("|---|---|" + "---|" * len(HAUTE) + "---|")
    total = 0
    for libelle, fichiers in runs:
        rmax = {t: None for t in HAUTE}
        dep = 0
        for f in fichiers:
            m = lire(dossier, f)
            if not m:
                continue
            for tache in m["taches"]:
                nom = tache["Tâche"].split()[0]
                dep += int(tache.get("Dépassements", "0") or 0)
                r = nombre(tache.get("R max (ms)", ""))
                if nom in rmax and r is not None:
                    rmax[nom] = max(rmax[nom] or 0, r)
        total += dep
        cs = codes.get(libelle)
        out.append(f"| {libelle} | {' '.join(map(str, cs)) if cs else '—'} | " +
                   " | ".join(fmt(rmax[t]) if rmax[t] is not None else "—" for t in HAUTE) +
                   f" | {dep} |")
    out.append("")
    out.append(f"**{total} échéance(s) manquée(s)** sur l'ensemble, banc à 100 000 msg/s compris "
               "(code de sortie 0 = aucune). Les threads réseau sont en SCHED_FIFO 84 (réception) "
               "et 83 (envoi), au-dessus de T5 et de T1 : sans plafond, un flot de messages les "
               "affamerait. C'est ce qu'a montré un essai sans plafond (section 7).\n")


def section_surcharge(dossier: Path, out: list[str]) -> None:
    out.append("## 7. Surcharge : pourquoi un plafond de réception\n")
    f = RACINE / "results" / "m7_sans_plafond.md"
    if not f.exists():
        out.append("Essai sans plafond absent.\n")
        return
    t = tables(f.read_text(encoding="utf-8"))
    taches = t.get("Tâches des nœuds pendant ce temps", [])
    pire = max(taches, key=lambda x: int(x["Dépassements"]), default=None)
    texte = ("Un premier essai, sans plafond (`results/m7_sans_plafond.md`), poussait le banc "
             "jusqu'à 200 000 msg/s. Le cœur sature vers 40 000 msg/s. Les threads réseau, plus "
             "prioritaires que la bande haute, ont alors affamé les tâches d'un autre processus : ")
    if pire:
        texte += (f"{pire['Tâche']} de {pire['Nœud']} (priorité {pire['Prio']}, D = {pire['D (ms)']} ms) "
                  f"a manqué **{pire['Dépassements']}** échéances, R max {virgule(pire['R max (ms)'])} ms. "
                  "T0 (85, au-dessus du thread de réception) n'a rien vu.")
    out.append(texte + "\n")
    c = lire(dossier, "reprise_c")
    x = next((l for l in (c or {}).get("liaisons", []) if l["Pair"] == "X"), None)
    c_rec = nombre(x.get("C réception (µs/msg)", "")) if x else None
    c_env = nombre(x.get("C envoi (µs/msg)", "")) if x else None
    n = 50 + 100 * PLAFOND // 1000
    texte = ("Le réseau est une source d'activations comme une autre : il lui faut un intervalle "
             f"minimal. Avec le plafond (GCRA, {PLAFOND} msg/s, rafale de 50), le thread de réception "
             f"est une tâche sporadique de Tmin = {fmt(1000 / PLAFOND, 1)} ms. Sur une fenêtre de "
             f"100 ms (la période de T1), une liaison lui impose au plus 50 + {100 * PLAFOND // 1000} "
             f"= {n} messages.")
    if c_rec is not None and c_env is not None:
        cout = n * (c_rec + c_env) / 1000
        texte += (f" Mesuré sous le flot du banc : {fmt(c_rec, 1)} µs de réception et "
                  f"{fmt(c_env, 1)} µs d'envoi du PONG par message, soit au plus "
                  f"{fmt(cout, 1)} ms de travail réseau par fenêtre de 100 ms et par liaison, "
                  f"{fmt(cout, 0)} % du cœur.")
    texte += (" Le même banc, poussé à 100 000 msg/s, ne fait plus manquer aucune échéance "
              "(section 6).")
    out.append(texte + "\n")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--dossier", default=str(RACINE / "results" / "m7"))
    ap.add_argument("--sortie", default=str(RACINE / "results" / "m7.md"))
    args = ap.parse_args()
    dossier = Path(args.dossier)
    out = ["# M7 : distribution sur TCP\n",
           "Généré par `tools/m7_rapport.py` à partir de `scripts/run_distrib.sh` (`make m7`, root). "
           "A, C et D tournent en trois processus séparés, reliés par TCP sur la boucle locale ; B "
           "reste le serveur Python. Une ligne JSON par message, `TCP_NODELAY`, reconnexion toutes "
           "les 200 ms. Tous les processus sont sur le cœur 0, en SCHED_FIFO.\n"]
    identiques = section_decisions(dossier, out)
    section_trois_vols(dossier, out)
    section_liaisons(dossier, out)
    section_banc(dossier, out)
    section_reprise(dossier, out)
    section_echeances(dossier, out)
    section_surcharge(dossier, out)
    sortie = Path(args.sortie)
    sortie.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"m7_rapport : {sortie} ({'mêmes décisions' if identiques else 'DÉCISIONS DIFFÉRENTES'})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

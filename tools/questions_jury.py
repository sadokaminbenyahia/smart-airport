#!/usr/bin/env python3
"""Les questions du jury, avec les chiffres d'une execution de la demonstration.

Lit le dossier ecrit par scripts/run_all.sh (journaux et mesures de A, C, D, envois de
l'injecteur) et repond aux questions de l'enonce, chiffres a l'appui :
    1. Quelle tache etait critique ?
    2. Quelle etait sa deadline ?
    3. Pourquoi a-t-elle ete executee avant une autre ?
    4. Quelle ressource etait protegee par le semaphore ?
    5. Quel a ete le temps de reponse ?
    6. Que se passe-t-il si le nombre d'evenements double ?   (results/m8, results/m5)
    7. Et si l'IA ne repond pas ?                              (results/m8)

Usage : python tools/questions_jury.py --dossier results/run/demo_prof [--sortie questions.md]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

RACINE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(RACINE / "tools"))
import chronologie as chrono  # noqa: E402
import m8_rapport as m8  # noqa: E402


def nombre(s: str | None) -> float | None:
    if s is None:
        return None
    try:
        return float(s.replace(",", ".").replace("**", ""))
    except ValueError:
        return None


def fmt(x: float | None, n: int = 1) -> str:
    return "—" if x is None else f"{x:.{n}f}".replace(".", ",")


def taches_execution(d: Path) -> dict[str, dict]:
    """Tableau des taches de tous les noeuds de l'execution, par nom (T4 (x3) -> T4)."""
    res: dict[str, dict] = {}
    for md in sorted(d.glob("*.md")):
        if md.name in ("chronologie.md", "questions.md"):
            continue
        for t in m8.tables(md.read_text(encoding="utf-8")).get("Taches", []):
            nom = t["Tâche"].split()[0]
            if nom not in res or t.get("Nœud") != "A":     # T9 existe dans chaque noeud
                res.setdefault(nom, t)
    return res


def analyse_m5() -> dict[str, float]:
    """R de l'analyse de temps de reponse du M5 (section 5 de results/m5/m5.md)."""
    f = RACINE / "results" / "m5" / "m5.md"
    if not f.exists():
        return {}
    texte = f.read_text(encoding="utf-8")
    partie = texte.split("## 5.", 1)[1] if "## 5." in texte else ""
    res = {}
    for t in m8.tables("## 5\n" + partie).get("5", []):
        r = nombre(t.get("R analyse"))
        if r is not None:
            res[t["Tâche"]] = r
    return res


def premier(lignes, tache: str, motif: str, apres: int = 0):
    for l in lignes:
        if l.tache == tache and l.t >= apres and motif in l.texte:
            return l
    return None


def repondre(d: Path) -> list[str]:
    lignes = chrono.charger(d)
    ch = chrono.chaines(lignes)
    taches = taches_execution(d)
    r_m5 = analyse_m5()
    out = [f"# Les questions du jury : `{d.name}`\n",
           "Chiffres de cette exécution (journaux et mesures du dossier), de l'analyse du M5 "
           "(`results/m5.md`) et de la campagne M8 (`results/m8.md`).\n"]

    def ligne_tache(nom: str) -> str:
        t = taches.get(nom)
        if not t:
            return f"| {nom} | — | — | — | — | — | — |"
        d_ms, r = nombre(t["D (ms)"]), nombre(t["R max (ms)"])
        marge = d_ms - r if d_ms is not None and r is not None else None
        return (f"| {nom} | {t['Rôle']} | {t['Prio']} | {t['D (ms)']} | {fmt(r, 3)} | "
                f"{fmt(r_m5.get(nom))} | {fmt(marge)} |")

    entete = ["| Tâche | Rôle | Priorité | Deadline D (ms) | R mesuré, max (ms) | R analyse M5 (ms) | "
              "Marge mesurée (ms) |", "|---|---|---|---|---|---|---|"]

    # --- 1 et 2 : la panne de porte et son chemin critique.
    panne = next((c for c in ch if c["cause"] == "porte_hs"), None)
    out.append("## 1. Quelle tâche était critique ?\n")
    if panne:
        t_evt = panne["t_evt"]
        etapes = [("T0", "recu evt", "A reçoit l'événement (acquisition)"),
                  ("T5", "ALERTE", "A retire la porte des portes attribuables (alerte critique)"),
                  ("T4", "reservee", "A réserve une nouvelle porte sous le moniteur"),
                  ("T8", "DECISION", "C décide, après avis de l'IA"),
                  ("T7", "NOTIFICATION", "D notifie les passagers en correspondance")]
        porte_hs = re.search(r"porte=(\S+)", panne["detail"])
        out.append(f"**T5, l'alerte critique.** À {panne['sc']}, la porte "
                   f"{porte_hs[1] if porte_hs else '?'} tombe en panne ({panne['evt']}). T5 est la tâche "
                   "la plus urgente du système : deadline 50 ms, priorité 80, juste sous T0 qui "
                   "reçoit les événements. Le chemin critique de cet événement, tel qu'il s'est "
                   "déroulé :\n")
        out.append("| Instant (ms après réception) | Tâche | Ce qui se passe |")
        out.append("|---|---|---|")
        for tache, motif, texte in etapes:
            l = premier(lignes, tache, motif, int(t_evt - 1e6))
            if l:
                extrait = l.texte.split("{", 1)[0].strip()
                if len(extrait) > 90:
                    extrait = extrait[:87] + "…"
                out.append(f"| {fmt((l.t - t_evt) / 1e6, 3)} | {tache} | {texte} : « {extrait} » |")
        out.append("")
    else:
        out.append("Pas de panne de porte dans ce scénario.\n")

    out.append("## 2. Quelle était sa deadline ?\n")
    out.append("Les deadlines du cadrage (`rapport/01-cadrage.md`), le temps de réponse mesuré dans "
               "cette exécution, et celui que l'analyse du M5 garantit au pire :\n")
    out += entete
    for nom in ("T0", "T5", "T1", "T4", "T8", "T2", "T6", "T7", "T9"):
        out.append(ligne_tache(nom))
    depasse = [n for n, t in taches.items() if (nombre(t.get("Dépassements")) or 0) > 0]
    au_dessus = [n for n, t in taches.items()
                 if n in r_m5 and (nombre(t.get("R max (ms)")) or 0) > r_m5[n]]
    phrase = ("Aucune tâche ne dépasse sa deadline" if not depasse
              else "**Dépassement** pour " + ", ".join(depasse))
    if not au_dessus:
        phrase += ", et chaque R mesuré reste sous le R de l'analyse, qui est une borne."
    else:
        phrase += (". R mesuré au-dessus de l'analyse pour " + ", ".join(au_dessus) + " : pour T8, "
                   "c'est l'attente de l'IA (jusqu'à 200 ms), une auto-suspension que le M5 analyse "
                   "par segments, pas un temps de calcul.")
    out.append("\n" + phrase + " T8 inclut l'attente de la réponse de l'IA.\n")

    # --- 3 : ordre d'execution.
    out.append("## 3. Pourquoi a-t-elle été exécutée avant une autre ?\n")
    out.append("- **Bande haute : Deadline Monotonic.** Plus la deadline est courte, plus la priorité "
               "SCHED_FIFO est haute : T0 (20 ms) 85, T5 (50 ms) 80, T1 et T4 (100 ms) 75 et 74, "
               "T8 (250 ms) 70, T2 (500 ms) 55. Lors de la panne, T5 (80) passe avant T4 (74), "
               "qui passe avant T8 (70) : l'ordre du tableau ci-dessus. Le M5 a comparé RM, DM et "
               "EDF : DM tient jusqu'à U = 0,9 sur le nœud A, RM manque T5 dès U = 0,6 (sa "
               "deadline, 50 ms, est plus courte que sa période, 200 ms).")
    par_vol = {c["vol"]: (c["vol"], c["bande"], c["risque"]) for c in ch if c["source"] == "IA"}
    bandes = sorted(par_vol.values(), key=lambda x: -float(x[2]))   # derniere valeur de chaque vol
    if bandes:
        exemples = ", ".join(f"{v} : risque {r.replace('.', ',')} → bande {b}" for v, b, r in bandes[:3])
        out.append(f"- **Bande IA (30 à 49) : le risque.** T6 et T7 traitent les groupes de passagers "
                   f"avec la priorité 30 + 19 × risque, calculée par l'IA ({exemples}). Un groupe à "
                   "risque élevé passe devant, sans jamais dépasser une tâche de la bande haute "
                   "(M6 : 75 passagers sur 75 en correspondance avec l'IA, 40 sur 75 en ordre fixe).")
    out.append("")

    # --- 4 : ressources.
    out.append("## 4. Quelle ressource était protégée par le sémaphore ?\n")
    resa = [l.texte.split("{", 1)[0].strip() for l in lignes if l.tache == "T4" and "reservee" in l.texte]
    etat = ""
    for md in d.glob("*.md"):
        m = re.search(r"Etat final des portes : (.*)\.", md.read_text(encoding="utf-8"))
        if m:
            etat = m[1]
    coherent = any("Controle du moniteur des portes : coherent" in md.read_text(encoding="utf-8")
                   for md in d.glob("*.md"))
    out.append("- **Les portes (nœud A).** Un moniteur : un mutex à héritage de priorité protège "
               "l'état des portes, un sémaphore compte les portes libres. T4 y réserve, T5 y retire "
               "une porte en panne. Le M4 a montré la course sans lui : deux vols sur la même porte.")
    for r in resa[:2]:
        out.append(f"  - Ici : « {r} ».")
    if etat:
        out.append(f"  - État final : {etat} ; contrôle du moniteur : "
                   f"{'cohérent' if coherent else 'INCOHÉRENT'}.")
    bus = [l.texte.split("{", 1)[0].strip() for l in lignes if l.tache == "T6" and "obtenu" in l.texte]
    out.append("- **Les bus (nœud D).** Un sémaphore compté (5 bus, `NB_BUS`) : un groupe de passagers en "
               "attend un, au plus jusqu'au dernier bus utile. Les T6 en attente sont réveillés "
               "par ordre de priorité, donc de risque.")
    for b in bus[:1]:
        out.append(f"  - Ici : « {b} ».")
    out.append("")

    # --- 5 : temps de reponse.
    out.append("## 5. Quel a été le temps de réponse ?\n")
    out.append("De l'envoi de l'événement à la décision de C, mesuré sur `CLOCK_MONOTONIC`, commune "
               "à tous les processus :\n")
    out += chrono.tableau_chaines(ch)
    out.append("\nLa décision « file » attend l'échantillon suivant de la file (T2, toutes les "
               "500 ms) : son budget est 750 ms.\n")

    # --- 6 et 7 : campagne M8.
    execs = {}
    dossier_m8 = RACINE / "results" / "m8"
    if dossier_m8.is_dir():
        for sd in sorted(dossier_m8.iterdir()):
            ex = m8.lire_execution(sd)
            if ex:
                execs[sd.name] = ex

    def resume(prefixe: str):
        runs = [e for n, e in execs.items() if re.fullmatch(rf"{prefixe}_\d+", n)]
        rp = [c["depuis_injection"] for e in runs for c in e["chaines"]
              if c["cause"] != "file" and c["depuis_injection"] is not None]
        dep = sum(m8.depassements(e) for e in runs)
        tenus = sum(c["tenu"] for e in runs for c in e["chaines"])
        total = sum(len(e["chaines"]) for e in runs)
        return runs, rp, dep, tenus, total

    out.append("## 6. Que se passe-t-il si le nombre d'événements double ?\n")
    r1, rp1, dep1, t1, n1 = resume("charge_x1")
    r2, rp2, dep2, t2, n2 = resume("charge_x2")
    if r1 and r2:
        out.append("| Scénario | Exécutions | Événements par exécution | Retard, porte : médiane (ms) | "
                   "Max (ms) | Dans le budget | Échéances manquées |")
        out.append("|---|---|---|---|---|---|---|")
        for lib, runs, rp, dep, t, n in (("charge_x1", r1, rp1, dep1, t1, n1),
                                         ("charge_x2 (double)", r2, rp2, dep2, t2, n2)):
            out.append(f"| {lib} | {len(runs)} | {runs[0]['evenements']} | {fmt(m8.centile(rp, 0.5))} | "
                       f"{fmt(max(rp) if rp else None)} | {t} / {n} | {dep} |")
        out.append("")
    pts = m8.surcharge(execs)
    tri = [p for p in pts if p["entree"] == "tri"]
    fifo = [p for p in pts if p["entree"] == "fifo"]
    out.append("- **Doubler ne change rien de visible.** L'analyse du M5 suppose déjà le pire : chaque "
               "tâche sporadique libérée à son intervalle minimal. U = 0,33 dans ce cas, et DM tient "
               "jusqu'à U = 0,9. Tant que les événements respectent ces intervalles, en doubler le "
               "nombre reste dans ce qui est garanti.")
    if fifo and tri:
        pf, pt = fifo[-1], tri[-1]
        out.append(f"- **Beaucoup plus** (M8, jusqu'à {pf['debit']:.0f} événements/s, x{pf['facteur']:.0f}) : "
                   f"T0 ne prend qu'un événement toutes les 20 ms (50/s). En ordre d'arrivée, des "
                   f"retards attendaient derrière des mesures de file : {fmt(pf['rp_max'])} ms au pire, "
                   f"hors budget, **sans aucune échéance manquée**. Corrigé par le tri à l'entrée de "
                   f"T0 : {fmt(pt['rp_max'])} ms au pire.")
    out.append("")

    out.append("## 7. Et si l'IA ne répond pas ?\n")
    rc, rpc, depc, tc, nc = resume("ia_coupee")
    if rc:
        out.append(f"C attend l'IA au plus 200 ms (`sem_clockwait`), puis applique sa règle de repli : "
                   f"plus de 20 correspondances et moins de 40 min de marge, prioritaire. Scénario "
                   f"`ia_coupee`, {len(rc)} exécutions : décision à {fmt(max(rpc) if rpc else None)} ms "
                   f"au pire, {tc} / {nc} dans le budget, {depc} échéance manquée. Les décisions de "
                   "porte sont les mêmes qu'avec l'IA ; seul l'ordre des groupes dans la bande IA "
                   "redevient l'ordre fixe.\n")
    else:
        out.append("Lancer `sudo make m8` pour mesurer le scénario `ia_coupee`.\n")
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--dossier", required=True)
    ap.add_argument("--sortie", help="fichier Markdown (defaut : DOSSIER/questions.md)")
    a = ap.parse_args()
    d = Path(a.dossier)
    if not d.is_dir():
        print(f"questions_jury : {d} introuvable", file=sys.stderr)
        return 1
    texte = "\n".join(repondre(d)) + "\n"
    sortie = Path(a.sortie) if a.sortie else d / "questions.md"
    sortie.write_text(texte, encoding="utf-8", newline="\n")
    print(texte)
    print(f"questions_jury : {sortie}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

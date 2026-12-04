#!/usr/bin/env python3
"""FIN : rapport de validation (results/fin.md) a partir de scripts/validation.sh.

Lit results/fin/ : etapes.txt (nom, code de sortie, duree), sorties de la compilation et
des tests, un dossier par demonstration (scripts/run_all.sh). Verifie le critere de fin du
plan : demonstration repetee en moins de 10 minutes sans intervention manuelle, memes
decisions a chaque fois, budget tenu, aucune deadline manquee.

Usage : python tools/fin_rapport.py [--dossier results/fin] [--sortie results/fin.md]
Code de sortie : 0 si le critere est rempli, 1 sinon.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

RACINE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(RACINE / "tools"))
import m8_rapport as m8  # noqa: E402

LIMITE_DEMO_S = 600.0
ETAPES_M = {"m1": "M1 : TU701 de bout en bout", "m2": "M2 : modèle d'IA et nœud B",
            "m3": "M3 : threads POSIX temps réel", "m4": "M4 : sémaphores et moniteur",
            "m5": "M5 : RM, DM, EDF", "m6": "M6 : ordonnancement guidé par l'IA",
            "m7": "M7 : distribution TCP", "m8": "M8 : intégration et charge"}


def fmt(x: float | None, n: int = 1) -> str:
    return "—" if x is None else f"{x:.{n}f}".replace(".", ",")


def lire_etapes(d: Path) -> dict[str, tuple[int, float]]:
    res = {}
    f = d / "etapes.txt"
    if f.exists():
        for ligne in f.read_text().splitlines():
            p = ligne.split()
            if len(p) == 3:
                res[p[0]] = (int(p[1]), float(p[2]))
    return res


def texte(d: Path, nom: str) -> str:
    f = d / nom
    return f.read_text(encoding="utf-8", errors="replace") if f.exists() else ""


def derniere(t: str, motifs: tuple[str, ...]) -> str:
    lignes = [l.strip() for l in t.splitlines() if any(m in l for m in motifs)]
    return lignes[-1] if lignes else "—"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--dossier", default="results/fin")
    ap.add_argument("--sortie", default="results/fin.md")
    a = ap.parse_args()
    d = Path(a.dossier)
    et = lire_etapes(d)
    out = ["# Validation finale\n",
           "Généré par `tools/fin_rapport.py` à partir de `scripts/validation.sh` (`sudo make fin`) : "
           "compilation depuis zéro, tests, puis la démonstration `demo_prof` répétée sans "
           "intervention.\n"]
    ok = True

    # 1. Compilation et tests.
    out.append("## 1. Compilation et tests\n")
    out.append("| Étape | Code de sortie | Durée (s) | Résultat |")
    out.append("|---|---|---|---|")
    comp = texte(d, "compilation.txt")
    avert = len(re.findall(r"warning:", comp))
    resultats = {
        "compilation": f"`make clean all` : {avert} avertissement(s) avec -Wall -Wextra",
        "test_protocole": derniere(texte(d, "test_protocole.txt"), ("test", "TEST", "OK", "echec")),
        "rt_check": derniere(texte(d, "rt_check.txt"), ("SCHED_FIFO + epinglage",)),
        "test_gates": derniere(texte(d, "test_gates.txt"), ("TESTS",)),
        "test_bande": derniere(texte(d, "test_bande.txt"), ("ECHEC", "ordres sont respectes")),
    }
    for nom, res in resultats.items():
        code, duree = et.get(nom, (-1, 0.0))
        ok &= code == 0
        out.append(f"| {nom} | {code} | {fmt(duree)} | {res} |")
    out.append("")

    # 2. Demonstrations.
    demos = sorted((p for p in d.iterdir() if p.is_dir() and re.fullmatch(r"demo_\d+", p.name)),
                   key=lambda p: int(p.name.split("_")[1])) if d.is_dir() else []
    execs = [m8.lire_execution(p) for p in demos]
    execs = [e for e in execs if e]
    out.append(f"## 2. La démonstration `demo_prof`, {len(execs)} fois de suite\n")
    out.append("Chaque fois : `scripts/run_all.sh demo_prof` lance B, D, C, A, l'injecteur, attend "
               "la fin, fusionne les journaux et répond aux questions du jury (`questions.md` du "
               "dossier).\n")
    out.append("| Exécution | Durée (s) | Codes de sortie | Décisions | Retard, porte : max (ms) | "
               "File : max (ms) | Dans le budget | Échéances manquées |")
    out.append("|---|---|---|---|---|---|---|---|")
    for e in execs:
        code, duree = et.get(e["nom"], (-1, 0.0))
        rp = [c["depuis_injection"] for c in e["chaines"] if c["cause"] != "file" and c["depuis_injection"]]
        fi = [c["depuis_injection"] for c in e["chaines"] if c["cause"] == "file" and c["depuis_injection"]]
        tenus = sum(c["tenu"] for c in e["chaines"])
        dep = m8.depassements(e)
        codes = " ".join(f"{k}={v}" for k, v in e["codes"].items())
        ok &= code == 0 and dep == 0 and tenus == len(e["chaines"]) == 3
        out.append(f"| {e['nom']} | {fmt(duree)} | {codes} | {len(e['chaines'])} | "
                   f"{fmt(max(rp) if rp else None)} | {fmt(max(fi) if fi else None)} | "
                   f"{tenus} / {len(e['chaines'])} | {dep} |")
    out.append("")
    sigs = {m8.signature(e) for e in execs}
    memes = len(sigs) == 1 and bool(execs)
    ok &= memes
    if execs:
        out.append("Décisions de chaque exécution, sur retard et panne : " +
                   " ; ".join(f"{d_['Vol']} ({d_['Cause']}) → {d_['Porte']}, prioritaire : "
                              f"{d_['Prioritaire']}, source {d_['Source']}"
                              for d_ in m8.decisions_rp(execs[0])) +
                   f". **{'Identiques' if memes else 'DIFFÉRENTES'}** d'une exécution à l'autre.\n")
    duree_demo = et.get("demonstrations", (0, None))[1]
    tient = duree_demo is not None and duree_demo < LIMITE_DEMO_S
    ok &= tient
    out.append(f"Durée des {len(execs)} démonstrations enchaînées : **{fmt(duree_demo)} s**, "
               f"pour une limite de {LIMITE_DEMO_S:.0f} s ({'tenue' if tient else 'DÉPASSÉE'}).\n")

    # 3. Etapes M1 a M8 (option --complet).
    if any(m in et for m in ETAPES_M):
        out.append("## 3. Chaque étape relancée (copie du dépôt)\n")
        out.append("| Étape | Commande | Code de sortie | Durée (s) | Dernière ligne utile |")
        out.append("|---|---|---|---|---|")
        for m, lib in ETAPES_M.items():
            if m not in et:
                continue
            code, duree = et[m]
            ok &= code == 0
            t = texte(d, f"{m}.txt")
            utile = derniere(t, ("code de sortie", "TOUS LES TESTS", "Correspondances tenues", "jugee prioritaire",
                                 "dans le budget", "m7_rapport", "m8_rapport", "rapport", "AUC", "Brier"))
            utile = utile.replace("|", "/")[:110]
            out.append(f"| {lib} | `sudo make {m}` | {code} | {fmt(duree)} | {utile} |")
        out.append("")

    total = et.get("total", (0, None))[1]
    out.append("## Critère de fin\n")
    out.append(f"« Démonstration répétée en moins de 10 minutes sans intervention manuelle » : "
               f"**{'rempli' if ok else 'NON REMPLI'}**. Validation complète en {fmt(total)} s.\n")

    Path(a.sortie).write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    print("\n".join(out))
    print(f"fin_rapport : {a.sortie} ({'critere rempli' if ok else 'CRITERE NON REMPLI'})")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())

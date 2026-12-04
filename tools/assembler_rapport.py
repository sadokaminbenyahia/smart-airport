#!/usr/bin/env python3
"""Rapport assemble : rapport/*.md -> rapport/rapport.html (autonome), puis rapport/rapport.pdf.

Les chapitres sont pris dans l'ordre de leur nom (00-introduction.md ... 09-validation.md).
Les figures sont incluses dans le HTML (base64) : le fichier se lit seul, hors du depot.
Le PDF est imprime par un navigateur sans interface (Chromium, Chrome ou Edge, y compris
celui de Windows depuis WSL) ; sans navigateur, seul le HTML est produit.

Usage : python tools/assembler_rapport.py [--auteur "Nom" ...] [--classe RT4/2] [--sans-pdf]
"""
from __future__ import annotations

import argparse
import base64
import datetime
import html
import re
import shutil
import subprocess
import sys
from pathlib import Path

import markdown

RACINE = Path(__file__).resolve().parent.parent
DOSSIER = RACINE / "rapport"
AUTEURS = ["Sadok Amin Ben Yahia", "Mohamed Yassine Turki", "Mariem Kammoun", "Omar Babbou"]
CLASSE = "RT4/2"
NAVIGATEURS = ["chromium", "chromium-browser", "google-chrome",
               "/mnt/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe",
               "/mnt/c/Program Files/Google/Chrome/Application/chrome.exe"]

CSS = """
@page { size: A4; margin: 18mm 16mm 18mm 16mm; }
:root { --encre: #1f2328; --douce: #59636e; --trait: #d8dee4; --fond: #f6f8fa; --bleu: #257de0; }
* { box-sizing: border-box; }
body { font-family: "Segoe UI", "Helvetica Neue", Arial, sans-serif; color: var(--encre);
       font-size: 10.5pt; line-height: 1.5; max-width: 900px; margin: 0 auto; padding: 24px; }
h1 { font-size: 20pt; margin: 0 0 14px; padding-bottom: 6px; border-bottom: 2px solid var(--bleu); }
h2 { font-size: 14pt; margin: 22px 0 8px; }
h3 { font-size: 11.5pt; margin: 16px 0 6px; }
p, li { orphans: 3; widows: 3; }
a { color: var(--bleu); text-decoration: none; }
code { font-family: Consolas, "DejaVu Sans Mono", monospace; font-size: 9pt; background: var(--fond);
       padding: 1px 4px; border-radius: 3px; }
pre { background: var(--fond); border: 1px solid var(--trait); border-radius: 6px; padding: 10px 12px;
      overflow-x: auto; font-size: 8.6pt; line-height: 1.35; page-break-inside: avoid; }
pre code { background: none; padding: 0; font-size: inherit; }
table { border-collapse: collapse; width: 100%; margin: 10px 0 14px; font-size: 8.6pt;
        page-break-inside: auto; }
tr { page-break-inside: avoid; }
th, td { border: 1px solid var(--trait); padding: 4px 6px; vertical-align: top; text-align: left; }
th { background: var(--fond); font-weight: 600; }
img { max-width: 100%; display: block; margin: 10px auto; page-break-inside: avoid; }
blockquote { margin: 10px 0; padding: 4px 12px; border-left: 3px solid var(--trait); color: var(--douce); }
.chapitre { page-break-before: always; }
.couverture { height: 245mm; display: flex; flex-direction: column; justify-content: center; }
.couverture .ecole { color: var(--douce); font-size: 11pt; letter-spacing: .02em; }
.couverture h1 { font-size: 30pt; border: none; margin: 18px 0 6px; }
.couverture .sous-titre { font-size: 14pt; color: var(--douce); margin-bottom: 40px; }
.couverture table { width: auto; font-size: 10.5pt; }
.couverture td { border: none; padding: 3px 18px 3px 0; }
.toc ol { list-style: none; padding-left: 0; }
.toc > ol { column-count: 2; column-gap: 28px; font-size: 9pt; }
.toc > ol > li { break-inside: avoid; }
.toc ol ol { padding-left: 18px; }
.toc li { margin: 3px 0; }
.toc > ol > li > a { font-weight: 600; }
@media print { body { max-width: none; padding: 0; } a { color: inherit; }
               pre { white-space: pre-wrap; overflow-wrap: anywhere; } }
"""


def listes_imbriquees(texte: str) -> str:
    """Python-Markdown imbrique une liste a 4 espaces ; le rapport en utilise 2 (et 3 apres
    « 1. »). On double l'indentation des elements de liste indentes, hors blocs de code."""
    out, dans_code = [], False
    for ligne in texte.splitlines():
        if ligne.lstrip().startswith("```"):
            dans_code = not dans_code
        retrait = len(ligne) - len(ligne.lstrip(" "))
        if not dans_code and 1 <= retrait <= 3 and ligne.strip():
            ligne = "    " + ligne.lstrip(" ")     # sous-liste ou suite d'un element de liste
        out.append(ligne)
    return "\n".join(out) + "\n"


def image_base64(chemin: Path) -> str | None:
    if not chemin.exists():
        return None
    type_ = {"png": "png", "jpg": "jpeg", "jpeg": "jpeg", "svg": "svg+xml"}.get(chemin.suffix[1:].lower(), "png")
    return f"data:image/{type_};base64," + base64.b64encode(chemin.read_bytes()).decode()


def inclure_images(code: str, base: Path, manquantes: list[str]) -> str:
    def rempl(m: re.Match) -> str:
        src = m[1]
        if src.startswith(("data:", "http")):
            return m[0]
        donnees = image_base64((base / src).resolve())
        if donnees is None:
            manquantes.append(src)
            return m[0]
        return f'src="{donnees}"'
    return re.sub(r'src="([^"]+)"', rempl, code)


def ancre(texte: str, prefixe: str) -> str:
    t = re.sub(r"[^\w\s-]", "", texte.lower(), flags=re.UNICODE)
    return prefixe + "-" + re.sub(r"\s+", "-", t.strip())[:60]


def chapitre(f: Path, n: int, manquantes: list[str]) -> tuple[str, list[tuple[int, str, str]]]:
    md = markdown.Markdown(extensions=["tables", "fenced_code", "sane_lists", "attr_list"])
    code = md.convert(listes_imbriquees(f.read_text(encoding="utf-8")))
    code = inclure_images(code, f.parent, manquantes)
    titres = []

    def numeroter(m: re.Match) -> str:
        niveau, contenu = int(m[1]), m[2]
        texte = re.sub(r"<[^>]+>", "", contenu)
        a = ancre(html.unescape(texte), f"c{n}")
        if niveau <= 2:
            titres.append((niveau, a, texte))
        return f'<h{niveau} id="{a}">{contenu}</h{niveau}>'
    code = re.sub(r"<h([1-3])>(.*?)</h\1>", numeroter, code)
    return code, titres


def table_des_matieres(tous: list[list[tuple[int, str, str]]]) -> str:
    out = ['<nav class="toc chapitre"><h1>Sommaire</h1><ol>']
    for titres in tous:
        h1 = [t for t in titres if t[0] == 1]
        h2 = [t for t in titres if t[0] == 2]
        if not h1:
            continue
        out.append(f'<li><a href="#{h1[0][1]}">{h1[0][2]}</a>')
        if h2:
            out.append("<ol>" + "".join(f'<li><a href="#{a}">{t}</a></li>' for _, a, t in h2) + "</ol>")
        out.append("</li>")
    out.append("</ol></nav>")
    return "\n".join(out)


def couverture(auteurs: list[str], classe: str) -> str:
    lignes = [("Réalisé par", auteurs), ("Classe", [classe]), ("Cours", ["Systèmes Temps Réel"]),
              ("Enseignante", ["Olfa Mosbahi"]),
              ("Scénario", ["TU701 : correspondances et réaffectation des portes"]),
              ("Date", [datetime.date.today().strftime("%d/%m/%Y")])]
    cellules = "".join(f"<tr><td><b>{k}</b></td><td>{'<br>'.join(html.escape(x) for x in v)}</td></tr>"
                       for k, v in lignes)
    return ('<section class="couverture"><div class="ecole">Institut National des Sciences '
            'Appliquées et de Technologie · Université de Carthage</div>'
            '<h1>AI Smart Airport</h1><div class="sous-titre">Un système temps réel distribué, '
            'assisté par l\'IA, pour la gestion des correspondances</div>'
            f'<table>{cellules}</table></section>')


def imprimer_pdf(source: Path, pdf: Path) -> str | None:
    for nav in NAVIGATEURS:
        exe = shutil.which(nav) or (nav if Path(nav).exists() else None)
        if not exe:
            continue
        windows = exe.startswith("/mnt/")
        def chemin(p: Path) -> str:
            if not windows:
                return str(p)
            return subprocess.run(["wslpath", "-w", str(p)], capture_output=True, text=True).stdout.strip()
        url = ("file:///" + chemin(source).replace("\\", "/")) if windows else source.as_uri()
        cmd = [exe, "--headless", "--disable-gpu", "--no-pdf-header-footer",
               f"--print-to-pdf={chemin(pdf)}", url]
        try:
            subprocess.run(cmd, capture_output=True, timeout=120)
        except (OSError, subprocess.TimeoutExpired):
            continue
        if pdf.exists() and pdf.stat().st_size > 0:
            return Path(exe).name
    return None


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--auteur", action="append", help="auteur (repetable ; defaut : le groupe)")
    ap.add_argument("--classe", default=CLASSE)
    ap.add_argument("--sans-pdf", action="store_true")
    a = ap.parse_args()

    fichiers = sorted(f for f in DOSSIER.glob("[0-9][0-9]-*.md"))
    if not fichiers:
        print("assembler_rapport : aucun chapitre dans rapport/", file=sys.stderr)
        return 1
    manquantes: list[str] = []
    corps, tous = [], []
    for n, f in enumerate(fichiers):
        code, titres = chapitre(f, n, manquantes)
        corps.append(f'<section class="chapitre">{code}</section>')
        tous.append(titres)
    page = ("<!DOCTYPE html>\n<html lang=\"fr\"><head><meta charset=\"utf-8\">"
            "<title>AI Smart Airport : rapport technique</title>"
            f"<style>{CSS}</style></head><body>\n{couverture(a.auteur or AUTEURS, a.classe)}\n"
            f"{table_des_matieres(tous)}\n" + "\n".join(corps) + "\n</body></html>\n")
    sortie = DOSSIER / "rapport.html"
    sortie.write_text(page, encoding="utf-8", newline="\n")
    print(f"assembler_rapport : {sortie.relative_to(RACINE)} ({len(fichiers)} chapitres, "
          f"{len(page) // 1024} Ko)")
    if manquantes:
        print("  figures introuvables : " + ", ".join(sorted(set(manquantes))), file=sys.stderr)
    if not a.sans_pdf:
        pdf = DOSSIER / "rapport.pdf"
        if pdf.exists():
            pdf.unlink()
        nav = imprimer_pdf(sortie, pdf)
        if nav:
            print(f"assembler_rapport : {pdf.relative_to(RACINE)} ({pdf.stat().st_size // 1024} Ko, "
                  f"imprime par {nav})")
        else:
            print("assembler_rapport : pas de navigateur utilisable pour le PDF ; ouvrir "
                  "rapport.html et l'imprimer en PDF", file=sys.stderr)
            if Path("/proc/sys/fs/binfmt_misc").is_dir() and \
                    not Path("/proc/sys/fs/binfmt_misc/WSLInterop").exists():
                print("  (WSL ne lance plus les programmes Windows : « wsl --shutdown » depuis "
                      "Windows le retablit)", file=sys.stderr)
    return 1 if manquantes else 0


if __name__ == "__main__":
    raise SystemExit(main())

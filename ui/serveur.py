#!/usr/bin/env python3
"""Interface de demonstration : un serveur web local qui lance la demo et la rejoue pas a pas.

    sudo make ui            puis ouvrir http://localhost:8080 dans le navigateur (Windows ou Linux)

Le serveur (bibliotheque standard seulement) :
    - sert la page ui/index.html (carte de l'aeroport, flux des messages, explications) ;
    - lance scripts/run_all.sh sur le scenario choisi et diffuse en direct (Server-Sent Events)
      la sortie du script et les journaux des noeuds au fur et a mesure qu'ils s'ecrivent ;
    - relit une execution terminee (journaux fusionnes par tools/chronologie.py, bilans .md)
      et la rend en JSON : la page la rejoue etape par etape.

Il doit tourner en root pour que la demo soit en SCHED_FIFO (sinon run_all.sh previent et
tourne en SCHED_OTHER). Il n'ecoute que sur 127.0.0.1 : WSL 2 relaie localhost vers Windows.

Export autonome (sans serveur, pour une soutenance hors ligne) :
    python3 ui/serveur.py --exporter results/fin/demo_1 --sortie ui/demo.html

Usage : python3 ui/serveur.py [--port 8080] [--hote 127.0.0.1]
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import subprocess
import sys
import threading
import time
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

RACINE = Path(__file__).resolve().parent.parent
UI = RACINE / "ui"
RESULTATS = RACINE / "results"
sys.path.insert(0, str(RACINE / "tools"))
import chronologie as chrono  # noqa: E402

RE_TRANSIT = re.compile(r"recu (evt-\d+) (\S+) \(transit [\d.]+ ms\)\s*(.*)")
RE_SCENARIO = re.compile(r"injecteur : scenario ([\w-]+)")
STATIQUES = {"/": "index.html", "/index.html": "index.html", "/app.js": "app.js", "/style.css": "style.css"}
TYPES = {".html": "text/html; charset=utf-8", ".js": "text/javascript; charset=utf-8",
         ".css": "text/css; charset=utf-8"}


# ---------------------------------------------------------------------------
# Donnees statiques : scenarios et aeroport
# ---------------------------------------------------------------------------

def lire_csv(f: Path) -> list[dict]:
    if not f.exists():
        return []
    with f.open(encoding="utf-8") as h:
        return list(csv.DictReader(h))


def aeroport(dossier: str) -> dict:
    d = RACINE / dossier
    return {
        "dossier": dossier,
        "vols": lire_csv(d / "vols.csv"),
        "portes": lire_csv(d / "portes.csv"),
        "zones": lire_csv(d / "zones.csv"),
        "aretes": [[r["a"], r["b"], float(r["distance_m"])] for r in lire_csv(d / "graphe.csv")],
    }


def scenario(nom: str) -> dict | None:
    f = RACINE / "scenarios" / f"{nom}.json"
    if not f.is_file() or f.parent != RACINE / "scenarios":
        return None
    sc = json.loads(f.read_text(encoding="utf-8"))
    return {
        "nom": sc.get("nom", nom),
        "description": sc.get("description", ""),
        "debut": sc.get("debut", ""),
        "acceleration": sc.get("acceleration", 60),
        "bus_occupes": sc.get("bus_occupes", ""),
        "donnees": sc.get("donnees", "scenarios/aeroport"),
        "evenements": [{"t": e.get("t"), "type": e.get("type"), "payload": e.get("payload", {})}
                       for e in sc.get("evenements", [])],
    }


def scenarios() -> list[dict]:
    ordre = ["demo_prof", "tu701", "ia_coupee", "trois_vols", "portes_concurrentes"]
    noms = sorted((f.stem for f in (RACINE / "scenarios").glob("*.json")),
                  key=lambda n: (ordre.index(n) if n in ordre else len(ordre), n))
    res = []
    for n in noms:
        s = scenario(n)
        if s:
            res.append({k: s[k] for k in ("nom", "description", "donnees")} |
                       {"nb_evenements": len(s["evenements"])})
    return res


# ---------------------------------------------------------------------------
# Une execution terminee : journaux et bilans
# ---------------------------------------------------------------------------

def dans_resultats(chemin: str) -> Path | None:
    p = (RACINE / chemin).resolve()
    try:
        p.relative_to(RESULTATS.resolve())
    except ValueError:
        return None
    return p if p.is_dir() else None


def executions() -> list[dict]:
    vus = []
    for motif in ("run/*", "fin/demo_*", "m8/*", "m7/*"):
        for d in RESULTATS.glob(motif):
            if d.is_dir() and (d / "injecteur.txt").exists() and any(d.glob("*.log")):
                vus.append(d)
    vus.sort(key=lambda d: (d / "injecteur.txt").stat().st_mtime, reverse=True)
    res = []
    for d in vus:
        m = RE_SCENARIO.search((d / "injecteur.txt").read_text(encoding="utf-8", errors="replace"))
        res.append({"dossier": d.relative_to(RACINE).as_posix(), "scenario": m[1] if m else "?",
                    "date": time.strftime("%d/%m %H:%M", time.localtime((d / "injecteur.txt").stat().st_mtime))})
    return res


def tables_md(texte: str, titre: str) -> list[dict]:
    """Lignes du premier tableau Markdown qui suit le titre '### titre'."""
    lignes = texte.splitlines()
    for i, l in enumerate(lignes):
        if l.strip().lower() == f"### {titre}".lower():
            bloc = []
            for l2 in lignes[i + 1:]:
                if l2.startswith("|"):
                    bloc.append([c.strip() for c in l2.strip().strip("|").split("|")])
                elif bloc:
                    break
            if len(bloc) >= 2:
                return [dict(zip(bloc[0], r)) for r in bloc[2:]]
    return []


def execution(d: Path) -> dict:
    lignes = chrono.charger(d)
    envois = [l for l in lignes if l.noeud == "SIM"]
    t0 = envois[0].t if envois else (lignes[0].t if lignes else 0)

    # Decisions : la ligne JSON de T8 donne tout le payload (marge, porte de depart...).
    payloads = []
    for f in sorted(d.glob("*.log")):
        for l in f.read_text(encoding="utf-8", errors="replace").splitlines():
            i = l.find('{"id"')
            if i >= 0 and '"DECISION"' in l:
                try:
                    payloads.append(json.loads(l[i:]))
                except ValueError:
                    pass
    decisions = []
    for k, c in enumerate(chrono.chaines(lignes)):
        p = payloads[k]["payload"] if k < len(payloads) else {}
        decisions.append({**c, "t": (c["t"] - t0) / 1e6, "t_evt": (c["t_evt"] - t0) / 1e6,
                          "marge_min": p.get("marge_min"), "porte_depart": p.get("porte_depart"),
                          "attente_ia_ms": p.get("attente_ia_ms")})

    # Detail de chaque evenement d'entree (vol, retard, porte, zone...).
    entrees = {}
    for l in lignes:
        m = RE_TRANSIT.search(l.texte) if l.tache == "T0" else None
        if m:
            entrees[m[1]] = {"type": m[2], "detail": m[3]}

    taches, groupes, resume = [], [], {}
    for f in sorted(d.glob("*.md")):
        if f.name in ("chronologie.md", "questions.md"):
            continue
        t = f.read_text(encoding="utf-8", errors="replace")
        taches += tables_md(t, "Taches")
        groupes += tables_md(t, "Groupes en correspondance")
        for cle, motif in (("correspondances", r"Correspondances tenues : (\d+) / (\d+)"),
                           ("bus", r"Bus libres : (\d+) / (\d+)"),
                           ("portes", r"Etat final des portes : (.*)\.")):
            m = re.search(motif, t)
            if m:
                resume[cle] = m.groups()
    vus, uniques = set(), []
    for t in taches:                       # T9 existe dans chaque processus : on les garde tous
        cle = (t.get("Tâche"), t.get("Nœud"))
        if cle not in vus:
            vus.add(cle)
            uniques.append(t)

    inj = (d / "injecteur.txt").read_text(encoding="utf-8", errors="replace") \
        if (d / "injecteur.txt").exists() else ""
    m = RE_SCENARIO.search(inj)
    nom = m[1] if m else "?"
    sc = scenario(nom) or {"nom": nom, "description": "", "donnees": "scenarios/aeroport", "evenements": []}
    b = (d / "b.txt").read_text(encoding="utf-8", errors="replace").splitlines() \
        if (d / "b.txt").exists() else []
    codes = (d / "codes.txt").read_text(encoding="utf-8").strip() if (d / "codes.txt").exists() else ""
    entete = []
    for f in sorted(d.glob("*.log")):
        entete += [l for l in f.read_text(encoding="utf-8", errors="replace").splitlines()[:3]
                   if l.startswith("airport :")]
    return {
        "dossier": d.relative_to(RACINE).as_posix(),
        "scenario": sc,
        "aeroport": aeroport(sc["donnees"]),
        "processus": "un" if (d / "all.log").exists() else "reparti",
        "temps_reel": all("SCHED_FIFO" in l for l in entete if "role" in l) and bool(entete),
        "ia_coupee": not any(" risque " in l for l in b),
        "entete": entete,
        "lignes": [{"t": (l.t - t0) / 1e6, "sc": l.sc, "noeud": l.noeud, "tache": l.tache, "texte": l.texte}
                   for l in lignes],
        "entrees": entrees,
        "decisions": decisions,
        "taches": uniques,
        "groupes": groupes,
        "resume": resume,
        "ia": b,
        "codes": codes,
    }


# ---------------------------------------------------------------------------
# Lancement d'une demo et diffusion en direct
# ---------------------------------------------------------------------------

class Lancement:
    """Une seule demo a la fois. Les evenements (console, journal, fin) s'accumulent dans une
    liste ; chaque client SSE la lit depuis l'indice qu'il a deja recu."""

    def __init__(self):
        self.verrou = threading.Lock()
        self.evenements: list[dict] = []
        self.numero = 0
        self.actif = False

    def ajouter(self, e: dict):
        with self.verrou:
            self.evenements.append(e)

    def lire(self, depuis: int) -> tuple[list[dict], bool]:
        with self.verrou:
            return self.evenements[depuis:], self.actif

    def demarrer(self, nom: str, ia_coupee: bool, un_processus: bool) -> tuple[bool, str]:
        if scenario(nom) is None:
            return False, f"scenario inconnu : {nom}"
        with self.verrou:
            if self.actif:
                return False, "une demonstration est deja en cours"
            self.actif = True
            self.numero += 1
            self.evenements = []
        sortie = f"results/run/{nom}"
        cmd = ["bash", "scripts/run_all.sh", nom, "--sortie", sortie]
        if ia_coupee:
            cmd.append("--ia-coupee")
        if un_processus:
            cmd.append("--un-processus")
        threading.Thread(target=self._executer, args=(cmd, RACINE / sortie), daemon=True).start()
        return True, sortie

    def _executer(self, cmd: list[str], sortie: Path):
        self.ajouter({"type": "debut", "commande": " ".join(cmd)})
        fin = threading.Event()
        debut = time.time()
        suivi = threading.Thread(target=self._suivre, args=(sortie, fin, debut), daemon=True)
        try:
            p = subprocess.Popen(cmd, cwd=RACINE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                 text=True, encoding="utf-8", errors="replace", bufsize=1)
            suivi.start()
            for ligne in p.stdout:
                self.ajouter({"type": "console", "texte": ligne.rstrip("\n")})
            code = p.wait()
        except OSError as e:
            self.ajouter({"type": "console", "texte": f"lancement impossible : {e}"})
            code = 1
        fin.set()
        if suivi.is_alive():
            suivi.join(timeout=2)
        self.ajouter({"type": "fin", "code": code,
                      "dossier": sortie.relative_to(RACINE).as_posix() if sortie.exists() else None})
        with self.verrou:
            self.actif = False

    def _suivre(self, sortie: Path, fin: threading.Event, debut: float):
        """Relaie les lignes des journaux au fur et a mesure (T9 les vide toutes les secondes).
        Les fichiers plus anciens que le lancement viennent de l'execution precedente : ignores."""
        positions: dict[str, int] = {}
        time.sleep(0.3)                       # run_all.sh efface puis recree le dossier
        while True:
            termine = fin.is_set()
            for f in sorted(sortie.glob("*.log")) + sorted(sortie.glob("*.txt")):
                if f.name == "codes.txt":
                    continue
                try:
                    if f.stat().st_mtime < debut - 1:
                        continue
                    with f.open("rb") as h:
                        h.seek(positions.get(f.name, 0))
                        bloc = h.read()
                except OSError:
                    continue
                complet = bloc.rfind(b"\n") + 1          # lignes completes seulement
                positions[f.name] = positions.get(f.name, 0) + complet
                for l in bloc[:complet].decode("utf-8", errors="replace").splitlines():
                    m = chrono.RE_JOURNAL.match(l)
                    if m and not m["txt"].startswith("{"):
                        self.ajouter({"type": "journal", "fichier": f.stem, "sc": m["sc"],
                                      "tache": m["tache"], "texte": m["txt"]})
                    elif f.suffix == ".txt" and l.strip():
                        self.ajouter({"type": "journal", "fichier": f.stem, "sc": "", "tache": "",
                                      "texte": l.strip()})
            if termine:
                return
            time.sleep(0.2)


LANCEMENT = Lancement()


# ---------------------------------------------------------------------------
# Serveur HTTP
# ---------------------------------------------------------------------------

class Gestionnaire(BaseHTTPRequestHandler):
    server_version = "SmartAirportUI/1.0"

    def log_message(self, fmt, *args):       # pas de journal par requete
        pass

    def _json(self, obj, code=HTTPStatus.OK):
        corps = json.dumps(obj, ensure_ascii=False).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(corps)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(corps)

    def _fichier(self, nom: str):
        f = UI / nom
        corps = f.read_bytes()
        self.send_response(HTTPStatus.OK)
        self.send_header("Content-Type", TYPES.get(f.suffix, "application/octet-stream"))
        self.send_header("Content-Length", str(len(corps)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(corps)

    def do_GET(self):
        u = urlparse(self.path)
        q = parse_qs(u.query)
        if u.path in STATIQUES:
            return self._fichier(STATIQUES[u.path])
        if u.path == "/api/etat":
            import os
            return self._json({"root": os.geteuid() == 0, "en_cours": LANCEMENT.lire(0)[1]})
        if u.path == "/api/scenarios":
            return self._json(scenarios())
        if u.path == "/api/scenario":
            s = scenario(q.get("nom", [""])[0])
            if not s:
                return self._json({"erreur": "scenario inconnu"}, HTTPStatus.NOT_FOUND)
            return self._json(s | {"aeroport": aeroport(s["donnees"])})
        if u.path == "/api/executions":
            return self._json(executions())
        if u.path == "/api/execution":
            d = dans_resultats(q.get("dossier", [""])[0])
            if not d:
                return self._json({"erreur": "dossier introuvable"}, HTTPStatus.NOT_FOUND)
            return self._json(execution(d))
        if u.path == "/api/flux":
            return self._flux(int(q.get("depuis", ["0"])[0] or 0))
        self.send_error(HTTPStatus.NOT_FOUND)

    def do_POST(self):
        u = urlparse(self.path)
        if u.path != "/api/lancer":
            return self.send_error(HTTPStatus.NOT_FOUND)
        n = int(self.headers.get("Content-Length", 0) or 0)
        try:
            req = json.loads(self.rfile.read(n) or b"{}")
        except ValueError:
            return self._json({"erreur": "requete invalide"}, HTTPStatus.BAD_REQUEST)
        ok, info = LANCEMENT.demarrer(str(req.get("scenario", "")), bool(req.get("ia_coupee")),
                                      bool(req.get("un_processus")))
        if not ok:
            return self._json({"erreur": info}, HTTPStatus.CONFLICT)
        return self._json({"sortie": info})

    def _flux(self, depuis: int):
        self.send_response(HTTPStatus.OK)
        self.send_header("Content-Type", "text/event-stream; charset=utf-8")
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        i = depuis
        try:
            while True:
                nouveaux, actif = LANCEMENT.lire(i)
                for e in nouveaux:
                    self.wfile.write(f"data: {json.dumps(e, ensure_ascii=False)}\n\n".encode("utf-8"))
                    i += 1
                self.wfile.flush()
                if not actif and any(e["type"] == "fin" for e in nouveaux):
                    return
                if not actif and not nouveaux:
                    self.wfile.write(b": repos\n\n")
                    self.wfile.flush()
                    time.sleep(1)
                    if not LANCEMENT.lire(i)[1]:
                        return
                time.sleep(0.15)
        except (BrokenPipeError, ConnectionResetError):
            return


def exporter(dossier: str, sortie: str) -> int:
    d = dans_resultats(dossier)
    if not d:
        print(f"serveur : {dossier} n'est pas une execution de results/", file=sys.stderr)
        return 1
    donnees = json.dumps(execution(d), ensure_ascii=False).replace("</", "<\\/")
    page = (UI / "index.html").read_text(encoding="utf-8")
    page = page.replace('<link rel="stylesheet" href="style.css">',
                        f"<style>{(UI / 'style.css').read_text(encoding='utf-8')}</style>")
    page = page.replace('<script src="app.js"></script>',
                        f"<script>window.DONNEES_EXPORT = {donnees};</script>\n"
                        f"<script>{(UI / 'app.js').read_text(encoding='utf-8')}</script>")
    Path(sortie).write_text(page, encoding="utf-8", newline="\n")
    print(f"serveur : {sortie} ({len(page) // 1024} Ko), execution {d.relative_to(RACINE).as_posix()}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--port", type=int, default=8080)
    ap.add_argument("--hote", default="127.0.0.1")
    ap.add_argument("--exporter", metavar="DOSSIER", help="ecrit une page autonome de cette execution")
    ap.add_argument("--sortie", default="ui/demo.html")
    a = ap.parse_args()
    if a.exporter:
        return exporter(a.exporter, a.sortie)
    import os
    if os.geteuid() != 0:
        print("ui : pas root, la demo tournera en SCHED_OTHER (lancer avec sudo pour le temps reel)")
    srv = ThreadingHTTPServer((a.hote, a.port), Gestionnaire)
    srv.daemon_threads = True
    print(f"ui : interface sur http://localhost:{a.port}  (Ctrl+C pour arreter)")
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

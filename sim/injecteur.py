#!/usr/bin/env python3
"""Injecteur de scenarios : rejoue un fichier JSON en temps accelere et envoie
chaque evenement au programme airport, une ligne JSON par message, sur TCP.

Horloge du scenario : les evenements sont dates en heure de l'aeroport ("10:05:00").
Avec une acceleration de 60, une minute de scenario dure une seconde reelle.

Chaque envoi vise une date absolue calculee depuis le depart (depart + ecart / acceleration),
comme clock_nanosleep avec TIMER_ABSTIME en C : les retards ne s'accumulent pas.

t_mono_ns est lu sur time.monotonic_ns(), c'est-a-dire CLOCK_MONOTONIC sous Linux :
le programme C peut donc calculer le temps de transit sur la meme machine.

Usage :
    python3 sim/injecteur.py scenarios/tu701.json [--hote 127.0.0.1] [--port 5000]
                                                  [--acceleration 60] [--a-blanc]
"""
from __future__ import annotations

import argparse
import json
import socket
import sys
import time
from pathlib import Path

TYPES = {
    "FLIGHT_DELAY", "GATE_DOWN", "GATE_RELEASE", "QUEUE_LEVEL", "EVENT", "PREDICT_REQ",
    "RISK", "GATE_REQ", "GATE_ACK", "GROUP_REQ", "DECISION", "PING", "PONG",
}
NOEUDS = {"A", "B", "C", "D"}
LIGNE_MAX = 1024     # MSG_LIGNE_MAX dans common/protocole.h
TEXTE_MAX = 47       # MSG_TEXTE_MAX - 1 : octets utiles d'une valeur texte
CHAMPS_MAX = 16      # MSG_CHAMPS_MAX


class ScenarioInvalide(Exception):
    pass


def secondes(hms: str) -> int:
    """'hh:mm' ou 'hh:mm:ss' -> secondes depuis minuit."""
    morceaux = hms.split(":")
    if len(morceaux) not in (2, 3) or not all(m.isdigit() for m in morceaux):
        raise ScenarioInvalide(f"heure invalide : {hms!r}")
    h, m, s = (int(x) for x in (morceaux + ["0"])[:3])
    if m > 59 or s > 59:
        raise ScenarioInvalide(f"heure invalide : {hms!r}")
    return h * 3600 + m * 60 + s


def hms(sec: int) -> str:
    return f"{sec // 3600:02d}:{sec // 60 % 60:02d}:{sec % 60:02d}"


def charger(chemin: Path) -> dict:
    """Lit et verifie le scenario ; trie les evenements par heure (tri stable)."""
    with chemin.open(encoding="utf-8") as f:
        sc = json.load(f)
    for cle in ("nom", "debut", "evenements"):
        if cle not in sc:
            raise ScenarioInvalide(f"champ manquant : {cle}")
    debut = secondes(sc["debut"])
    for i, ev in enumerate(sc["evenements"], 1):
        where = f"evenement {i}"
        if ev.get("type") not in TYPES:
            raise ScenarioInvalide(f"{where} : type inconnu {ev.get('type')!r}")
        if ev.get("destination") not in NOEUDS:
            raise ScenarioInvalide(f"{where} : destination invalide {ev.get('destination')!r}")
        ev["_t"] = secondes(ev.get("t", ""))
        if ev["_t"] < debut:
            raise ScenarioInvalide(f"{where} : {ev['t']} est avant le debut {sc['debut']}")
        payload = ev.get("payload", {})
        if not isinstance(payload, dict) or len(payload) > CHAMPS_MAX:
            raise ScenarioInvalide(f"{where} : payload doit etre un objet de {CHAMPS_MAX} champs max")
        for cle, val in payload.items():
            if isinstance(val, (dict, list)) or val is None:
                raise ScenarioInvalide(f"{where} : payload.{cle} doit etre texte, nombre ou booleen")
            if isinstance(val, str) and len(val.encode("utf-8")) > TEXTE_MAX:
                raise ScenarioInvalide(f"{where} : payload.{cle} depasse {TEXTE_MAX} octets")
    sc["evenements"].sort(key=lambda e: e["_t"])
    return sc


def message(numero: int, ev: dict) -> dict:
    # Ordre des champs identique a msg_vers_json() en C.
    return {
        "id": f"evt-{numero:04d}",
        "type": ev["type"],
        "origine": "SIM",
        "destination": ev["destination"],
        "t_scenario": hms(ev["_t"]),
        "t_mono_ns": 0,                # rempli juste avant l'envoi
        "payload": ev.get("payload", {}),
    }


def connecter(hote: str, port: int, attente_s: float = 5.0) -> socket.socket:
    """Se connecte, en reessayant le temps que le programme airport demarre."""
    limite = time.monotonic() + attente_s
    while True:
        try:
            s = socket.create_connection((hote, port), timeout=2.0)
            s.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
            return s
        except OSError as e:
            if time.monotonic() >= limite:
                raise ConnectionError(f"airport injoignable sur {hote}:{port} ({e})") from e
            time.sleep(0.1)


def attendre_jusqu_a(cible_ns: int) -> None:
    """Dort jusqu'a une date absolue de l'horloge monotone."""
    while True:
        reste = cible_ns - time.monotonic_ns()
        if reste <= 0:
            return
        time.sleep(reste / 1e9)


def main() -> int:
    p = argparse.ArgumentParser(description="Rejoue un scenario vers le programme airport.")
    p.add_argument("scenario", type=Path)
    p.add_argument("--hote", default="127.0.0.1")
    p.add_argument("--port", type=int, default=5000)
    p.add_argument("--acceleration", type=float,
                   help="secondes de scenario par seconde reelle (60 : 1 min = 1 s)")
    p.add_argument("--a-blanc", action="store_true",
                   help="affiche les messages sans les envoyer ni attendre")
    args = p.parse_args()

    try:
        sc = charger(args.scenario)
    except (OSError, json.JSONDecodeError, ScenarioInvalide) as e:
        print(f"injecteur : scenario invalide : {e}", file=sys.stderr)
        return 1

    acceleration = args.acceleration or sc.get("acceleration", 60)
    if acceleration <= 0:
        print("injecteur : l'acceleration doit etre positive", file=sys.stderr)
        return 1
    debut = secondes(sc["debut"])
    evenements = sc["evenements"]
    print(f"injecteur : scenario {sc['nom']}, {len(evenements)} evenement(s), "
          f"debut {hms(debut)}, acceleration x{acceleration:g}")

    sock = None
    if not args.a_blanc:
        try:
            sock = connecter(args.hote, args.port)
        except ConnectionError as e:
            print(f"injecteur : {e}", file=sys.stderr)
            return 1

    depart_ns = time.monotonic_ns()
    retard_max_ms = 0.0
    try:
        for n, ev in enumerate(evenements, 1):
            msg = message(n, ev)
            cible_ns = depart_ns + int((ev["_t"] - debut) / acceleration * 1e9)
            if not args.a_blanc:
                attendre_jusqu_a(cible_ns)
            msg["t_mono_ns"] = time.monotonic_ns()
            ligne = json.dumps(msg, ensure_ascii=False, separators=(",", ":"))
            if len(ligne.encode("utf-8")) + 1 > LIGNE_MAX:
                print(f"injecteur : {msg['id']} depasse {LIGNE_MAX} octets", file=sys.stderr)
                return 1
            retard_ms = 0.0 if args.a_blanc else (msg["t_mono_ns"] - cible_ns) / 1e6
            retard_max_ms = max(retard_max_ms, retard_ms)
            if sock:
                sock.sendall((ligne + "\n").encode("utf-8"))
            print(f"[{msg['t_scenario']}] envoye {msg['id']} {msg['type']:<12} -> {msg['destination']}"
                  f"  (retard d'envoi {retard_ms:.3f} ms, t_mono_ns {msg['t_mono_ns']})")
    except OSError as e:
        print(f"injecteur : envoi interrompu : {e}", file=sys.stderr)
        return 1
    finally:
        if sock:
            sock.close()

    print(f"injecteur : termine, retard d'envoi max {retard_max_ms:.3f} ms")
    return 0


if __name__ == "__main__":
    sys.exit(main())

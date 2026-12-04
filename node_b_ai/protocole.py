"""Format des messages cote Python : meme contrat que common/protocole.h.

Une ligne JSON par message ; sept champs obligatoires ; payload a un seul niveau
(texte de 47 octets max, nombre ou booleen, 16 champs max) ; 1 024 octets par ligne.
"""
from __future__ import annotations

import json
import socket
import time

TYPES = {
    "FLIGHT_DELAY", "GATE_DOWN", "GATE_RELEASE", "QUEUE_LEVEL", "EVENT", "PREDICT_REQ",
    "RISK", "GATE_REQ", "GATE_ACK", "GROUP_REQ", "DECISION", "PING", "PONG",
}
CHAMPS = ("id", "type", "origine", "destination", "t_scenario", "t_mono_ns", "payload")
LIGNE_MAX = 1024
TEXTE_MAX = 47
CHAMPS_MAX = 16


class MessageInvalide(ValueError):
    pass


def creer(id_: str, type_: str, origine: str, destination: str, t_scenario: str, payload: dict) -> dict:
    return {"id": id_, "type": type_, "origine": origine, "destination": destination,
            "t_scenario": t_scenario, "t_mono_ns": 0, "payload": payload}


def encoder(msg: dict) -> bytes:
    """Horodate le message (CLOCK_MONOTONIC) et renvoie la ligne a envoyer."""
    msg["t_mono_ns"] = time.monotonic_ns()
    ligne = json.dumps(msg, ensure_ascii=False, separators=(",", ":")) + "\n"
    donnees = ligne.encode("utf-8")
    if len(donnees) > LIGNE_MAX:
        raise MessageInvalide(f"ligne de {len(donnees)} octets > {LIGNE_MAX}")
    return donnees


def decoder(ligne: str) -> dict:
    try:
        msg = json.loads(ligne)
    except json.JSONDecodeError as e:
        raise MessageInvalide(f"JSON invalide : {e.msg}") from e
    if not isinstance(msg, dict) or set(msg) != set(CHAMPS):
        raise MessageInvalide("champs attendus : " + ", ".join(CHAMPS))
    if msg["type"] not in TYPES:
        raise MessageInvalide(f"type inconnu : {msg['type']}")
    if not isinstance(msg["t_mono_ns"], int):
        raise MessageInvalide("t_mono_ns doit etre un entier")
    p = msg["payload"]
    if not isinstance(p, dict) or len(p) > CHAMPS_MAX:
        raise MessageInvalide(f"payload : objet de {CHAMPS_MAX} champs max")
    for cle, val in p.items():
        if isinstance(val, (dict, list)) or val is None:
            raise MessageInvalide(f"payload.{cle} : texte, nombre ou booleen")
        if isinstance(val, str) and len(val.encode("utf-8")) > TEXTE_MAX:
            raise MessageInvalide(f"payload.{cle} : texte > {TEXTE_MAX} octets")
    return msg


def lignes(sock: socket.socket):
    """Decoupe le flux TCP en lignes (un flux TCP ne respecte pas les frontieres d'envoi)."""
    tampon = b""
    while True:
        bloc = sock.recv(4096)
        if not bloc:
            if tampon.strip():
                yield tampon.decode("utf-8", "replace")
            return
        tampon += bloc
        while b"\n" in tampon:
            ligne, tampon = tampon.split(b"\n", 1)
            if len(ligne) + 1 > LIGNE_MAX:
                raise MessageInvalide("ligne trop longue")
            yield ligne.decode("utf-8", "replace").rstrip("\r")
        if len(tampon) > LIGNE_MAX:
            raise MessageInvalide("ligne trop longue")

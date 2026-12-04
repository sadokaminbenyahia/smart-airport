#!/usr/bin/env python3
"""Teste le noeud B comme le fera le noeud C : PREDICT_REQ -> RISK.

1. TU701 : le risque doit etre eleve (autour de 0,85) et la reponse arriver en quelques ms.
2. 200 requetes une par une : aller-retour et temps d'inference (mediane, 99e centile).
3. Rafale de 40 requetes envoyees d'un coup : le tampon borne refuse ce qu'il ne peut pas
   garder ("file pleine") au lieu de faire attendre ; on mesure l'attente dans la file.
4. Requete incomplete : B repond une erreur, sans s'arreter.

Code de sortie 0 si TU701 est jugee prioritaire avec un risque entre 0,75 et 0,95.
Usage : python node_b_ai/client_test.py [--hote 127.0.0.1] [--port 5001]
"""
from __future__ import annotations

import argparse
import socket
import sys
import time

import numpy as np

import protocole as proto

TU701 = {"vol": "TU701", "retard_min": 20, "correspondances": 35, "marge_min": 35,
         "distance_m": 450, "attente_securite_min": 12, "heure": 10.67}


class Client:
    def __init__(self, hote: str, port: int):
        self.sock = socket.create_connection((hote, port), timeout=5)
        self.sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        self.flux = proto.lignes(self.sock)
        self.n = 0

    def requete(self, payload: dict) -> dict:
        self.n += 1
        return proto.creer(f"req-{self.n:04d}", "PREDICT_REQ", "C", "B", "10:05:00", payload)

    def envoyer(self, msg: dict) -> int:
        donnees = proto.encoder(msg)
        self.sock.sendall(donnees)
        return msg["t_mono_ns"]

    def recevoir(self) -> tuple[dict, int]:
        rep = proto.decoder(next(self.flux))
        return rep, time.monotonic_ns()

    def demander(self, payload: dict) -> tuple[dict, float]:
        t_envoi = self.envoyer(self.requete(payload))
        rep, t_recu = self.recevoir()
        return rep, (t_recu - t_envoi) / 1e6


def stats(valeurs) -> str:
    v = np.asarray(valeurs)
    return f"mediane {np.median(v):.3f} ms, 99e centile {np.percentile(v, 99):.3f} ms, max {v.max():.3f} ms"


def situation_aleatoire(rng: np.random.Generator, i: int) -> dict:
    return {"vol": f"TU{800 + i % 200}", "retard_min": int(rng.integers(0, 90)),
            "correspondances": int(rng.integers(5, 81)), "marge_min": int(rng.integers(5, 140)),
            "distance_m": int(rng.integers(10, 150)) * 10, "attente_securite_min": float(rng.uniform(0, 40)),
            "heure": float(rng.uniform(5, 23.5))}


def main() -> int:
    p = argparse.ArgumentParser(description="Client de test du noeud B.")
    p.add_argument("--hote", default="127.0.0.1")
    p.add_argument("--port", type=int, default=5001)
    args = p.parse_args()

    limite = time.monotonic() + 10
    while True:
        try:
            c = Client(args.hote, args.port)
            break
        except OSError:
            if time.monotonic() > limite:
                print("client : noeud B injoignable", file=sys.stderr)
                return 1
            time.sleep(0.2)

    print("[1] PREDICT_REQ pour TU701")
    rep, aller_retour = c.demander(TU701)
    r = rep["payload"]
    print(f"  {rep['id']} : risque {r['risque']:.3f}, prioritaire {r['prioritaire']} (seuil {r['seuil']}), "
          f"inference {r['inference_ms']:.3f} ms, attente {r['attente_ms']:.3f} ms, "
          f"aller-retour {aller_retour:.3f} ms")
    succes = r["prioritaire"] and 0.75 <= r["risque"] <= 0.95

    print("[2] 200 requetes une par une")
    rng = np.random.default_rng(3)
    allers, infs = [], []
    for i in range(200):
        rep, ar = c.demander(situation_aleatoire(rng, i))
        allers.append(ar)
        infs.append(rep["payload"]["inference_ms"])
    print(f"  aller-retour : {stats(allers)}")
    print(f"  inference    : {stats(infs)}")

    print("[3] Rafale de 40 requetes envoyees d'un coup")
    for i in range(40):
        c.envoyer(c.requete(situation_aleatoire(rng, i)))
    reponses = [c.recevoir()[0]["payload"] for _ in range(40)]
    servies = [x for x in reponses if "risque" in x]
    refusees = [x for x in reponses if x.get("erreur") == "file pleine"]
    print(f"  {len(servies)} servies, {len(refusees)} refusees (file pleine), "
          f"attente max dans la file {max(x['attente_ms'] for x in servies):.3f} ms")

    print("[4] Requete incomplete")
    rep, _ = c.demander({"vol": "TU999", "retard_min": 10})
    print(f"  erreur renvoyee : {rep['payload'].get('erreur')}")

    c.sock.close()
    print(f"\nTU701 {'jugee prioritaire avec un risque eleve : OK' if succes else ': ECHEC'}")
    return 0 if succes else 1


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Noeud B : serveur d'inference du risque de correspondance manquee (tache T3).

Recoit des PREDICT_REQ sur TCP et repond RISK sur la meme connexion.

Organisation (chapitre 5, producteur / consommateur) :

    thread recepteur (un par connexion)  --deposer-->  tampon borne  --retirer-->  thread d'inference
                                                       (N cases)

Le tampon borne est protege comme dans le cours :
    vides  = Semaphore(N)   cases libres     -> le producteur fait P(vides)
    pleins = Semaphore(0)   cases occupees   -> le consommateur fait P(pleins)
    mutex  = Lock()         acces aux indices de lecture et d'ecriture

Le producteur ne bloque jamais : si le tampon est plein (P(vides) non bloquant echoue),
il repond tout de suite RISK avec une erreur. Le noeud C n'attend donc pas son delai de
200 ms pour rien : il applique sa regle de repli.

Le serveur est un CONSEIL, pas une garantie : threads Python sans priorite temps reel, et
le GIL n'execute qu'un thread a la fois. La deadline de bout en bout est tenue par le noeud C
(sem_timedwait de 200 ms puis regle de repli), jamais par ce serveur.

Usage : python node_b_ai/server.py [--port 5001] [--modele cloud/model.joblib] [--cases 16] [--verbeux]
                                   [--muet]   (recoit sans jamais repondre : scenario ia_coupee)
                                   [--lent MS] (M6 : chaque inference dure MS millisecondes de plus)
"""
from __future__ import annotations

import argparse
import signal
import socket
import sys
import threading
import time
from pathlib import Path

import joblib
import numpy as np

import protocole as proto

RACINE = Path(__file__).resolve().parent.parent


class TamponBorne:
    """Tampon circulaire de N cases, producteur / consommateur par semaphores (ch. 5)."""

    def __init__(self, n: int):
        self.cases = [None] * n
        self.n = n
        self.ecriture = 0
        self.lecture = 0
        self.vides = threading.Semaphore(n)
        self.pleins = threading.Semaphore(0)
        self.mutex = threading.Lock()

    def deposer(self, element) -> bool:
        """P(vides) sans attendre ; renvoie False si le tampon est plein."""
        if not self.vides.acquire(blocking=False):
            return False
        with self.mutex:
            self.cases[self.ecriture] = element
            self.ecriture = (self.ecriture + 1) % self.n
        self.pleins.release()                       # V(pleins)
        return True

    def retirer(self, delai: float | None = None):
        """P(pleins) ; renvoie None si rien n'arrive avant le delai."""
        if not self.pleins.acquire(timeout=delai):
            return None
        with self.mutex:
            element = self.cases[self.lecture]
            self.cases[self.lecture] = None
            self.lecture = (self.lecture + 1) % self.n
        self.vides.release()                        # V(vides)
        return element


class Connexion:
    """Une connexion cliente ; plusieurs threads peuvent y ecrire, d'ou le verrou."""

    def __init__(self, sock: socket.socket, pair: str):
        self.sock = sock
        self.pair = pair
        self.verrou = threading.Lock()

    def envoyer(self, msg: dict) -> None:
        with self.verrou:
            self.sock.sendall(proto.encoder(msg))


class Serveur:
    def __init__(self, chemin_modele: Path, cases: int, verbeux: bool, muet: bool = False,
                 lent_ms: float = 0.0):
        paquet = joblib.load(chemin_modele)
        self.modele = paquet["modele"]
        self.variables = paquet["variables"]
        self.seuil = float(paquet["seuil"])
        self.nom = paquet["nom"]
        self.tampon = TamponBorne(cases)
        self.verbeux = verbeux
        self.muet = muet
        self.lent_s = lent_ms / 1000.0
        self.ignorees = 0
        self.arret = threading.Event()
        self.stats_lock = threading.Lock()
        self.inferences: list[float] = []
        self.refus_plein = 0
        self.erreurs = 0
        # Echauffement : le premier appel est plus lent (allocation, caches).
        x = np.zeros((1, len(self.variables)))
        for _ in range(20):
            self.modele.predict_proba(x)

    # ---------- reponses ----------

    def reponse(self, req: dict, payload: dict) -> dict:
        id_req = str(req.get("id", "?"))
        return proto.creer(f"risk-{id_req}"[:23], "RISK", "B", str(req.get("origine", "C")),
                           str(req.get("t_scenario", "00:00:00")),
                           {"requete": id_req[:47], **payload})

    def repondre_erreur(self, conn: Connexion, req: dict, erreur: str) -> None:
        with self.stats_lock:
            self.erreurs += 1
        vol = req.get("payload", {}).get("vol", "?")
        try:
            conn.envoyer(self.reponse(req, {"vol": str(vol)[:47], "erreur": erreur[:47]}))
        except OSError:
            pass

    # ---------- producteur : un thread par connexion ----------

    def recepteur(self, conn: Connexion) -> None:
        try:
            for ligne in proto.lignes(conn.sock):
                t_recu = time.monotonic_ns()
                if not ligne.strip():
                    continue
                try:
                    req = proto.decoder(ligne)
                except proto.MessageInvalide as e:
                    print(f"B : message rejete de {conn.pair} : {e}", flush=True)
                    continue
                if self.muet:                       # IA coupee : la requete se perd
                    with self.stats_lock:
                        self.ignorees += 1
                    continue
                if req["type"] != "PREDICT_REQ":
                    self.repondre_erreur(conn, req, f"type {req['type']} non traite par B")
                    continue
                if not self.tampon.deposer((conn, req, t_recu)):
                    with self.stats_lock:
                        self.refus_plein += 1
                    self.repondre_erreur(conn, req, "file pleine")
        except (OSError, proto.MessageInvalide) as e:
            print(f"B : connexion {conn.pair} interrompue : {e}", flush=True)
        finally:
            conn.sock.close()
            if self.verbeux:
                print(f"B : {conn.pair} deconnecte", flush=True)

    # ---------- consommateur : le thread d'inference ----------

    def inference(self) -> None:
        while not self.arret.is_set():
            element = self.tampon.retirer(delai=0.2)
            if element is None:
                continue
            conn, req, t_recu = element
            p = req["payload"]
            manquantes = [v for v in self.variables if not isinstance(p.get(v), (int, float))
                          or isinstance(p.get(v), bool)]
            if manquantes:
                self.repondre_erreur(conn, req, "variable absente : " + manquantes[0])
                continue

            x = np.array([[float(p[v]) for v in self.variables]])
            t_debut = time.monotonic_ns()
            risque = float(self.modele.predict_proba(x)[0, 1])
            if self.lent_s > 0:                     # IA lente : modele trop gros, machine chargee
                time.sleep(self.lent_s)
            t_fin = time.monotonic_ns()

            inference_ms = (t_fin - t_debut) / 1e6
            attente_ms = (t_debut - t_recu) / 1e6
            rep = self.reponse(req, {
                "vol": str(p.get("vol", "?"))[:47],
                "risque": round(risque, 4),
                "prioritaire": risque >= self.seuil,
                "seuil": round(self.seuil, 4),
                "inference_ms": round(inference_ms, 3),
                "attente_ms": round(attente_ms, 3),
                "modele": self.nom[:47],
            })
            try:
                conn.envoyer(rep)
            except OSError:
                continue
            with self.stats_lock:
                self.inferences.append(inference_ms)
            if self.verbeux:            # affichage APRES l'envoi : hors du temps mesure
                print(f"B : {req['id']} {p.get('vol', '?')} risque {risque:.3f} "
                      f"({'prioritaire' if risque >= self.seuil else 'normal'}) "
                      f"inference {inference_ms:.3f} ms, attente {attente_ms:.3f} ms", flush=True)

    def bilan(self) -> str:
        with self.stats_lock:
            d = np.array(self.inferences)
            texte = f"B : {len(d)} prediction(s), {self.erreurs} erreur(s) dont {self.refus_plein} file pleine"
            if self.muet:
                texte += f", {self.ignorees} requete(s) ignoree(s) (mode muet)"
            if self.lent_s > 0:
                texte += f", mode lent (+{self.lent_s * 1000:.0f} ms par inference)"
            if len(d):
                texte += (f" ; inference mediane {np.median(d):.3f} ms, "
                          f"99e centile {np.percentile(d, 99):.3f} ms, max {d.max():.3f} ms")
        return texte


def main() -> int:
    p = argparse.ArgumentParser(description="Noeud B : serveur d'inference (T3).")
    p.add_argument("--port", type=int, default=5001)
    p.add_argument("--modele", type=Path, default=RACINE / "cloud" / "model.joblib")
    p.add_argument("--cases", type=int, default=16, help="taille du tampon borne")
    p.add_argument("--verbeux", action="store_true", help="une ligne par prediction")
    p.add_argument("--muet", action="store_true", help="recoit sans repondre (IA coupee)")
    p.add_argument("--lent", type=float, default=0.0, metavar="MS",
                   help="ajoute MS millisecondes a chaque inference (IA lente)")
    args = p.parse_args()

    try:
        serveur = Serveur(args.modele, args.cases, args.verbeux, args.muet, args.lent)
    except (OSError, KeyError) as e:
        print(f"B : modele illisible ({args.modele}) : {e}", file=sys.stderr)
        return 1

    ecoute = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    ecoute.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    try:
        ecoute.bind(("0.0.0.0", args.port))
    except OSError as e:
        print(f"B : port {args.port} indisponible : {e}", file=sys.stderr)
        return 1
    ecoute.listen(8)
    ecoute.settimeout(0.2)

    def arreter(*_):
        serveur.arret.set()
    signal.signal(signal.SIGINT, arreter)
    signal.signal(signal.SIGTERM, arreter)

    consommateur = threading.Thread(target=serveur.inference, name="T3-inference")
    consommateur.start()
    print(f"B : modele {serveur.nom} (seuil {serveur.seuil:.3f}), tampon de {args.cases} cases, "
          f"port {args.port}{', MUET' if args.muet else ''}"
          f"{f', LENT +{args.lent:.0f} ms' if args.lent > 0 else ''}", flush=True)

    while not serveur.arret.is_set():
        try:
            sock, adr = ecoute.accept()
        except socket.timeout:
            continue
        except OSError:
            break
        sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        conn = Connexion(sock, f"{adr[0]}:{adr[1]}")
        if args.verbeux:
            print(f"B : connexion de {conn.pair}", flush=True)
        threading.Thread(target=serveur.recepteur, args=(conn,), name=f"recepteur-{conn.pair}",
                         daemon=True).start()

    ecoute.close()
    consommateur.join()
    print(serveur.bilan(), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())

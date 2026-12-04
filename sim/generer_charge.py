#!/usr/bin/env python3
"""M8 : genere l'aeroport elargi et les scenarios de charge.

L'aeroport de base (scenarios/aeroport) n'a que 3 vols et 5 portes : de quoi raconter TU701,
pas de quoi charger le systeme. Ce script ecrit :

    scenarios/aeroport_charge/  12 vols, 14 portes d'arrivee (jetee C ajoutee : G30 a G38),
                                5 portes de depart, meme zone de securite S1
    scenarios/charge_x1.json    6 vols perturbes en 20 minutes, file mesuree chaque minute
    scenarios/charge_x2.json    les 12 vols, deux fois plus de retards et de pannes,
                                file mesuree toutes les 30 secondes

Tout est deterministe (graine fixe) : relancer le script redonne les memes fichiers.
Les limites du code sont respectees : 16 portes (GATES_MAX), 16 vols suivis par C
(SUIVIS_MAX), 16 groupes chez D (GROUPES_MAX).

La montee en charge au-dela de x2 se fait en rejouant charge_x2 plus vite
(injecteur --acceleration) : meme suite d'evenements, plus serree dans le temps reel.

Usage : python sim/generer_charge.py
"""
from __future__ import annotations

import json
import random
from pathlib import Path

RACINE = Path(__file__).resolve().parent.parent
DONNEES = RACINE / "scenarios" / "aeroport_charge"

PORTES_VOLS = ["G10", "G11", "G12", "G30", "G31", "G32", "G33", "G34", "G35", "G36", "G37", "G38"]
PORTES_LIBRES = ["G15", "G18"]
DEPARTS = ["G20", "G22", "G24", "G26", "G28"]
SUITES = ["TU890", "TU892", "TU894", "TU896", "TU898", "AF1185", "LH1323", "IB3417", "AZ867",
          "TK662", "MS846", "SV390"]


def hm(minutes: int) -> str:
    return f"{minutes // 60:02d}:{minutes % 60:02d}"


def hms(secondes: int) -> str:
    return f"{secondes // 3600:02d}:{secondes // 60 % 60:02d}:{secondes % 60:02d}"


def vols(r: random.Random) -> list[dict]:
    res = []
    for i, porte in enumerate(PORTES_VOLS):
        arrivee = 10 * 60 + 20 + 3 * i                         # 10:20 a 10:53
        res.append({
            "vol": f"TU{711 + i}",
            "arrivee_prevue": hm(arrivee),
            "porte": porte,
            "passagers": r.choice([150, 180, 200, 220, 240]),
            "correspondances": r.randint(8, 40),
            "vol_suivant": SUITES[i],
            "depart_suivant": hm(arrivee + r.randint(55, 120)),
            "porte_depart": DEPARTS[i % len(DEPARTS)],
        })
    return res


def ecrire_donnees(liste: list[dict]) -> None:
    DONNEES.mkdir(parents=True, exist_ok=True)
    cols = ["vol", "arrivee_prevue", "porte", "passagers", "correspondances", "vol_suivant",
            "depart_suivant", "porte_depart"]
    lignes = [",".join(cols)] + [",".join(str(v[c]) for c in cols) for v in liste]
    (DONNEES / "vols.csv").write_text("\n".join(lignes) + "\n", encoding="utf-8", newline="\n")
    portes = ["porte,etat,vol"] + [f"{v['porte']},reservee,{v['vol']}" for v in liste] + \
             [f"{p},libre," for p in PORTES_LIBRES]
    (DONNEES / "portes.csv").write_text("\n".join(portes) + "\n", encoding="utf-8", newline="\n")
    (DONNEES / "zones.csv").write_text("zone,personnes,debit_par_min\nS1,40,10\n", encoding="utf-8", newline="\n")
    aretes = [
        ("G10", "G11", 100), ("G11", "G12", 100), ("G12", "G15", 150), ("G15", "G18", 150),
        ("G10", "H", 350), ("G12", "H", 250), ("G15", "H", 150), ("G18", "H", 300),
        ("H", "S1", 100), ("S1", "G20", 120), ("S1", "G22", 200), ("G20", "G22", 100),
        ("G22", "G24", 120), ("G24", "G26", 120), ("G26", "G28", 120), ("S1", "G26", 250),
        ("H", "G30", 200),
    ] + [(f"G{30 + k}", f"G{31 + k}", 80) for k in range(8)]
    (DONNEES / "graphe.csv").write_text(
        "a,b,distance_m\n" + "\n".join(f"{a},{b},{d}" for a, b, d in aretes) + "\n", encoding="utf-8", newline="\n")
    (DONNEES / "README.md").write_text(
        "# Aéroport élargi (M8)\n\n"
        "Généré par `sim/generer_charge.py` ; ne pas modifier à la main.\n\n"
        "Même plan que `scenarios/aeroport`, plus une jetée C (G30 à G38, reliée au carrefour H) "
        "et deux portes de départ (G26, G28). 12 vols arrivent entre 10:20 et 10:53, chacun avec "
        "un groupe en correspondance. G15 et G18 sont libres au départ.\n\n"
        "| Fichier | Contenu |\n|---|---|\n"
        "| `vols.csv` | 12 vols, TU711 à TU722 |\n"
        "| `portes.csv` | 14 portes d'arrivée, 12 réservées |\n"
        "| `zones.csv` | zone S1, 40 personnes, 10 par minute |\n"
        "| `graphe.csv` | 25 arêtes, en mètres |\n", encoding="utf-8", newline="\n")


def evenement(t: int, type_: str, payload: dict) -> dict:
    dest = "A"
    return {"t": hms(t), "type": type_, "destination": dest, "payload": payload}


def scenario(liste: list[dict], facteur: int, r: random.Random) -> dict:
    """facteur 1 : un vol sur deux ; facteur 2 : tous, deux fois plus de pannes et de mesures."""
    debut, fin = 10 * 3600, 10 * 3600 + 20 * 60
    choisis = liste if facteur == 2 else liste[::2]
    evts = []
    # Un retard annonce pour chaque vol, etale sur les 20 minutes.
    pas = (fin - debut - 120) // len(choisis)
    for k, v in enumerate(choisis):
        t = debut + 60 + k * pas + r.randint(0, 20)
        evts.append(evenement(t, "FLIGHT_DELAY", {
            "vol": v["vol"], "retard_min": r.choice([10, 15, 20, 25, 30, 40]),
            "passagers": v["passagers"], "correspondances": v["correspondances"]}))
    # Revisions d'heure d'arrivee (nouveau retard) pour une partie des vols.
    for v in r.sample(choisis, 2 * facteur):
        t = debut + r.randint(8 * 60, 19 * 60)
        evts.append(evenement(t, "FLIGHT_DELAY", {
            "vol": v["vol"], "retard_min": r.choice([25, 35, 45, 55]),
            "passagers": v["passagers"], "correspondances": v["correspondances"]}))
    # Pannes de porte : l'occupant doit etre reloge (T5, T4, puis C).
    pannes = [("G12", 9 * 60), ("G33", 13 * 60)][:facteur]
    if facteur == 1:
        pannes = [("G12", 9 * 60)] if any(v["porte"] == "G12" for v in choisis) else [("G30", 9 * 60)]
    for porte, dt in pannes:
        evts.append(evenement(debut + dt, "GATE_DOWN", {"porte": porte, "cause": "panne"}))
    # Portes reparees : elles redeviennent attribuables.
    for k, (porte, _) in enumerate(pannes):
        evts.append(evenement(debut + (15 + 2 * k) * 60, "GATE_RELEASE",
                              {"porte": porte, "cause": "reparee"}))
    # File a la securite : mesuree chaque minute (x1) ou toutes les 30 s (x2), en dents de scie.
    periode = 60 // facteur
    niveaux = [40, 70, 110, 150, 130, 90, 60, 100, 160, 120]
    for k, t in enumerate(range(debut + periode, fin, periode)):
        personnes = niveaux[(k // facteur) % len(niveaux)] + r.randint(-5, 5)
        evts.append({"t": hms(t), "type": "QUEUE_LEVEL", "destination": "A",
                     "payload": {"zone": "S1", "personnes": personnes}})
    evts.sort(key=lambda e: e["t"])
    nb = {k: sum(e["type"] == k for e in evts) for k in ("FLIGHT_DELAY", "GATE_DOWN", "GATE_RELEASE", "QUEUE_LEVEL")}
    return {
        "nom": f"charge_x{facteur}",
        "description": (f"Charge x{facteur} : {len(choisis)} vols perturbés en 20 minutes "
                        f"({nb['FLIGHT_DELAY']} retards, {nb['GATE_DOWN']} panne(s) de porte, "
                        f"{nb['GATE_RELEASE']} réparation(s), file mesurée toutes les "
                        f"{periode} s). Généré par sim/generer_charge.py."),
        "debut": "10:00:00",
        "acceleration": 60,
        "donnees": "scenarios/aeroport_charge",
        "evenements": evts,
    }


def main() -> int:
    liste = vols(random.Random(8))
    ecrire_donnees(liste)
    for facteur in (1, 2):
        sc = scenario(liste, facteur, random.Random(80 + facteur))
        chemin = RACINE / "scenarios" / f"charge_x{facteur}.json"
        chemin.write_text(json.dumps(sc, ensure_ascii=False, indent=2) + "\n", encoding="utf-8", newline="\n")
        print(f"generer_charge : {chemin.relative_to(RACINE)} : {sc['description']}")
    print(f"generer_charge : {DONNEES.relative_to(RACINE)} : {len(liste)} vols")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

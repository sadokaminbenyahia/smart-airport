#!/usr/bin/env python3
"""Generateur de situations de correspondance (Cloud simule, etape M2).

Chaque ligne decrit un groupe de passagers en correspondance au moment ou le systeme
doit decider. L'etiquette dit si le groupe a manque son vol suivant.

Variables vues par le modele (connues au moment de la decision) :
    retard_min            retard du vol d'arrivee
    correspondances       passagers du groupe
    marge_min             minutes entre l'arrivee estimee et le depart du vol suivant
    distance_m            distance entre la porte d'arrivee et la porte de depart
    attente_securite_min  attente estimee a la securite (personnes en file / debit)
    heure                 heure d'arrivee estimee (10.67 = 10 h 40)

L'etiquette n'est PAS une formule appliquee aux variables visibles, sinon le modele
reapprendrait la formule avec 100 % de precision, ce qui ne prouve rien. Elle sort d'une
simulation causale avec des variables cachees, que le modele ne voit jamais :
    - temps de debarquement du groupe (position dans l'avion) ;
    - vitesse de marche du groupe, plus lente si le groupe a besoin d'assistance ;
    - attente reelle a la securite, differente de l'estimation, plus longue aux heures de pointe ;
    - incident (bus en retard, controle supplementaire) ;
puis 3 % d'etiquettes inversees (erreurs de saisie).

Le meme modele causal donne aussi la probabilite reelle de rater la correspondance
(probabilite_reelle) : une borne que le meilleur modele possible ne peut pas depasser.

Usage : python cloud/generate_data.py [--n 8000] [--graine 7] [--sortie cloud/data/situations.csv]
"""
from __future__ import annotations

import argparse
from pathlib import Path

import numpy as np
import pandas as pd

VARIABLES = ["retard_min", "correspondances", "marge_min", "distance_m",
             "attente_securite_min", "heure"]

# Parametres du monde simule (minutes, metres par minute)
FERMETURE_PORTE = 13.0        # embarquement ferme 13 min avant le depart (cale sur TU701 : ~0,85)
VITESSE_MOY, VITESSE_ET = 70.0, 12.0
PART_ASSISTANCE = 0.10        # groupes avec passagers a mobilite reduite
FACTEUR_ASSISTANCE = 0.6
BRUIT_SECURITE = 0.35         # ecart-type du log du rapport reel / estime
PART_INCIDENT = 0.06
TAUX_ERREUR_ETIQUETTE = 0.03

# Situation TU701 de l'enonce : arrivee estimee 10 h 40, depart 11 h 15 (marge 35 min),
# G15 -> G22 a 450 m, file de 120 personnes a 10 personnes par minute (12 min).
TU701 = {"retard_min": 20, "correspondances": 35, "marge_min": 35, "distance_m": 450,
         "attente_securite_min": 12, "heure": 10 + 40 / 60}


def heure_de_pointe(heure: np.ndarray) -> np.ndarray:
    return ((heure >= 7) & (heure < 9.5)) | ((heure >= 17) & (heure < 19.5))


def temps_necessaire(x: pd.DataFrame | dict, rng: np.random.Generator, n: int | None = None) -> np.ndarray:
    """Tire les variables cachees et renvoie le temps necessaire (min) pour rejoindre la porte.

    x : variables visibles (une ligne par situation) ; n : nombre de tirages si x est une seule
    situation (dict), pour estimer sa probabilite reelle par Monte-Carlo.
    """
    if isinstance(x, dict):
        x = pd.DataFrame([x] * n)
    m = len(x)
    corr = x["correspondances"].to_numpy(float)
    dist = x["distance_m"].to_numpy(float)
    att = x["attente_securite_min"].to_numpy(float)
    heure = x["heure"].to_numpy(float)

    debarquement = np.clip(rng.normal(6 + 0.05 * corr, 2.0, m), 2, None)
    vitesse = np.clip(rng.normal(VITESSE_MOY, VITESSE_ET, m), 35, 110)
    vitesse = np.where(rng.random(m) < PART_ASSISTANCE, vitesse * FACTEUR_ASSISTANCE, vitesse)
    marche = dist / vitesse
    securite = att * rng.lognormal(0.0, BRUIT_SECURITE, m)
    securite += np.where(heure_de_pointe(heure), np.clip(rng.normal(4, 2, m), 0, None), 0.0)
    incident = np.where(rng.random(m) < PART_INCIDENT, rng.uniform(5, 20, m), 0.0)
    return debarquement + marche + securite + incident


def manquee(x: pd.DataFrame, rng: np.random.Generator) -> np.ndarray:
    """Vraie issue (avant erreurs de saisie) : 1 si le groupe arrive apres la fermeture."""
    disponible = x["marge_min"].to_numpy(float) - FERMETURE_PORTE
    return (temps_necessaire(x, rng) > disponible).astype(int)


def probabilite_reelle(x: pd.DataFrame | dict, rng: np.random.Generator, tirages: int = 4000) -> np.ndarray:
    """Probabilite que l'etiquette vaille 1, erreurs de saisie comprises (Monte-Carlo)."""
    lignes = [x] if isinstance(x, dict) else x.to_dict("records")
    p = np.empty(len(lignes))
    for i, ligne in enumerate(lignes):
        besoin = temps_necessaire(ligne, rng, tirages)
        p_manque = np.mean(besoin > ligne["marge_min"] - FERMETURE_PORTE)
        p[i] = p_manque * (1 - TAUX_ERREUR_ETIQUETTE) + (1 - p_manque) * TAUX_ERREUR_ETIQUETTE
    return p


def situations(n: int, rng: np.random.Generator) -> pd.DataFrame:
    """Tire n situations visibles plausibles."""
    retard = np.where(rng.random(n) < 0.3, 0.0, np.clip(rng.exponential(25, n), 1, 120))
    marge_prevue = rng.uniform(30, 150, n)          # marge prevue au programme
    x = pd.DataFrame({
        "retard_min": np.round(retard),
        "correspondances": rng.integers(5, 81, n),
        "marge_min": np.round(np.clip(marge_prevue - retard, 0, None)),
        "distance_m": np.round(rng.uniform(100, 1500, n), -1),
        "attente_securite_min": np.round(np.clip(rng.gamma(2.0, 6.0, n), 0, 45), 1),
        "heure": np.round(rng.uniform(5, 23.5, n), 2),
    })
    return x[VARIABLES]


def generer(n: int, graine: int) -> pd.DataFrame:
    rng = np.random.default_rng(graine)
    x = situations(n, rng)
    issue = manquee(x, rng)
    erreur = rng.random(n) < TAUX_ERREUR_ETIQUETTE
    x["manquee"] = np.where(erreur, 1 - issue, issue)
    return x


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("--n", type=int, default=8000)
    p.add_argument("--graine", type=int, default=7)
    p.add_argument("--sortie", type=Path, default=Path(__file__).parent / "data" / "situations.csv")
    args = p.parse_args()

    df = generer(args.n, args.graine)
    args.sortie.parent.mkdir(parents=True, exist_ok=True)
    df.to_csv(args.sortie, index=False)

    p_tu701 = probabilite_reelle(TU701, np.random.default_rng(args.graine + 1), 20000)[0]
    print(f"{len(df)} situations -> {args.sortie}")
    print(f"correspondances manquees : {df['manquee'].mean():.1%}")
    print(f"probabilite reelle pour TU701 : {p_tu701:.3f}")


if __name__ == "__main__":
    main()

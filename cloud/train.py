#!/usr/bin/env python3
"""Entrainement du modele de risque de correspondance manquee (Cloud simule, etape M2).

1. Separe les situations : 60 % apprentissage, 20 % validation, 20 % test (stratifie).
2. Entraine une regression logistique et une foret aleatoire.
3. Choisit le seuil sur la VALIDATION : le plus haut seuil qui garde un rappel >= 90 %.
   Rater un groupe en danger coute plus qu'une fausse alerte (un bus ou une porte de trop).
4. Mesure precision, rappel, F1, AUC et matrice de confusion sur le TEST, jamais vu avant.
5. Compare a la borne de l'oracle : la probabilite reelle du simulateur causal.
6. Mesure le temps d'inference sur 1 000 appels unitaires (une situation a la fois,
   comme le systeme le fera) : mediane et 99e centile.
7. Garde le modele retenu dans cloud/model.joblib et ecrit results/ia.md et results/ia_courbes.png.

Usage : python cloud/train.py [--donnees cloud/data/situations.csv]
"""
from __future__ import annotations

import argparse
import datetime as dt
import re
import time
from pathlib import Path

import joblib
import matplotlib
import numpy as np
import pandas as pd
import sklearn
from sklearn.ensemble import RandomForestClassifier
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import (brier_score_loss, confusion_matrix, f1_score, precision_recall_curve,
                             precision_score, recall_score, roc_auc_score)
from sklearn.model_selection import train_test_split
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler

import generate_data as gen

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402

RACINE = Path(__file__).resolve().parent.parent
GRAINE = 7
RAPPEL_MIN = 0.90
APPELS = 1000
BUDGET_INFERENCE_MS = 20.0     # 10 % de la deadline de T3 (200 ms)

# Palette de reference (dataviz), trois premiers emplacements : valides deux a deux.
BLEU, ORANGE, AQUA = "#257de0", "#f47230", "#00b894"
TEXTE, TEXTE_2, GRILLE = "#191919", "#666666", "#e6e6e6"


def modeles() -> dict:
    return {
        "Régression logistique": make_pipeline(StandardScaler(), LogisticRegression(max_iter=1000)),
        "Forêt aléatoire": RandomForestClassifier(n_estimators=100, max_depth=10, min_samples_leaf=5,
                                                  random_state=GRAINE, n_jobs=1),
    }


def seuil_rappel(y: np.ndarray, p: np.ndarray, rappel_min: float) -> float:
    """Plus haut seuil dont le rappel reste >= rappel_min (meilleure precision sous contrainte)."""
    prec, rap, seuils = precision_recall_curve(y, p)
    ok = np.where(rap[:-1] >= rappel_min)[0]
    return float(seuils[ok[-1]]) if len(ok) else 0.0


def metriques(y: np.ndarray, p: np.ndarray, seuil: float) -> dict:
    pred = (p >= seuil).astype(int)
    vn, fp, fn, vp = confusion_matrix(y, pred, labels=[0, 1]).ravel()
    return {"seuil": seuil, "precision": precision_score(y, pred, zero_division=0),
            "rappel": recall_score(y, pred), "f1": f1_score(y, pred), "auc": roc_auc_score(y, p),
            "vp": int(vp), "fp": int(fp), "fn": int(fn), "vn": int(vn)}


def temps_inference(modele, x: np.ndarray) -> dict:
    """Un appel predict_proba par situation, comme le serveur du noeud B."""
    for i in range(20):                                    # echauffement
        modele.predict_proba(x[i:i + 1])
    durees = np.empty(APPELS)
    for i in range(APPELS):
        ligne = x[i % len(x):i % len(x) + 1]
        t0 = time.perf_counter_ns()
        modele.predict_proba(ligne)
        durees[i] = (time.perf_counter_ns() - t0) / 1e6
    return {"mediane": float(np.median(durees)), "p99": float(np.percentile(durees, 99)),
            "max": float(durees.max())}


def figure(chemin: Path, y: np.ndarray, probas: dict, oracle: np.ndarray, choix: dict, nom_retenu: str):
    plt.rcParams.update({"font.size": 10, "text.color": TEXTE, "axes.labelcolor": TEXTE_2,
                         "xtick.color": TEXTE_2, "ytick.color": TEXTE_2, "axes.edgecolor": GRILLE})
    fig, (a1, a2) = plt.subplots(1, 2, figsize=(11, 4.6))

    couleurs = {"Régression logistique": BLEU, "Forêt aléatoire": ORANGE}
    for nom, p in probas.items():
        prec, rap, _ = precision_recall_curve(y, p)
        a1.plot(rap, prec, color=couleurs[nom], lw=2, label=nom)
        m = choix[nom]
        a1.plot(m["rappel"], m["precision"], "o", ms=8, color=couleurs[nom], mec="white", mew=2)
    prec, rap, _ = precision_recall_curve(y, oracle)
    a1.plot(rap, prec, color=AQUA, lw=2, ls="--", label="Oracle (probabilité réelle)")
    a1.axvline(RAPPEL_MIN, color=TEXTE_2, lw=1, ls=":")
    a1.text(RAPPEL_MIN - 0.01, 0.42, "rappel exigé ≥ 90 %", ha="right", color=TEXTE_2, fontsize=9)
    a1.set(xlabel="Rappel", ylabel="Précision", xlim=(0, 1.01), ylim=(0.3, 1.01))
    a1.set_title("Précision et rappel sur le test (● = seuil retenu)", loc="left", fontsize=11)
    a1.legend(frameon=False, loc="lower left")

    p = probas[nom_retenu]
    a2.plot([0, 1], [0, 1], color=GRILLE, lw=2)
    a2.scatter(oracle, p, s=10, color=couleurs[nom_retenu], alpha=0.35, lw=0)
    a2.set(xlabel="Probabilité réelle (simulateur)", ylabel="Risque prédit", xlim=(0, 1), ylim=(0, 1))
    a2.set_title(f"Calibration du modèle retenu : {nom_retenu.lower()}", loc="left", fontsize=11)

    for a in (a1, a2):
        a.grid(color=GRILLE, lw=0.8)
        a.set_axisbelow(True)
        for cote in ("top", "right"):
            a.spines[cote].set_visible(False)
    fig.tight_layout()
    fig.savefig(chemin, dpi=150)
    plt.close(fig)


def pct(x: float) -> str:
    return f"{100 * x:.1f} %".replace(".", ",")


def ms(x: float) -> str:
    return f"{x:.3f}".replace(".", ",")


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("--donnees", type=Path, default=RACINE / "cloud" / "data" / "situations.csv")
    p.add_argument("--modele", type=Path, default=RACINE / "cloud" / "model.joblib")
    p.add_argument("--rapport", type=Path, default=RACINE / "results" / "ia.md")
    args = p.parse_args()

    df = pd.read_csv(args.donnees)
    x = df[gen.VARIABLES].to_numpy(float)
    y = df["manquee"].to_numpy(int)
    x_app, x_reste, y_app, y_reste = train_test_split(x, y, test_size=0.4, stratify=y, random_state=GRAINE)
    x_val, x_test, y_val, y_test = train_test_split(x_reste, y_reste, test_size=0.5, stratify=y_reste,
                                                    random_state=GRAINE)
    print(f"{len(df)} situations : apprentissage {len(y_app)}, validation {len(y_val)}, test {len(y_test)}")

    tu701 = np.array([[gen.TU701[v] for v in gen.VARIABLES]], float)
    rng = np.random.default_rng(GRAINE)
    p_tu701 = gen.probabilite_reelle(gen.TU701, rng, 40000)[0]
    print("probabilites reelles du test (Monte-Carlo)...")
    oracle = gen.probabilite_reelle(pd.DataFrame(x_test, columns=gen.VARIABLES), rng, 2000)

    res, probas = {}, {}
    for nom, m in modeles().items():
        t0 = time.perf_counter()
        m.fit(x_app, y_app)
        duree_fit = time.perf_counter() - t0
        seuil = seuil_rappel(y_val, m.predict_proba(x_val)[:, 1], RAPPEL_MIN)
        p_test = m.predict_proba(x_test)[:, 1]
        probas[nom] = p_test
        p_val = m.predict_proba(x_val)[:, 1]
        res[nom] = {"modele": m, "fit_s": duree_fit,
                    "val_auc": roc_auc_score(y_val, p_val),
                    "val_brier": brier_score_loss(y_val, p_val),
                    "ecart_oracle": float(np.mean(np.abs(p_test - oracle))),
                    "test_05": metriques(y_test, p_test, 0.5),
                    "test": metriques(y_test, p_test, seuil),
                    "temps": temps_inference(m, x_test),
                    "tu701": float(m.predict_proba(tu701)[0, 1])}
        r = res[nom]
        print(f"{nom:24s} AUC val {r['val_auc']:.3f} Brier val {r['val_brier']:.4f} "
              f"ecart oracle {r['ecart_oracle']:.3f} | seuil {seuil:.3f} | test : precision "
              f"{r['test']['precision']:.3f} rappel {r['test']['rappel']:.3f} F1 {r['test']['f1']:.3f} | "
              f"inference mediane {r['temps']['mediane']:.3f} ms p99 {r['temps']['p99']:.3f} ms | "
              f"TU701 {r['tu701']:.3f}")
    res_oracle = {"test_05": metriques(y_test, oracle, 0.5),
                  "test": metriques(y_test, oracle, seuil_rappel(y_test, oracle, RAPPEL_MIN))}

    # Choix : le systeme utilise la VALEUR du risque (bande IA, journal, decision), pas seulement
    # l'ordre des groupes. Parmi les modeles assez rapides, on garde celui dont les probabilites
    # sont les plus justes sur la validation : plus petit score de Brier.
    rapides = [n for n in res if res[n]["temps"]["p99"] <= BUDGET_INFERENCE_MS]
    retenu = min(rapides, key=lambda n: res[n]["val_brier"])
    print(f"modele retenu : {retenu}")

    r = res[retenu]
    joblib.dump({"modele": r["modele"], "nom": retenu, "variables": gen.VARIABLES,
                 "seuil": r["test"]["seuil"], "sklearn": sklearn.__version__,
                 "entraine_le": dt.date.today().isoformat(), "graine": GRAINE}, args.modele)

    args.rapport.parent.mkdir(parents=True, exist_ok=True)
    figure(args.rapport.with_name("ia_courbes.png"), y_test, probas, oracle,
           {n: res[n]["test"] for n in res}, retenu)
    ecrire_rapport(args, df, res, res_oracle, retenu, p_tu701, len(y_app), len(y_val), len(y_test))
    print(f"modele -> {args.modele}\nrapport -> {args.rapport}")


def ecrire_rapport(args, df, res, oracle, retenu, p_tu701, n_app, n_val, n_test) -> None:
    lignes = [
        "# Modèle d'IA : risque de correspondance manquée (M2)",
        "",
        f"Fichier produit par `cloud/train.py` le {dt.date.today().isoformat()} "
        f"(scikit-learn {sklearn.__version__}, graine {GRAINE}).",
        "",
        "## Données",
        "",
        f"- {len(df)} situations simulées par `cloud/generate_data.py`, dont "
        f"{pct(df['manquee'].mean())} de correspondances manquées.",
        f"- Séparation stratifiée : {n_app} pour l'apprentissage, {n_val} pour la validation "
        f"(choix du seuil et du modèle), {n_test} pour le test (mesures ci-dessous).",
        f"- Variables : {', '.join(f'`{v}`' for v in gen.VARIABLES)}.",
        "- Étiquette : issue d'une simulation causale avec variables cachées (débarquement, vitesse "
        "de marche, assistance, attente réelle à la sécurité, incident) et 3 % d'erreurs de saisie.",
        "",
        "## Résultats sur le test",
        "",
        f"Seuil choisi sur la validation : le plus haut qui garde un rappel ≥ {pct(RAPPEL_MIN)}.",
        "",
        "| Modèle | Seuil | Précision | Rappel | F1 | AUC | Écart moyen à la probabilité réelle |",
        "|---|---|---|---|---|---|---|",
    ]
    for nom, r in list(res.items()) + [("Oracle (borne)", oracle)]:
        t = r["test"]
        ecart = f"{r['ecart_oracle']:.3f}" if "ecart_oracle" in r else "0"
        lignes.append(f"| {nom} | {t['seuil']:.3f} | {pct(t['precision'])} | {pct(t['rappel'])} | "
                      f"{t['f1']:.3f} | {t['auc']:.3f} | {ecart} |")
    lignes += [
        "",
        "Au seuil standard de 0,5 (pour comparaison) :",
        "",
        "| Modèle | Précision | Rappel | F1 |",
        "|---|---|---|---|",
    ]
    for nom, r in list(res.items()) + [("Oracle (borne)", oracle)]:
        t5 = r["test_05"]
        lignes.append(f"| {nom} | {pct(t5['precision'])} | {pct(t5['rappel'])} | {t5['f1']:.3f} |")
    lignes += [
        "",
        "L'oracle utilise la probabilité réelle calculée par le simulateur (Monte-Carlo). "
        "Aucun modèle ne peut faire mieux : l'écart restant vient des variables cachées et des erreurs "
        "de saisie, pas d'un défaut d'apprentissage. Son seuil est choisi directement sur le test.",
        "",
        "### Matrices de confusion (seuil retenu)",
        "",
        "| Modèle | Vrais positifs | Faux positifs | Faux négatifs | Vrais négatifs |",
        "|---|---|---|---|---|",
    ]
    for nom, r in res.items():
        t = r["test"]
        lignes.append(f"| {nom} | {t['vp']} | {t['fp']} | {t['fn']} | {t['vn']} |")
    lignes += [
        "",
        "Faux négatif : groupe en danger non signalé (le plus coûteux). "
        "Faux positif : porte ou bus mobilisé sans nécessité.",
        "",
        "![Courbes précision-rappel et calibration](ia_courbes.png)",
        "",
        f"## Temps d'inférence ({APPELS} appels unitaires, une situation par appel)",
        "",
        "| Modèle | Médiane (ms) | 99e centile (ms) | Maximum (ms) | Apprentissage (s) |",
        "|---|---|---|---|---|",
    ]
    for nom, r in res.items():
        t = r["temps"]
        lignes.append(f"| {nom} | {ms(t['mediane'])} | {ms(t['p99'])} | {ms(t['max'])} | "
                      f"{r['fit_s']:.2f}".replace(".", ",") + " |")
    lignes += [
        "",
        f"Mesuré sous WSL2, appel `predict_proba` sur un tableau de forme (1, {len(gen.VARIABLES)}). "
        f"Budget fixé : 99e centile ≤ {BUDGET_INFERENCE_MS:g} ms, soit 10 % de la deadline de T3 (200 ms).",
        "",
        "## TU701",
        "",
        "Situation : retard 20 min, 35 passagers en correspondance, marge 35 min, 450 m, "
        "12 min d'attente à la sécurité, arrivée estimée 10 h 40.",
        "",
        "| | Risque |",
        "|---|---|",
        f"| Probabilité réelle (simulateur) | {p_tu701:.3f} |",
    ]
    for nom, r in res.items():
        lignes.append(f"| {nom} | {r['tu701']:.3f} |")
    r = res[retenu]
    autre = next(n for n in res if n != retenu)
    lignes += [
        "",
        "## Modèle retenu",
        "",
        f"**{retenu}**, seuil {r['test']['seuil']:.3f}".replace(".", ",")
        + ", enregistré dans `cloud/model.joblib`.",
        "",
        "Règle de choix : le système utilise la valeur du risque (ordre de la bande IA, journal, "
        "décision), pas seulement le classement des groupes. Parmi les modèles dont le 99e centile "
        f"d'inférence tient dans {BUDGET_INFERENCE_MS:g} ms, on garde celui dont les probabilités "
        "sont les plus justes sur la validation (plus petit score de Brier).",
        "",
        "| Modèle | AUC validation | Brier validation | Écart moyen à la probabilité réelle (test) |",
        "|---|---|---|---|",
        *[f"| {n} | {res[n]['val_auc']:.3f} | {res[n]['val_brier']:.4f} | {res[n]['ecart_oracle']:.3f} |"
          for n in res],
        "",
    ]
    # Virgule decimale francaise dans les tableaux (0.430 -> 0,430).
    lignes = [re.sub(r"(?<![\w.])(\d+)\.(\d+)(?![\w.])", r"\1,\2", l) if l.startswith("|") else l
              for l in lignes]
    args.rapport.write_text("\n".join(lignes), encoding="utf-8")


if __name__ == "__main__":
    main()

#!/usr/bin/env bash
# M4 : synchronisation des portes et des bus.
#   1. banc d'essai tests/test_gates.c (course de l'enonce x 1000, semaphore, stress, bus)
#   2. airport + noeud B sur scenarios/portes_concurrentes.json, avec le moniteur
#   3. meme scenario SANS moniteur (--sans-verrou 200) : la double attribution dans le vrai systeme
# A lancer en root pour SCHED_FIFO (sinon : SCHED_OTHER, mesures indicatives).
# Usage : scripts/run_m4.sh [cpu]
set -euo pipefail

cd "$(dirname "$0")/.."
CPU="${1:-0}"
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
RT="--rt"
if [[ "$(id -u)" -ne 0 ]]; then
    echo "run_m4 : pas root, les threads tourneront en SCHED_OTHER" >&2
    RT=""
fi

make -s build/airport build/test_gates
mkdir -p results

echo "=== 1. Banc d'essai des portes et des bus ==="
./build/test_gates --rapport results/m4.md
echo

passe() {
    local nom="$1" option="$2"
    echo "=== $nom ==="
    "$PY" node_b_ai/server.py --port 5001 > "results/m4_${nom}_b.txt" 2>&1 &
    local b=$!
    for _ in $(seq 1 100); do                     # attendre que B ecoute (chargement du modele)
        if (exec 3<>/dev/tcp/127.0.0.1/5001) 2>/dev/null; then break; fi
        sleep 0.1
    done
    ./build/airport --role all --port 5000 --sessions 1 $RT --cpu "$CPU" $option \
        --mesures "results/m4_${nom}.md" > "results/m4_${nom}.log" 2>&1 &
    local airport=$!
    "$PY" sim/injecteur.py scenarios/portes_concurrentes.json --port 5000 > /dev/null
    local code=0
    wait "$airport" || code=$?
    kill -TERM "$b" 2>/dev/null || true
    wait "$b" 2>/dev/null || true
    grep -E "ALERTE|perd sa porte|reservee|aucune porte|liberee|DECISION|ATTENTION|Etat final|Controle" \
        "results/m4_${nom}.log" | grep -v -e '^|' -e '^\[.*\] .* T8   {' || true
    echo "--- code de sortie airport : $code (0 = aucune deadline manquee, 2 = depassement)"
    echo
}

passe moniteur ""
passe sans_verrou "--sans-verrou 200"

{
    echo
    echo "## Trace dans airport : scenarios/portes_concurrentes.json"
    echo
    echo "G12 (TU701) et G10 (TU702) tombent en panne a 10:10 ; G15 est la porte libre la plus"
    echo "proche pour les deux vols. Ordonnancement : $( [[ -n "$RT" ]] && echo "SCHED_FIFO, un coeur" || echo "SCHED_OTHER")."
    for nom in moniteur sans_verrou; do
        echo
        if [[ "$nom" == moniteur ]]; then
            echo "### Avec le moniteur"
        else
            echo "### Sans moniteur (--sans-verrou 200 : pause de 200 us entre lecture et ecriture)"
        fi
        echo
        echo '```'
        grep -E "ALERTE|perd sa porte|reservee|aucune porte|liberee|DECISION|Etat final|Controle" \
            "results/m4_${nom}.log" | grep -v -e '^|' -e '^\[.*\] .* T8   {' || true
        echo '```'
    done
    echo
    echo "### Lecture"
    echo
    echo "Avec le moniteur, TU701 obtient G15 puis TU702 obtient G18, et le controle final"
    echo "(semaphore = portes libres, dette nulle, un vol = une porte) est bon."
    echo
    echo "Sans moniteur, le resultat est ici le meme : dans airport, les deux demandes ne se"
    echo "chevauchent pas. T0 espace les deux pannes de Tmin = 20 ms, et T8, seul client des"
    echo "portes, attend le GATE_ACK de TU701 avant de traiter TU702. Le pool T4 ne recoit donc"
    echo "jamais deux GATE_REQ en meme temps dans cette version. La course reste possible entre"
    echo "T4 et T5 ou T0 (panne ou liberation pendant une reservation) et entre plusieurs"
    echo "demandeurs (plusieurs noeuds C au M7) : c'est ce que mesurent les sections 1 et 3."
    echo "Sans moniteur, le semaphore n'est plus tenu a jour : le controle final le signale."
} >> results/m4.md
echo "Rapport : results/m4.md ; journaux : results/m4_moniteur.log, results/m4_sans_verrou.log"

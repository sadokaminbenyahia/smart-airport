#!/usr/bin/env bash
# M3 : A, C et D dans un seul processus (SCHED_FIFO, un coeur), deux passes :
#   1. tu701      : noeud B normal
#   2. ia_coupee  : noeud B muet (recoit sans repondre) -> le noeud C doit appliquer le repli
# A lancer en root pour SCHED_FIFO (sinon : SCHED_OTHER, mesures indicatives).
# Usage : scripts/run_m3.sh [cpu]
set -euo pipefail

cd "$(dirname "$0")/.."
CPU="${1:-0}"
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
RT="--rt"
if [[ "$(id -u)" -ne 0 ]]; then
    echo "run_m3 : pas root, les threads tourneront en SCHED_OTHER" >&2
    RT=""
fi

make -s build/airport
mkdir -p results

passe() {
    local nom="$1" option_b="$2"
    echo "=== Passe $nom ==="
    "$PY" node_b_ai/server.py --port 5001 $option_b > "results/m3_${nom}_b.txt" 2>&1 &
    local b=$!
    for _ in $(seq 1 100); do                     # attendre que B ecoute (chargement du modele)
        if (exec 3<>/dev/tcp/127.0.0.1/5001) 2>/dev/null; then break; fi
        sleep 0.1
    done
    ./build/airport --role all --port 5000 --sessions 1 $RT --cpu "$CPU" \
        --mesures "results/m3_${nom}.md" > "results/m3_${nom}.log" 2>&1 &
    local airport=$!
    "$PY" sim/injecteur.py "scenarios/${nom}.json" --port 5000 > /dev/null
    local code=0
    wait "$airport" || code=$?
    kill -TERM "$b" 2>/dev/null || true
    wait "$b" 2>/dev/null || true
    grep -E "DECISION|NOTIFICATION|ALERTE|DEPASSEMENT|porte .* reservee|repli" "results/m3_${nom}.log" \
        | grep -v -e '^|' -e '^\[.*\] .* T8   {' || true
    echo "--- code de sortie airport : $code (0 = aucune deadline manquee, 2 = depassement)"
    cat "results/m3_${nom}_b.txt"
    echo
    return 0
}

passe tu701 ""
passe ia_coupee "--muet"
echo "Mesures : results/m3_tu701.md, results/m3_ia_coupee.md ; journaux : results/m3_*.log"

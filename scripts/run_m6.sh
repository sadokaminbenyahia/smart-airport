#!/usr/bin/env bash
# M6 : ordonnancement guide par l'IA dans une seule bande de priorites.
#   0. build/test_bande : ordre de reveil sur un semaphore, fixe contre guide
#   1. scenario trois_vols (TU702, TU703, TU701 en meme temps, deux bus seulement) :
#        fixe        bande IA en ordre fixe (arrivee), IA normale
#        ia          bande IA guidee par le risque, IA normale
#        ia_coupee   bande IA guidee, noeud B muet  -> repli, risque inconnu
#        ia_lente    bande IA guidee, noeud B a +300 ms par inference -> repli
#        fixe_tu701_premier  controle : ordre fixe, mais TU701 annonce en premier
#   2. tools/m6_rapport.py : tableau comparatif et chronologie (results/m6.md)
# A lancer en root (SCHED_FIFO, pthread_setschedprio).
# Usage : scripts/run_m6.sh [cpu]
set -euo pipefail

cd "$(dirname "$0")/.."
CPU="${1:-0}"
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
RT="--rt"
if [[ "$(id -u)" -ne 0 ]]; then
    echo "run_m6 : pas root, les threads tourneront en SCHED_OTHER : l'ordre de la bande n'existe pas" >&2
    RT=""
fi

make -s build/airport build/test_bande
SORTIE=results/m6
rm -rf "$SORTIE"
mkdir -p "$SORTIE"

echo "=== Ordre de reveil sur un semaphore ==="
./build/test_bande --cpu "$CPU" --essais 200 | tee "$SORTIE/test_bande.md"

champ() {   # champ SCENARIO CLE
    "$PY" -c 'import json, sys; print(json.load(open(sys.argv[1]))[sys.argv[2]])' "$1" "$2"
}

passe() {   # passe NOM SCENARIO BANDE OPTION_B
    local nom="$1" scenario="scenarios/$2.json" bande="$3" option_b="$4"
    local accel bus
    accel="$(champ "$scenario" acceleration)"
    bus="$(champ "$scenario" bus_occupes)"
    echo "=== Passe $nom : $2, bande $bande, B ${option_b:-normal} ==="
    "$PY" node_b_ai/server.py --port 5001 $option_b > "$SORTIE/${nom}_b.txt" 2>&1 &
    local b=$!
    for _ in $(seq 1 100); do                     # attendre que B ecoute
        if (exec 3<>/dev/tcp/127.0.0.1/5001) 2>/dev/null; then break; fi
        sleep 0.1
    done
    # grace : jusqu'a 11:25 environ (derniere heure utile d'un bus), en temps reel
    ./build/airport --role all --port 5000 --sessions 1 $RT --cpu "$CPU" \
        --acceleration "$accel" --grace 37000 --bande "$bande" --bus-occupes "$bus" \
        --mesures "$SORTIE/${nom}.md" > "$SORTIE/${nom}.log" 2>&1 &
    local airport=$!
    "$PY" sim/injecteur.py "$scenario" --port 5000 > /dev/null
    local code=0
    wait "$airport" || code=$?
    kill -TERM "$b" 2>/dev/null || true
    wait "$b" 2>/dev/null || true
    grep -E "DECISION|attend un bus|obtenu|aucun bus|NOTIFICATION|DEPASSEMENT|repli" \
        "$SORTIE/${nom}.log" | grep -v -e '{' -e '^|' || true
    grep -E "Correspondances tenues" "$SORTIE/${nom}.md" || true
    echo "--- code de sortie airport : $code (0 = aucune deadline manquee, 2 = depassement)"
    echo "$code" > "$SORTIE/${nom}.code"
    cat "$SORTIE/${nom}_b.txt"
    echo
}

passe fixe               trois_vols               fixe ""
passe ia                 trois_vols               ia   ""
passe ia_coupee          trois_vols               ia   "--muet"
passe ia_lente           trois_vols               ia   "--lent 300"
passe fixe_tu701_premier trois_vols_tu701_premier fixe ""

echo "=== Rapport ==="
"$PY" tools/m6_rapport.py --dossier "$SORTIE" --sortie results/m6.md
chown -R "$PROPRIETAIRE" "$SORTIE" results/m6.md 2>/dev/null || true

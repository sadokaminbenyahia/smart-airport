#!/usr/bin/env bash
# M7 : A, C et D en processus separes, relies par TCP ; B en Python.
#   1. tu701 dans un seul processus (--role all), reference
#   2. tu701 reparti (--role a, c, d) : memes decisions attendues
#   3. trois_vols reparti, bande IA guidee : le resultat du M6 tient-il ?
#   4. banc : PING / PONG vers C de 10 a 100 000 messages par seconde (plafond de reception : 2 000),
#      puis D tue brutalement (kill -9) et relance : reconnexion, et tu701 rejoue derriere
#   5. tools/m7_rapport.py : results/m7.md et results/m7/latence.png
# Tous les processus sur le meme coeur (CPU 0). A lancer en root.
# Usage : scripts/run_distrib.sh [cpu]
set -euo pipefail

cd "$(dirname "$0")/.."
CPU="${1:-0}"
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
RT="--rt"
if [[ "$(id -u)" -ne 0 ]]; then
    echo "run_distrib : pas root, les threads tourneront en SCHED_OTHER" >&2
    RT=""
fi

make -s build/airport build/banc_reseau
SORTIE=results/m7
rm -rf "$SORTIE"
mkdir -p "$SORTIE"
B_PID=""

lancer_b() {     # lancer_b FICHIER
    "$PY" node_b_ai/server.py --port 5001 > "$1" 2>&1 &
    B_PID=$!
    for _ in $(seq 1 100); do
        if (exec 3<>/dev/tcp/127.0.0.1/5001) 2>/dev/null; then return 0; fi
        sleep 0.1
    done
}

arreter_b() {
    kill -TERM "$B_PID" 2>/dev/null || true
    wait "$B_PID" 2>/dev/null || true
}

attendre_pret() {   # attendre_pret LOG... : "relie a ses pairs" dans chaque journal
    for _ in $(seq 1 200); do
        local ok=1
        for f in "$@"; do grep -q "relie a ses pairs" "$f" 2>/dev/null || ok=0; done
        if [[ $ok -eq 1 ]]; then return 0; fi
        sleep 0.1
    done
    echo "run_distrib : noeuds non relies" >&2
    return 1
}

resume() {      # resume NOM : decisions, notifications et liaisons
    local nom="$1"
    grep -hE "DECISION|NOTIFICATION|reservee|ALERTE|DEPASSEMENT|NET " "$SORTIE/${nom}"*.log \
        | grep -v -e '{' -e '^|' | cut -c1-190 || true
}

opts_scenario() {   # options d'airport tirees du scenario (acceleration, bus)
    "$PY" -c 'import json, sys
sc = json.load(open(sys.argv[1]))
o = ["--acceleration", str(sc.get("acceleration", 60))]
if "bus_occupes" in sc: o += ["--bus-occupes", sc["bus_occupes"]]
print(" ".join(o))' "$1"
}

reparti() {     # reparti NOM SCENARIO GRACE_MS [options airport...]
    local nom="$1" nom_sc="$2" scenario="scenarios/$2.json" grace="$3"
    shift 3
    local opts
    opts="$(opts_scenario "$scenario")"
    echo "=== $nom : $nom_sc reparti (A, C, D en processus separes) ==="
    lancer_b "$SORTIE/${nom}_b.txt"
    local pa pc pd code_a=0 code_c=0 code_d=0
    ./build/airport --role a --sessions 1 $RT --cpu "$CPU" $opts --grace "$grace" "$@" \
        --mesures "$SORTIE/${nom}_a.md" > "$SORTIE/${nom}_a.log" 2>&1 & pa=$!
    ./build/airport --role c $RT --cpu "$CPU" $opts "$@" \
        --mesures "$SORTIE/${nom}_c.md" > "$SORTIE/${nom}_c.log" 2>&1 & pc=$!
    ./build/airport --role d $RT --cpu "$CPU" $opts "$@" \
        --mesures "$SORTIE/${nom}_d.md" > "$SORTIE/${nom}_d.log" 2>&1 & pd=$!
    attendre_pret "$SORTIE/${nom}_a.log" "$SORTIE/${nom}_c.log" "$SORTIE/${nom}_d.log"
    "$PY" sim/injecteur.py "$scenario" --port 5000 > /dev/null
    wait "$pa" || code_a=$?
    wait "$pc" || code_c=$?
    wait "$pd" || code_d=$?
    arreter_b
    echo "$code_a $code_c $code_d" > "$SORTIE/${nom}.code"
    resume "$nom"
    echo "--- codes de sortie A C D : $code_a $code_c $code_d (0 = aucune deadline manquee)"
    echo
}

# 1. Reference : un seul processus
echo "=== tu701_all : tu701 dans un seul processus ==="
lancer_b "$SORTIE/tu701_all_b.txt"
code=0
./build/airport --role all --sessions 1 $RT --cpu "$CPU" --mesures "$SORTIE/tu701_all.md" \
    > "$SORTIE/tu701_all.log" 2>&1 & pall=$!
"$PY" sim/injecteur.py scenarios/tu701.json --port 5000 > /dev/null
wait "$pall" || code=$?
arreter_b
echo "$code" > "$SORTIE/tu701_all.code"
resume tu701_all
echo "--- code de sortie : $code"
echo

# 2 et 3. Reparti
reparti tu701 tu701 1500
reparti trois_vols trois_vols 37000 --bande ia

# 4. Banc de debit, puis panne et reconnexion de D
echo "=== banc : PING / PONG vers C, puis D tue et relance ==="
lancer_b "$SORTIE/banc_b.txt"
./build/airport --role a --sessions 1 $RT --cpu "$CPU" \
    --mesures "$SORTIE/reprise_a.md" > "$SORTIE/reprise_a.log" 2>&1 & pa=$!
./build/airport --role c $RT --cpu "$CPU" \
    --mesures "$SORTIE/reprise_c.md" > "$SORTIE/reprise_c.log" 2>&1 & pc=$!
./build/airport --role d $RT --cpu "$CPU" \
    --mesures "$SORTIE/reprise_d_avant.md" > "$SORTIE/reprise_d_avant.log" 2>&1 & pd=$!
attendre_pret "$SORTIE/reprise_a.log" "$SORTIE/reprise_c.log" "$SORTIE/reprise_d_avant.log"
./build/banc_reseau --entete > "$SORTIE/banc.md"
for spec in 10:10 100:5 1000:3 2000:3 5000:3 20000:2 100000:2; do
    debit="${spec%%:*}"; duree="${spec##*:}"
    ./build/banc_reseau --port 6002 --debit "$debit" --duree "$duree" --cpu "$CPU" | tee -a "$SORTIE/banc.md"
done
echo "--- panne : kill -9 de D"
kill -KILL "$pd" 2>/dev/null || true
wait "$pd" 2>/dev/null || true
sleep 1.5
./build/airport --role d $RT --cpu "$CPU" \
    --mesures "$SORTIE/reprise_d.md" > "$SORTIE/reprise_d.log" 2>&1 & pd=$!
attendre_pret "$SORTIE/reprise_d.log"
echo "--- D relance et relie ; tu701 rejoue"
"$PY" sim/injecteur.py scenarios/tu701.json --port 5000 > /dev/null
code_a=0; code_c=0; code_d=0
wait "$pa" || code_a=$?
wait "$pc" || code_c=$?
wait "$pd" || code_d=$?
arreter_b
echo "$code_a $code_c $code_d" > "$SORTIE/reprise.code"
grep -hE "NET |DECISION|NOTIFICATION" "$SORTIE"/reprise_*.log | grep -v -e '{' -e '^|' | cut -c1-190 || true
echo "--- codes de sortie A C D : $code_a $code_c $code_d"
echo

echo "=== Rapport ==="
"$PY" tools/m7_rapport.py --dossier "$SORTIE" --sortie results/m7.md
chown -R "$PROPRIETAIRE" "$SORTIE" results/m7.md 2>/dev/null || true

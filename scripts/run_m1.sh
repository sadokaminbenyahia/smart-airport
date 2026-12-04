#!/usr/bin/env bash
# M1 : lance airport, rejoue un scenario avec l'injecteur, garde la trace dans results/.
# Usage : scripts/run_m1.sh [scenario.json] [port]
set -euo pipefail

cd "$(dirname "$0")/.."
SCENARIO="${1:-scenarios/tu701.json}"
PORT="${2:-5000}"
NOM="$(basename "$SCENARIO" .json)"
TRACE="results/m1_${NOM}.txt"

make -s build/airport
mkdir -p results

./build/airport --role all --port "$PORT" --sessions 1 > "$TRACE" 2>&1 &
AIRPORT=$!
trap 'kill "$AIRPORT" 2>/dev/null || true' EXIT

python3 sim/injecteur.py "$SCENARIO" --port "$PORT"
wait "$AIRPORT"
trap - EXIT

echo
echo "=== Sortie de airport ($TRACE) ==="
cat "$TRACE"

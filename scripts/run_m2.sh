#!/usr/bin/env bash
# M2 : genere les donnees, entraine le modele (si besoin), lance le noeud B et le teste.
# Usage : scripts/run_m2.sh [--reentrainer]
set -euo pipefail

cd "$(dirname "$0")/.."
PY="${PYTHON:-$HOME/.venvs/smart-airport/bin/python}"
PORT=5001
TRACE="results/m2_serveur.txt"

if [[ "${1:-}" == "--reentrainer" || ! -f cloud/model.joblib ]]; then
    "$PY" cloud/generate_data.py
    "$PY" cloud/train.py
fi

mkdir -p results
"$PY" node_b_ai/server.py --port "$PORT" > "$TRACE" 2>&1 &
SERVEUR=$!
trap 'kill "$SERVEUR" 2>/dev/null || true' EXIT

set +e
"$PY" node_b_ai/client_test.py --port "$PORT"
CODE=$?
set -e

kill -TERM "$SERVEUR"
wait "$SERVEUR" || true
trap - EXIT
echo
echo "=== Noeud B ($TRACE) ==="
cat "$TRACE"
exit "$CODE"

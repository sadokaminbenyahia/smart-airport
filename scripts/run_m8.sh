#!/usr/bin/env bash
# M8 : integration complete et scenarios de charge (environ 8 minutes, root).
#   1. Repetitions, chaque fois par scripts/run_all.sh (B, puis D, C, A dans le desordre,
#      puis l'injecteur) : tu701 x5, demo_prof x5, ia_coupee x3 (B muet), charge_x1 x3,
#      charge_x2 x3, et demo_prof x3 en un seul processus.
#   2. Surcharge : charge_x2 rejoue 4, 16, 32 et 64 fois plus vite, entree de T0 en ordre
#      d'arrivee (fifo) puis triee (tri).
#   3. tools/m8_rapport.py : results/m8.md et ses figures.
# Usage : sudo scripts/run_m8.sh [repetitions_courtes]   (ex. 1 pour un essai rapide)
set -euo pipefail

cd "$(dirname "$0")/.."
N="${1:-}"
SORTIE=results/m8
rm -rf "$SORTIE"
mkdir -p "$SORTIE"
make -s build/airport

passe() {   # passe NOM SCENARIO [options run_all...]
    local nom="$1" sc="$2"
    shift 2
    local code=0
    ./scripts/run_all.sh "$sc" --court --sortie "$SORTIE/$nom" "$@" > "$SORTIE/$nom.txt" 2>&1 || code=$?
    printf '%-26s %-14s codes %-20s %s\n' "$nom" "$sc" "$(cat "$SORTIE/$nom/codes.txt" 2>/dev/null || echo '?')" \
        "$(grep -o '[0-9]* / [0-9]* dans le budget' "$SORTIE/$nom.txt" || echo 'chronologie absente')"
    return 0
}

repeter() {  # repeter FOIS NOM SCENARIO [options...]
    local fois="${N:-$1}" nom="$2" sc="$3"
    shift 3
    for k in $(seq 1 "$fois"); do passe "${nom}_$k" "$sc" "$@"; done
}

echo "=== 1. Repetitions ==="
repeter 5 tu701 tu701
repeter 5 demo_prof demo_prof
repeter 3 ia_coupee ia_coupee --ia-coupee
repeter 3 charge_x1 charge_x1
repeter 3 charge_x2 charge_x2
repeter 3 demo_prof_un demo_prof --un-processus

echo "=== 2. Surcharge : charge_x2 de plus en plus vite ==="
for entree in fifo tri; do
    for acc in 240 960 1920 3840; do
        passe "surcharge_${entree}_$acc" charge_x2 --acceleration "$acc" --entree "$entree"
    done
done

echo "=== 3. Rapport ==="
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
"$PY" tools/m8_rapport.py --dossier "$SORTIE" --sortie results/m8.md
chown -R "$PROPRIETAIRE" "$SORTIE" results/m8.md 2>/dev/null || true

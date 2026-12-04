#!/usr/bin/env bash
# FIN : validation du systeme complet, sans intervention manuelle (root).
#   1. Compilation depuis zero (make clean all), avertissements comptes.
#   2. Tests : protocole, environnement temps reel, moniteur des portes, ordre de reveil.
#   3. La demonstration demo_prof repetee N fois de suite (defaut 3) : memes decisions,
#      budget tenu, 0 deadline manquee, duree totale sous 10 minutes.
#   4. Avec --complet : chaque etape M1 a M8 relancee sur une copie du depot (les resultats
#      du depot ne sont pas touches), code de sortie et duree de chacune (environ 25 min).
#   5. tools/fin_rapport.py : results/fin.md.
# Usage : sudo scripts/validation.sh [--complet] [N]      (ou : sudo make fin)
set -uo pipefail

cd "$(dirname "$0")/.."
COMPLET=0
N=3
for a in "$@"; do
    case "$a" in
        --complet) COMPLET=1 ;;
        [0-9]*)    N="$a" ;;
        *) echo "usage : sudo scripts/validation.sh [--complet] [N]" >&2; exit 1 ;;
    esac
done
[ "$(id -u)" = 0 ] || { echo "validation : root requis (SCHED_FIFO) : sudo make fin" >&2; exit 1; }

PROPRIETAIRE="$(stat -c %U .)"
export PYTHON="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
SORTIE=results/fin
rm -rf "$SORTIE"
mkdir -p "$SORTIE"
ETAPES="$SORTIE/etapes.txt"           # nom code duree_s : lu par tools/fin_rapport.py
: > "$ETAPES"
DEBUT=$(date +%s.%N)

etape() {   # etape NOM FICHIER commande... : execute, journalise, note code et duree
    local nom="$1" f="$2"
    shift 2
    local t0 t1 c=0
    t0=$(date +%s.%N)
    "$@" > "$f" 2>&1 || c=$?
    t1=$(date +%s.%N)
    printf '%s %d %.1f\n' "$nom" "$c" "$(echo "$t1 - $t0" | bc)" >> "$ETAPES"
    printf '  %-24s code %d  %6.1f s\n' "$nom" "$c" "$(echo "$t1 - $t0" | bc)"
}

echo "=== 1. Compilation depuis zero ==="
make -s clean
etape compilation "$SORTIE/compilation.txt" make all

echo "=== 2. Tests ==="
etape test_protocole "$SORTIE/test_protocole.txt" ./build/test_protocole
etape rt_check       "$SORTIE/rt_check.txt"       ./build/rt_check
etape test_gates     "$SORTIE/test_gates.txt"     ./build/test_gates
etape test_bande     "$SORTIE/test_bande.txt"     ./build/test_bande --cpu 0 --essais 200

echo "=== 3. Demonstration demo_prof, $N fois de suite ==="
T_DEMO=$(date +%s.%N)
for k in $(seq 1 "$N"); do
    etape "demo_$k" "$SORTIE/demo_$k.txt" ./scripts/run_all.sh demo_prof --sortie "$SORTIE/demo_$k"
done
printf 'demonstrations %d %.1f\n' 0 "$(echo "$(date +%s.%N) - $T_DEMO" | bc)" >> "$ETAPES"

if [ "$COMPLET" = 1 ]; then
    echo "=== 4. Etapes M1 a M8 sur une copie du depot ==="
    COPIE="$(mktemp -d /tmp/smart-airport-validation.XXXX)"
    tar --exclude=./build --exclude=./results/fin -cf - . | tar -xf - -C "$COPIE"
    for m in m1 m2 m3 m4 m5 m6 m7 m8; do
        etape "$m" "$SORTIE/$m.txt" make -C "$COPIE" -s "$m" PY="$PYTHON"
    done
    rm -rf "$COPIE"
fi

printf 'total %d %.1f\n' 0 "$(echo "$(date +%s.%N) - $DEBUT" | bc)" >> "$ETAPES"

echo "=== 5. Rapport ==="
"$PYTHON" tools/fin_rapport.py --dossier "$SORTIE" --sortie results/fin.md
code=$?
chown -R "$PROPRIETAIRE" "$SORTIE" results/fin.md build 2>/dev/null || true
exit "$code"

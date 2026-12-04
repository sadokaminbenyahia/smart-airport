#!/usr/bin/env bash
# M5 : RM, DM et EDF.
#   1. auto-test du simulateur (R = 5, 15, 40 ; cas du cours ; noeud A x 4)
#   2. executions reelles avec build/sched, threads epingles sur un coeur, SCHED_FIFO,
#      coeur garde eveille (--eveil) :
#      exemple de l'enonce, cas du cours, noeud A x 4, montee en charge U = 0,5 .. 1,2
#   3. rapport : analyse, simulation, comparaison, chronogrammes (results/m5/)
# A lancer en root (SCHED_FIFO, mlockall, pthread_setschedprio pour EDF).
# Usage : scripts/run_m5.sh [cpu]
set -euo pipefail

cd "$(dirname "$0")/.."
CPU="${1:-0}"
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
if [[ "$(id -u)" -ne 0 ]]; then
    echo "run_m5 : pas root, les threads tourneront en SCHED_OTHER : mesures sans valeur" >&2
fi

make -s build/sched
REEL=results/m5/reel
rm -rf "$REEL"
mkdir -p "$REEL"

"$PY" tools/simulateur.py test
echo "sched_rt_runtime_us = $(cat /proc/sys/kernel/sched_rt_runtime_us) (sur $(cat /proc/sys/kernel/sched_rt_period_us))"

executer() {        # executer FICHIER POLITIQUE DUREE_MS SPEC
    local fichier="$1" pol="$2" duree="$3" spec="$4"
    ./build/sched --taches "$spec" --politique "$pol" --duree "$duree" --cpu "$CPU" --eveil \
        --jobs "$REEL/${fichier}_jobs.csv" --segments "$REEL/${fichier}_segments.csv" \
        | grep -E "total" | sed "s/^ *total/  ${fichier} :/"
}

echo "=== Jeux de reference ==="
for pol in rm dm edf; do
    executer "enonce_$pol" "$pol" 1000 "$("$PY" tools/simulateur.py spec enonce)"
done
for jeu in cours_ab cours_ab_95; do
    for pol in rm edf; do
        executer "${jeu}_$pol" "$pol" 700 "$("$PY" tools/simulateur.py spec "$jeu")"
    done
done
for pol in rm dm; do
    executer "noeud_a_x4_$pol" "$pol" 2000 "$("$PY" tools/simulateur.py spec noeud_a_x4)"
done

echo "=== Montee en charge (noeud A, U = 0,5 .. 1,2, 2 s par essai) ==="
for u in 0.5 0.6 0.7 0.8 0.9 1.0 1.1 1.2; do
    centiemes="$(printf '%.0f' "$(echo "$u * 100" | bc)")"
    spec="$("$PY" tools/simulateur.py spec noeud_a --u "$u")"
    for pol in rm dm edf; do
        executer "charge_${pol}_${centiemes}" "$pol" 2000 "$spec"
    done
done

echo "=== Rapport ==="
"$PY" tools/simulateur.py rapport --reel "$REEL" --sortie results/m5
chown -R "$PROPRIETAIRE" results/m5 2>/dev/null || true

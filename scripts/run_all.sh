#!/usr/bin/env bash
# M8 : la demonstration complete d'une seule commande.
#   B (IA, Python), puis D, C et A dans le desordre : chaque noeud retente ses connexions
#   tant que ses pairs ne sont pas la. Puis l'injecteur rejoue le scenario ; A s'arrete apres
#   le delai de grace, C et D quand A s'en va. Enfin tools/chronologie.py fusionne les journaux
#   et tools/questions_jury.py repond aux questions du jury (DIR/questions.md).
#
# Usage : scripts/run_all.sh [SCENARIO] [options]
#   SCENARIO            nom dans scenarios/ (defaut : demo_prof)
#   --un-processus      A, C, D dans un seul processus (--role all) au lieu de trois
#   --ia-coupee         B recoit sans repondre : C applique sa regle de repli
#   --acceleration X    rejoue plus vite (defaut : celle du scenario) ; sert a la surcharge
#   --sortie DIR        dossier des journaux (defaut : results/run/SCENARIO)
#   --cpu N             coeur unique de tous les processus (defaut : 0)
#   --court             n'affiche que le tableau evenement -> decision
#   --grace MS          delai apres le dernier evenement (defaut : celui du scenario, ou 1500)
#   --entree tri|fifo   tri a l'entree de T0 en surcharge (defaut : tri) ou ordre d'arrivee
# Code de sortie : 0 si aucune deadline manquee dans aucun processus, 2 sinon, 1 si erreur.
# En root : SCHED_FIFO. Sinon : SCHED_OTHER, les mesures ne valent rien mais tout tourne.
set -euo pipefail

cd "$(dirname "$0")/.."
SCENARIO=demo_prof
MODE=reparti
IA_COUPEE=0
ACCEL=""
SORTIE=""
CPU=0
COURT=""
GRACE=""
ENTREE=tri
while [[ $# -gt 0 ]]; do
    case "$1" in
        --un-processus) MODE=un ;;
        --ia-coupee)    IA_COUPEE=1 ;;
        --acceleration) ACCEL="$2"; shift ;;
        --sortie)       SORTIE="$2"; shift ;;
        --cpu)          CPU="$2"; shift ;;
        --court)        COURT="--court" ;;
        --grace)        GRACE="$2"; shift ;;
        --entree)       ENTREE="$2"; shift ;;
        -h|--help)      sed -n '2,18p' "$0"; exit 0 ;;
        -*)             echo "run_all : option inconnue $1" >&2; exit 1 ;;
        *)              SCENARIO="$1" ;;
    esac
    shift
done
FICHIER="scenarios/${SCENARIO}.json"
[[ -f "$FICHIER" ]] || { echo "run_all : $FICHIER introuvable" >&2; exit 1; }
SORTIE="${SORTIE:-results/run/$SCENARIO}"

PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
RT="--rt"
if [[ "$(id -u)" -ne 0 ]]; then
    echo "run_all : pas root, les threads tourneront en SCHED_OTHER" >&2
    RT=""
fi

make -s build/airport
rm -rf "$SORTIE"
mkdir -p "$SORTIE"

# Options tirees du scenario : acceleration, bus occupes, donnees, delai de grace.
read -r SC_ACCEL SC_BUS SC_DONNEES SC_GRACE < <("$PY" -c 'import json, sys
sc = json.load(open(sys.argv[1]))
print(sc.get("acceleration", 60), sc.get("bus_occupes", "-"), sc.get("donnees", "scenarios/aeroport"),
      sc.get("grace_ms", 1500))' "$FICHIER")
ACCEL="${ACCEL:-$SC_ACCEL}"
GRACE="${GRACE:-$SC_GRACE}"
OPTS=(--acceleration "$ACCEL" --donnees "$SC_DONNEES" --cpu "$CPU" --entree "$ENTREE")
[[ "$SC_BUS" != "-" ]] && OPTS+=(--bus-occupes "$SC_BUS")
[[ -n "$RT" ]] && OPTS+=("$RT")

PIDS=()
arreter_tout() {
    for p in "${PIDS[@]}"; do kill -TERM "$p" 2>/dev/null || true; done
}
trap arreter_tout EXIT

attendre_port() {   # attendre_port PORT : jusqu'a 10 s
    for _ in $(seq 1 100); do
        if (exec 3<>/dev/tcp/127.0.0.1/"$1") 2>/dev/null; then return 0; fi
        sleep 0.1
    done
    return 1
}

attendre_ligne() {  # attendre_ligne MOTIF FICHIER... : jusqu'a 20 s
    local motif="$1"; shift
    for _ in $(seq 1 200); do
        local ok=1
        for f in "$@"; do grep -q "$motif" "$f" 2>/dev/null || ok=0; done
        [[ $ok -eq 1 ]] && return 0
        sleep 0.1
    done
    echo "run_all : '$motif' absent de $*" >&2
    return 1
}

echo "=== $SCENARIO : $([[ $MODE == reparti ]] && echo 'A, C, D en 3 processus' || echo 'A, C, D en 1 processus'),"\
     "IA $([[ $IA_COUPEE == 1 ]] && echo coupee || echo active), acceleration x$ACCEL ==="

# 1. B d'abord : C l'interroge des la premiere decision.
B_OPTS=(--port 5001 --verbeux)
[[ $IA_COUPEE == 1 ]] && B_OPTS+=(--muet)
"$PY" node_b_ai/server.py "${B_OPTS[@]}" > "$SORTIE/b.txt" 2>&1 &
PB=$!
PIDS+=("$PB")
attendre_port 5001 || { echo "run_all : B ne demarre pas" >&2; exit 1; }

# 2. Les noeuds C/POSIX, dans le desordre (D, C, A) : connexions refusees au debut, reprises.
CODES=()
if [[ $MODE == reparti ]]; then
    ./build/airport --role d "${OPTS[@]}" --mesures "$SORTIE/d.md" > "$SORTIE/d.log" 2>&1 & PD=$!
    sleep 0.3
    ./build/airport --role c "${OPTS[@]}" --mesures "$SORTIE/c.md" > "$SORTIE/c.log" 2>&1 & PC=$!
    sleep 0.3
    ./build/airport --role a --sessions 1 --grace "$GRACE" "${OPTS[@]}" \
        --mesures "$SORTIE/a.md" > "$SORTIE/a.log" 2>&1 & PA=$!
    PIDS+=("$PD" "$PC" "$PA")
    attendre_ligne "relie a ses pairs" "$SORTIE/a.log" "$SORTIE/c.log" "$SORTIE/d.log"
    NOEUDS=(a c d)
    PROCS=("$PA" "$PC" "$PD")
else
    ./build/airport --role all --sessions 1 --grace "$GRACE" "${OPTS[@]}" \
        --mesures "$SORTIE/all.md" > "$SORTIE/all.log" 2>&1 & PALL=$!
    PIDS+=("$PALL")
    NOEUDS=(all)
    PROCS=("$PALL")
fi

# 3. L'injecteur (il retente lui aussi tant que A n'ecoute pas).
"$PY" sim/injecteur.py "$FICHIER" --port 5000 --acceleration "$ACCEL" > "$SORTIE/injecteur.txt" 2>&1 \
    || { echo "run_all : injecteur en erreur" >&2; cat "$SORTIE/injecteur.txt" >&2; exit 1; }

# 4. Fin : A apres la grace, C et D quand A s'en va.
PIRE=0
for i in "${!PROCS[@]}"; do
    c=0
    wait "${PROCS[$i]}" || c=$?
    CODES+=("${NOEUDS[$i]}=$c")
    (( c > PIRE )) && PIRE=$c
done
kill -TERM "$PB" 2>/dev/null || true
wait "$PB" 2>/dev/null || true
PIDS=()
echo "${CODES[*]}" > "$SORTIE/codes.txt"

# 5. Chronologie fusionnee.
"$PY" tools/chronologie.py --dossier "$SORTIE" $COURT || true
# 6. Les questions du jury, chiffrees sur cette execution (pas pendant une campagne).
[ -z "$COURT" ] && { "$PY" tools/questions_jury.py --dossier "$SORTIE" > /dev/null && echo "--- questions du jury : $SORTIE/questions.md"; } || true
echo "--- codes de sortie : ${CODES[*]} (0 = aucune deadline manquee, 2 = depassement)"
echo "--- journaux et mesures : $SORTIE"
chown -R "$PROPRIETAIRE" "$SORTIE" 2>/dev/null || true
exit "$PIRE"

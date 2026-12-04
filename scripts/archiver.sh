#!/usr/bin/env bash
# FIN : archive du livrable, dist/smart-airport-AAAAMMJJ.zip.
#   Code (C et Python), scenarios et donnees, generateurs, modele (cloud/model.joblib),
#   resultats (results/), rapport (rapport/, dont rapport.html et rapport.pdf), README.
#   Sans : build/ (binaires, refaits par make), caches Python, dist/, results/run/ (essais).
# Usage : scripts/archiver.sh     (ou : make archive)
set -euo pipefail

cd "$(dirname "$0")/.."
PROPRIETAIRE="$(stat -c %U .)"
PY="${PYTHON:-$(getent passwd "$PROPRIETAIRE" | cut -d: -f6)/.venvs/smart-airport/bin/python}"
[ -f rapport/rapport.html ] || echo "archiver : rapport/rapport.html absent, lancer d'abord make rapport" >&2
mkdir -p dist
SORTIE="dist/smart-airport-$(date +%Y%m%d).zip"
rm -f "$SORTIE"

"$PY" - "$SORTIE" <<'EOF'
import sys, zipfile
from pathlib import Path

sortie = Path(sys.argv[1])
exclus_dossiers = {"build", "dist", "__pycache__", ".git", ".pytest_cache"}
exclus_chemins = {Path("results/run")}
n, taille = 0, 0
with zipfile.ZipFile(sortie, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for f in sorted(Path(".").rglob("*")):
        if not f.is_file() or set(f.parts) & exclus_dossiers or f.suffix in (".pyc", ".o"):
            continue
        if any(f.is_relative_to(e) for e in exclus_chemins):
            continue
        z.write(f, Path("smart-airport") / f)
        n, taille = n + 1, taille + f.stat().st_size
print(f"archiver : {sortie} ({n} fichiers, {taille // 1024} Ko avant compression, "
      f"{sortie.stat().st_size // 1024} Ko compresse)")
EOF
chown -R "$PROPRIETAIRE" dist 2>/dev/null || true

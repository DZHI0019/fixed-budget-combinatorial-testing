#!/usr/bin/env bash
set -euo pipefail
INPUT="${1:-$(dirname "$0")/../test-plan.csv.gz}"
INPUT="$(realpath "$INPUT")"
cd "$(dirname "$0")"
LEAN="${LEAN:-lean}"
export LEAN_PATH=.
"$LEAN" --version
for module in Tables Core Cover Exceptional Geometry Indexed SeedCheck CornerCheck Final; do
  printf 'Compiling %s\n' "$module"
  "$LEAN" -DwarningAsError=true -o "$module.olean" "$module.lean"
done
printf 'Exporting formal matrix\n'
"$LEAN" --run Indexed.lean
python3 check_export.py "$INPUT"

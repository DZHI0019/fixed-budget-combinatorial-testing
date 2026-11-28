#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../six-level/2217"
SHARD="${1:?Provide a shard index 0..127}"
if [[ ! "$SHARD" =~ ^(0|[1-9][0-9]{0,2})$ ]] || (( SHARD > 127 )); then
  echo "Invalid shard: $SHARD" >&2; exit 2
fi
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
cc -O3 -pthread -o "$TMP/ca_verify" ca_verify.c
gzip -dc test-plan.csv.gz > "$TMP/array.csv"
"$TMP/ca_verify" "$TMP/array.csv" 3 6 "${THREADS:-2}" "$SHARD/128" --fail-fast | tee "$TMP/shard.log"
python3 - "$TMP/shard.log" "$SHARD" <<'PY'
import math, re, sys
s=int(sys.argv[2]);n=10609
line=open(sys.argv[1]).read()
match=re.search(r'VERIFIED.*?all (\d+) column sets fully cover all (\d+) tuples',line)
assert match and 'N=2217' in line and 't=3' in line and 'k=10609' in line and 'v=6' in line
assert int(match[1]) == sum(math.comb(n-j-1,2) for j in range(s,n-2,128))
assert int(match[2]) == 216
print('PASS: exact generic shard',s,'of 128')
PY

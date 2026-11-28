#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../six-level/2217"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# Check the stored research artifacts (not generated build products).
sha256sum -c SHA256SUMS
python3 construct_free.py "$TMP/fresh.csv.gz"
# Do not require the regenerated gzip container to use the same zlib bitstream.
python3 - "$TMP/fresh.csv.gz" <<'PY'
import gzip, hashlib, sys
with gzip.open('test-plan.csv.gz','rb') as a, gzip.open(sys.argv[1],'rb') as b:
    for x in iter(lambda: a.read(1024*1024), b''):
        assert b.read(len(x)) == x, 'regenerated CSV differs'
    assert not b.read(1), 'regenerated CSV has trailing bytes'
print('PASS: regenerated and published decompressed CSV bytes are identical')
PY
python3 verify_free.py test-plan.csv.gz
python3 verify_private.py test-plan.csv.gz private_witnesses.csv
python3 verify_recorded_logs.py

# Independent unrestricted C verifier, with positive and two negative controls.
cc -O3 -pthread -o "$TMP/ca_verify" ca_verify.c
"$TMP/ca_verify" controls/positive.csv 3 6 1 --fail-fast > "$TMP/positive.log"
grep -q '^VERIFIED' "$TMP/positive.log"
for name in deleted changed; do
    set +e
    "$TMP/ca_verify" "controls/$name.csv" 3 6 1 --fail-fast > "$TMP/$name.log"
    rc=$?
    set -e
    test "$rc" -eq 1
    grep -q '^NOT A COVERING ARRAY' "$TMP/$name.log"
done
echo 'PASS: generic verifier positive and negative controls'
# Replay the weighted certificate against the committed rational table.
(cd lower_bound && python3 verify_weighted.py)

#!/usr/bin/env bash
set -u
cd "$(dirname "$0")"
mkdir -p exact_logs
exec 9>exact_logs/runner.lock
flock -n 9 || exit 0
for i in $(seq 0 127); do
  n=$(printf '%03d' "$i")
  log="exact_logs/shard_${n}.log"
  if [ -s "$log" ] && grep -q '^VERIFIED' "$log"; then continue; fi
  if [ -f exact_logs/FAILED ]; then exit 1; fi
  { time ./ca_verify array.csv 3 6 8 "$i/128" --fail-fast > "$log.partial"; } 2> "exact_logs/shard_${n}.timing"
  rc=$?
  if [ "$rc" -ne 0 ]; then printf '%s %s\n' "$i" "$rc" > exact_logs/FAILED; exit "$rc"; fi
  if ! grep -q '^VERIFIED' "$log.partial"; then echo "$i unexpected output" > exact_logs/FAILED; exit 2; fi
  mv "$log.partial" "$log"
done
python verify_shards.py > exact_logs/summary.txt

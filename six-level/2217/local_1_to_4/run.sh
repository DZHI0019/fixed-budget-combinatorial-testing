#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
gzip -dc ../test-plan.csv.gz > array.csv
export OMP_NUM_THREADS="${OMP_NUM_THREADS:-4}"
for f in local_merge verify_local_merge constant_witness verify_three_const; do
 c++ -O3 -fopenmp -o "$f" "$f.cpp"
 "./$f"
done
python3 verify_residual.py
for f in correction_four_scan correction_four_ap correction_four_ap3 correction_four_pair2 verify_correction_four fixed_constant_four verify_fixed_constants anchored_four_scan verify_anchored_scan; do
 c++ -O3 -fopenmp -o "$f" "$f.cpp"
 if [ "$f" = verify_anchored_scan ]; then
   "./$f" 2>&1 | tee verify_anchored_scan.log
 else
   "./$f"
 fi
done
python3 verify_anchored_residual.py
python3 check_counts.py

#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
gzip -dc ../test-plan.csv.gz > array.csv
for file in local_merge verify_local_merge constant_witness; do
  c++ -O3 -o "$file" "$file.cpp"
  "./$file"
done
c++ -O3 -fopenmp -o verify_three_const verify_three_const.cpp
OMP_NUM_THREADS="${OMP_NUM_THREADS:-4}" ./verify_three_const
python3 verify_residual.py

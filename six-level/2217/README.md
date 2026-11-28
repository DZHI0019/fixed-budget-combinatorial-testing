# Six-level strength-three covering array: 2,217 rows × 10,609 columns

Soma · 2026-11-28 · Research conducted with GPT-6.2 assistance, including independent verification; not peer reviewed.

The exported matrix is a constructive upper bound: **404 ≤ CAN(3,10609,6) ≤ 2217**. Every three distinct columns cover all 216 triples of symbols in {0,…,5}. This saves 123 rows (5.26%) from the earlier 2340-row array in the parent directory. Neither global optimality nor worldwide priority is asserted.

[Formal coverage proof (Lean 4)](formal_lean4/README.md) · [Repository quick verification](../../scripts/check_2217.sh) · [License scope](../../LICENSES.md)

## Construction

Columns index (a,b) ∈ F103² in order 103a+b. Six constant rows are shared by three 618-row cyclotomic blocks on a, b, a+b. The nonzero projected differences use the discrete logarithm base 5 modulo 103, reduced modulo 6. On the zero fibre, the generator replaces the usual arbitrary value by a function of 2a+b. Three 120-row projective correction charts cover the equal-displacement exceptional triangles; the three absorbed charts' rows 0, 120, 240 are removed. Thus N=6+3×618+357=2217. The exact colourings are included in colors.txt. The known cyclotomic seed is credited to C. J. Colbourn, DOI 10.1007/s10623-009-9333-8; projective transformations/perfect hash methods appear in DOI 10.1023/A:1008379710317. This is a particular construction, not a claim of invention of these methods.

## Independent verification and exact data

- Full generic verification: **128/128** disjoint shards, 198,952,444,184 column triples and 42,973,727,943,744 required assignments, zero missing. All logs and counts are included; no sampling. The independent structural checker reads every cell, checks all 176,851 distinct seed triples and 10,506 ordered exceptional representatives. `controls/` contains positive and two deliberate negative controls.
- Lean formalization: [nine proof modules and exact export comparison](formal_lean4/README.md) prove the indexed coverage proposition. The proof uses five `native_decide` finite checks, not a kernel-only proof of all enumerated bits, and does not establish global minimality or the 404 lower bound.
- Data: `test-plan.csv.gz`, headerless CSV, symbols 0–5; raw row-major symbols as bytes SHA-256 `be35148b13f2f01a041657717cab772bcb4a94b872b0d4d04a0cbed5eabd5d5b`; gzip SHA-256 `1eea3e8a35d1bd6c6c41827daa1d925ad196c9febd7be50a9b65b0651d4d6634`.
- Local irreducibility: every selected set of 1, 2, 3 or 4 rows cannot be replaced by fewer arbitrary rows while retaining all other rows. Exact enumerations cover 2,456,436 pairs, 1,813,668,580 triples, and 1,003,865,559,030 four-row sets through verified symmetry. See `local_1_to_4/README.md`; this property does not imply global optimality.
- Independently replayed lower bound: `lower_bound/PROOF.md` excludes all 403-row arrays and thus every smaller array by padding. The rational finite certificate covers 612 marginal profiles and 70 weight choices.

## Reproduction (Python 3, NumPy, C/C++ compiler, OpenMP for local proof)

```sh
python3 construct_free.py fresh.csv.gz
sha256sum test-plan.csv.gz fresh.csv.gz
python3 verify_free.py test-plan.csv.gz
python3 verify_private.py test-plan.csv.gz private_witnesses.csv
python3 verify_recorded_logs.py
# Independent generic full replay; much slower than structural verifier.
gzip -dc test-plan.csv.gz > array.csv
cc -O3 -pthread -o ca_verify ca_verify.c
bash exact_runner.sh
python3 verify_shards.py
# Local proof replay
(cd local_1_to_4 && bash run.sh)
# Lower bound replay
(cd lower_bound && python3 lower_bound.py --max-n 88 --table bounds.json && python3 verify_weighted.py)
```

## Comparison and trust boundary

The ca-tools snapshot `b68996787557cb79153f2d0ca9640aa821c57e52` (2026-11-28) still lists 2,900 at 12,500 columns for t=3 and v=6; deleting columns gives that upper bound at 10,609. Colbourn's historical 2,492 at 10,000 is a different width. Public GitHub/research searches were refreshed on 2026-11-28 and located no matching qualifying smaller construction; absence of search results does not prove priority. The same ca-tools head and no open PRs were observed in the final refresh. See `prior-art.md` for detailed earlier search scope. No externally reviewed submission or new peer-review claim is made.

The independent generic checker is Christopher Smolen's `ca_verify.c`, unchanged, from [pinned ca-tools source](https://github.com/chrispbsmolen/ca-tools/tree/b68996787557cb79153f2d0ca9640aa821c57e52), Git blob `a92e5712496572c02fdd1a17ae33be847fc42096`; MIT notice in `LICENSE-ca-tools.txt`. The ca-tools compiled data are CC BY 4.0 [source terms](../LICENSE-DATA-upstream.txt); benchmark attribution to the table and named original sources. The original covering arrays are separately licensed CC BY 4.0 by SOMA; see [license scope](../../LICENSES.md). The upstream code and data notices remain unchanged.

Two independently audited Codex research rounds found no valid smaller matrix. In particular, for one fixed incomplete 2169-row base, at least 33 arbitrary repair rows are needed; this leaves 33–47 additions potentially able to beat 2217. That is not a bound for unrestricted constructions. No invalid matrix is labelled a covering array here.

## Automated checks

Run `bash scripts/check_2217.sh` from the repository root for the structural, regeneration, witness, recorded-log, rational-certificate and generic-control checks; the normal CI also replays the independent Lean proof. The [manual generic-shard workflow](https://github.com/DZHI0019/fixed-budget-combinatorial-testing/actions/workflows/full-generic-shard.yml) verifies one user-selected shard of the full enumeration. A full replay requires all 128 indices; routine CI does not repeat that expensive computation. The earlier 128/128 published verification remains the recorded exhaustive run.

# Combinatorial Coverage and Fault Detection under a Fixed Budget

Soma · Research assisted by GPT 6.2 · 2026-11-26 · Not peer reviewed

[中文 README](README.md) · [License scope](LICENSES.md) · [Read the original Chinese paper (PDF)](paper/paper-zh.pdf) · [View the optimal 12 configurations](lower/settings.csv) · [Replay the exhaustive upper-bound computation](upper/UPPER.md)

**Covering-array update (2026-11-28):** [CA(2217; 3, 10609, 6), construction, exact verification and bounds](six-level/2217/README.md). The verified construction improves the earlier 2,340-row array by 123 rows. The independently checked bounds are 404 ≤ CAN(3,10609,6) ≤ 2217; neither global optimality nor worldwide priority is claimed.

In the fixed 14-field model of JHipster 3.6.1, the optimal pairwise coverage achievable with 12 configurations is 642. On the independent MinePump benchmark, two plans each test 12 configurations and cover all 60 feasible pairs. The first misses all eight historical failing configurations; the second hits all eight. Exact endpoints and verification programs for four external benchmarks are provided in the [external validation report](transfer/README.md). All experiments are retrospective. Counts of failing configurations, failure events, and fault categories are distinct measures. The six-level covering array is a separate mathematical construction, documented under `six-level` and `formal`.

[![CA2217 reproducibility](https://github.com/DZHI0019/fixed-budget-combinatorial-testing/actions/workflows/reproducibility.yml/badge.svg)](https://github.com/DZHI0019/fixed-budget-combinatorial-testing/actions/workflows/reproducibility.yml)

## Evidence and trust boundaries

| Result | How to verify |
|---|---|
| 12 actual JHipster configurations cover 642 pairs | Recompute the score row by row from the original CSV. All 26,256 rows were converted losslessly into a Lean representation; the kernel verifies the score of the specific plan and the general upper bound of 648. The correspondence between the encoded rows and the original file is separately checked using Python and file hashes. |
| JHipster cannot reach 643 pairs | Integer search excludes 29 equivalence classes. Histograms were independently enumerated, symmetries checked, and pruning code tested at boundaries. `upper/formal/LossIdentity.lean` proves the identity linking the objective and loss, and the necessary condition for pruning. The complete C# enumerator and histogram conversion have not been formalized. |
| Minimum and maximum numbers of historical failing configurations hit by plans with full pairwise coverage in four benchmarks | `transfer/formal/Transfer.lean` verifies the endpoint plans and universal bounds. `transfer/formal/MinePumpMinimum.lean` checks the complete configuration space of six Boolean switches and proves that full three-way coverage needs at least 12 rows. Both modules use the Lean standard library and finite computation checked by the kernel. |
| The improved six-level construction has 2,217 rows, 10,609 columns, and strength three | Independent structural verification and all 128 generic shards passed without gaps. Lean 4 proves the indexed coverage proposition `CA2217.CA_2217_3_10609_6` using five native finite computations with an explicit trust boundary. Its 23,520,153 exported cells match the published array byte for byte. [Proof, log and replay](six-level/2217/formal_lean4/README.md). |
| The original six-level construction has 2,340 rows, 10,609 columns, and strength three | `formal/GridResult.lean` gives the full existence theorem. The geometric reduction is kernel-checked. Four finite facts use Lean's `native_decide`; its trust boundary includes compiler computations, and the source and kernel output identify all four. An independent Python program also checks the 24,825,060 cells of the full CSV. |

## Replaying the exact JHipster result

Download the original CSV from the researchers' [pinned GitHub commit](https://github.com/xdevroey/jhipster-dataset/blob/5e6103044c968561ad3f68d07f4f70982b7a718b/v3.6.1/test/jhipster3.6.1-testresults.csv) and save it as `jhipster.csv` in the repository root. Its SHA-256 is `fb842702e78a9db71687822d7e4950729c28a7a0d17c3e67c8357d8f7da6157a`. Run the following commands from the repository root. Python 3.11+ is required. The exhaustive upper-bound search additionally requires the .NET 10 SDK, or the Windows .NET Framework C# compiler. The `--csc` option in `upper/rerun.py` accepts an absolute path to `csc.exe`.

~~~sh
python lower/check.py jhipster.csv lower/best17.txt reproduced-plan.json
python lower/historical_baseline.py jhipster.csv lower/plan642.json
python upper/check_run.py upper/proofrun/top.txt upper/proofrun/excludes643.log 643
python upper/rerun.py jhipster.csv upper/bound.json reproduced-upper.log --jobs 3
~~~

The third command checks whether the recorded output covers every representative. The fourth reruns the entire exclusion computation, regenerating the input from the CSV and recompiling the program. The final class takes the longest. [Independent upper-bound audit](lower/upper-audit.md) describes the independent checks against another enumeration method and known correct answers. The 12 settings are listed in [lower/settings.csv](lower/settings.csv).

## External validation

[transfer/README.md](transfer/README.md) documents the prespecified selection criteria, four excluded benchmarks, the number of genuinely feasible configurations for each project, random baselines, two discrepancies between reported counts and the original paper, and instructions for downloading the pinned archive. `transfer/frozen.json` contains plans frozen on the basis of configuration settings. `transfer/extreme-plans.json` and `transfer/minepump-threeway.json` instead contain plans produced after unblinding to demonstrate attainability. These serve different purposes. The results retain every included project. This benchmark does not include unseen software versions or prospective deployments.

[lower/tiebreak](lower/tiebreak/README.md) contains a further retrospective exploration. From a fixed candidate pool, select plans with maximum pairwise coverage, then break ties by maximizing three-way coverage. In JHipster, the original 642-point plan hits six known fault categories; the tied plan with the greatest three-way coverage hits four. This comparison does not establish a general fault-detection strategy.

## Formal verification

The toolchain is Lean 4.30.0-rc2, with mathlib pinned to commit `5450b53e5ddc75d46418fabb605edbf36bd0beb6`. The `formal` directory contains the Lake project and sources. With the correct version installed and dependencies cached, run `lake build` in that directory. Alternatively, use the supplied script and precompiled mathlib:

~~~sh
python formal/check_lean.py --lean-bin PATH_TO_LEAN_BIN --mathlib PATH_TO_MATHLIB Budget CensusData CensusResult Grid GridData GridFacts GridResult
~~~

Run these commands from the repository root to verify conversion of the CSV into the two groups of Lean data. The regenerated files can be compared byte for byte or by content with the frozen files in `formal`:

~~~sh
python formal/export_census.py jhipster.csv lower/plan642.json upper/bound.json --output regenerated-census
python formal/export_grid.py six-level/test-plan.csv.gz --output regenerated-grid.lean
python formal/verify_grid.py six-level/test-plan.csv.gz
~~~

To check the loss identity separately, run `lake env lean ../upper/formal/LossIdentity.lean` from the `formal` directory. The endpoint results, comparison tables, and minimum-row proof for the four external projects can be replayed following the [external validation instructions](transfer/README.md). Formal verification cannot independently establish the validity of empirical research design, authenticity of data collection, literature priority, or accuracy of source labels.

## Release and continuous verification

The [reproducibility workflow](https://github.com/DZHI0019/fixed-budget-combinatorial-testing/actions/workflows/reproducibility.yml) checks the 2217 artifacts, regeneration, structural verification, exclusive witnesses, recorded shard counts, generic-verifier positive and negative controls, the committed rational certificate for the 404 lower bound, and the separate Lean coverage proof. The 2217 proof requires only a digest-pinned Lean 4.30.0-rc2 toolchain, not mathlib. This workflow does not rerun every generic shard; use the [manual shard workflow](https://github.com/DZHI0019/fixed-budget-combinatorial-testing/actions/workflows/full-generic-shard.yml) for indices 0 through 127 or the documented local full replay. JHipster and external benchmark replays remain documented above and are not claimed to run automatically.

See [LICENSES.md](LICENSES.md) for the separate code, original array, and upstream material licensing scopes. Cite the exact commit, original sources, and disclosed AI assistance.

## Sources

- The JHipster population and historical fault categories originate in Halin et al.'s configuration-testing experiment. The field selection, objective definition, and proofs are given in this repository. [Original study](https://doi.org/10.1007/s10664-018-9635-4).
- The four external benchmarks come from Ferreira et al.'s SPLC Failure Observation Challenge. [Original study](https://splc2020.net/wp-content/uploads/2020/03/SPLC_2020_paper_1.pdf) · [Pinned archive](https://github.com/fischerJF/challenge/tree/eb6d88977219f1b090ab340b45b6bb3f10d30ce1).
- That three-way interactions can escape pairwise coverage is an established principle in combinatorial testing. The minimum of 12 rows for strength-three coverage of six Boolean factors is also known. This study contributes exact bounds, counterexamples, and replayable evidence for the specific datasets. [Kuhn et al., 2013](https://csrc.nist.gov/pubs/book/2013/06/introduction-to-combinatorial-testing/final) · [Lawrence et al., Table 1](https://tsapps.nist.gov/publication/get_pdf.cfm?pub_id=51256).
- [Six-level covering-array note](six-level/covering-array-note.md) documents the cyclotomic seed, construction precedents, and fixed-parameter tables for the original array. The improvement relative to the public tables examined was verified; worldwide novelty and global row optimality remain undetermined.

The [Chinese original paper](paper/paper-zh.pdf) remains unchanged. This English README is a translation and navigation guide, not an English edition of the full paper.

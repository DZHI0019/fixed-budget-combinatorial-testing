# Local irreducibility of CA(2217;3,10609,6)

Private reproducible checkpoint, 2026-11-28. Array SHA256 (row-major one-byte symbols): be35148b13f2f01a041657717cab772bcb4a94b872b0d4d04a0cbed5eabd5d5b.

Claim: Keeping every other row unchanged, no one row may be deleted, no two rows may be replaced by one, and no three rows may be replaced by two. This does NOT assert CAN(3,10609,6)=2217 or rule out any wider replacement.

Proof: an exclusive interaction (three column indices and symbols whose only covering row is r) becomes uncovered if r is deleted. If two exclusive interactions conflict at a shared column, no new row can cover both. Three pairwise conflicting exclusive interactions require at least three replacement rows. We generate a row-column witness table; its contents are validated against the actual full array, not assumed from the construction. The fixed array also has prior independently verified full coverage and every row has a private interaction (see existing checkpoint). A separate generic full coverage scan is pending.

- Exactly C(2217,2)=2,456,436 pair obstructions; independently verified 16,979 distinct row-column witnesses used by that pair scan.
- Exactly C(2217,3)=1,813,668,580 triples. 1,813,666,825 have a shared column with three different symbols, each forced by a directly validated exclusive interaction. The remaining 1,755 have explicit triangle certificates.
- The strengthened verifier independently checked 23,516,651 row-column witnesses (each checked for exclusivity using all actual rows). Residual certificates were verified on all 2217 actual rows.
- The two initial binary witness tables are regenerated locally, not required in this zip. C++ 17/GCC with OpenMP, Python 3 + NumPy, gzip, sha256sum; allow about 400 MB temporary disk, 350 MB RAM. Run bash run.sh. The frozen original logs show the results; scripts regenerate independent checks.
- General incompatibility-graph formulation is prior art: Sarkar and Colbourn, Two-stage algorithms for covering array construction, JCD 2019 DOI 10.1002/jcd.21657, arXiv:1606.06730 section 3.3. Recent related exact shrinking replacement census: Jared Haxton, Three-interaction obstruction certificates for covering-array row replacement, v0.1.0 (2026-11-26), https://github.com/jaredhaxton-cmd/covering-array-row-obstructions; different input arrays. No priority claimed for generic certificate method. This checkpoint documents a specific array and exhaustive result.

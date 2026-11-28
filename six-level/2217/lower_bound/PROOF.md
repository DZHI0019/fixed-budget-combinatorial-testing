# Independent certificate for CAN(3,10609,6) ≥ 404

The certificate excludes every 403-row array. Padding rows excludes every smaller size. It gives no candidate on the upper side. The computation uses integer arithmetic and rational comparisons. It neither reads the incumbent nor checks its triples.

## Counting row permutations in a fibre

Fix one symbol of a focal column. Its n rows form a strength-two array on K−1 = 10608 other columns. Each of the six symbol classes in any remaining column contains at least six rows, since it meets all six classes of a further column. Let E be the event, in a uniform ordering of the n distinguishable rows, that some class ends before another class begins. Events for two different columns cannot both hold. If A precedes B and C precedes D, then a row in A∩D and a row in B∩C would have to precede each other. Thus the sum of separation probabilities over all 10608 columns is at most one.

Here is the independent exact formula used in this directory. For fixed sizes (a_1,…,a_6), complement E by taking the class i whose first member is latest in the order. There are a_i choices for that member. Each other class j must contribute strictly between zero and a_j elements to the prefix. If exactly l elements precede the chosen member, the number of orders is

    a_i * l! * (n−l−1)! * [x^l] ∏_{j≠i} ((1+x)^{a_j} − 1 − x^{a_j}).

Sum over i,l and subtract from n! to obtain the favorable count. This derives the same event probability as the independently written inclusion-exclusion method of the literature branch. Exhausting all 709 possible sorted size profiles at n=62 gives an upper limit of 9024 columns. Row padding rules out every smaller row count. Every focal symbol in a strength-three array must therefore occur at least 63 times.

For each size profile let p be its separation probability, and let V = Σ(a_j−n/6)^2. By the preceding disjointness, the mean V in a fibre is at most B(n), the value of the nondecreasing upper hull of (p,V) at 1/10608. The scores and comparisons for this hull are exact integers or fractions. All profiles used by the checker have exact hulls in bounds.json.

## Converting the dispersion bounds into a rank obstruction

For outer column i, let D_i be the N × 6 symbol-incidence matrix and n_i its sorted vector of class sizes. Choose any six weights w in [0,1], of positive sum s. Set H_i = diag(w) − wwᵀ/s. Weighted scalar variance shows 0 ≤ H_i ≤ diag(w) ≤ I and H_i annihilates the all-ones vector. Write U_i = D_i H_i^{1/2}. If M = D_iᵀ D_j is the 6 × 6 contingency matrix of distinct columns, then

    ‖U_iᵀ U_j‖_F² ≤ Σ_a w_a Σ_b (M_ab − n_ia/6)².

In detail, right multiplication by H_j^{1/2} kills the row constant and is a contraction. Left multiplication by H_i^{1/2} contributes at most the diagonal form diag(w). Averaging over j ≠ i gives upper bound Σ_a w_a B(n_ia). Within a single column τ_i = tr(U_i U_iᵀ) = Σ n_a H_aa and d_i = ‖U_iᵀ U_i‖_F² = Σ n_a n_b H_ab².

The mean gram matrix T = (Σ_i U_i U_iᵀ)/K has dimension N. Positivity of ‖T − (t/N)I‖_F² gives tr(T²) ≥ (2t mean τ_i − t²)/N for any rational t. Comparison with the preceding diagonal and off-diagonal upper bounds shows a contradiction if every possible outer size profile has a valid choice of w for which

    [K/(K−1)] * (2t τ_i − t²)/N − d_i/(K−1) − Σ w_a B(n_ia) > 0.

For N=403, K=10609 and t=241, there are 612 sorted profiles with all n_a ≥ 63. Test the 70 weight choices with first two weights one and the remaining weights a nonincreasing sequence from {0,1/4,1/2,3/4,1}. Each profile passes. The least maximum gap is 1.454410829636782… at (63,63,64,71,71,71), using weights (1,1,1,1/4,1/4,1/4). The gap as an exact rational appears in weighted_replay.log.

## Replay

The verified programs require only Python 3's standard library. In this directory run

    python lower_bound.py --max-n 92 --table bounds.json
    python verify_weighted.py

Bounds beyond the largest 403−5·63 = 88 are unneeded, but are recorded in case a different rank bound uses them. verify_weighted.py also checks the permutation formula against direct enumeration on five small fixtures. The two-sided follow-up scripts capped.py and mutual.py use NumPy and SciPy, and record exploratory floating-point results only. They do not certify a stronger result.

This independent argument establishes the stated numerical lower bound. It does not establish novelty relative to all literature or the optimal row count.

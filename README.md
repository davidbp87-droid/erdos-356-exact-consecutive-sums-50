# Erdős #356 — exact f(N) for N = 43..50 (extension of the N ≤ 42 table)

**Finite partial result only.** This does not solve Erdős problem #356,
is not a complete solution, and #356 carries no prize, so nothing here
is prize-eligible (no emerald/diamond). The main question was already
answered in the literature (declared below).

Signed: David Balsa <davidbp87@gmail.com>. Publication consent: yes.
Produced with Muse (Meta) Spark 1.3 under David Balsa's authorisation;
David authorised the work and did not personally check the mathematics.
Not peer reviewed.

## Problem

Erdős problem #356 (Erdős–Graham): is there c > 0 such that for all large
N some integers 1 ≤ a_1 < ... < a_k ≤ N have at least c·N² distinct
consecutive sums Σ_{u≤i≤v} a_i? Answer: yes (Beker 2023,
arXiv:2311.10087), with upper bound (c4+o(1))N²,
c4 = (e²−1)/(2(e²+1)) ≈ 0.381. The permutation variant was settled by
Konieczny (2015, arXiv:1504.07156). Erdős–Graham also asked how many
consecutive integers > N can be represented as such a sum; nothing is
claimed about that here.

## Claim (exact finite computation)

Let f(N) = max over subsets a ⊆ [1,N] of the number of distinct nonempty
consecutive sums of a (in increasing order). Exact values for
N = 43..50, extending the table f(N), N ≤ 42, of
davidbp87-droid/erdos-356-exact-consecutive-sums-42 (EPAD VERIFIED
2026-12-27, f(42) = 542):

| N | 43 | 44 | 45 | 46 | 47 | 48 | 49 | 50 |
|---|----|----|----|----|----|----|----|----|
| f(N) | 570 | 597 | 619 | 650 | 672 | 696 | 728 | 755 |
| witness | [1..N]\{13} | [1..N]\{13} | [1..N]\{13} | [1..N]\{13} | [1..N]\{13} | [1..N]\{13} | [1..49]\{16} | [1..50]\{13,19} |

Full sequence N = 1..50:
1, 3, 5, 9, 12, 16, 21, 27, 33, 40, 47, 55, 63, 70, 77, 89, 101, 110,
123, 134, 146, 159, 171, 188, 202, 219, 237, 253, 269, 285, 303, 326,
346, 364, 384, 408, 432, 454, 473, 495, 518, 542, 570, 597, 619, 650,
672, 696, 728, 755.
f(50)/50² = 0.302. Note f(50) = 755 is attained by deleting two elements;
the best single deletion from [1..50] gives only 754.

## Method

Branch and bound in C (`bb356.c`, written for this package): elements
chosen in increasing order; consecutive sums are positive differences of
partial sums, maintained with exact multiplicities. Pruning bounds at a
node (both elementary, hence exact): (i) pairs bound — current distinct
count plus the number of not-yet-formed pairs of partial sums if all
remaining elements are taken; (ii) sum bound — distinct sums are positive
integers ≤ the largest attainable total sum. Initial lower bounds from
explicit witnesses (full set minus one/two elements, local search).
Node counts: N=43: 39,857,365; 44: 57,253,411; 45: 101,202,626;
46: 130,691,382; 47: 240,170,250; 48: 415,359,584; 49: 552,023,830;
50: 891,218,144. All runs under `nice -n 10`. Pilot checks reproduced
f(36) = 408, f(40) = 495, f(42) = 542 from the earlier table.

## Verification (adversarial, second implementation)

- `alt356.c`: independent branch and bound choosing elements in
  **descending** order (prepending; new sums x and x + prefix sums of the
  chosen suffix), same two elementary bounds. Agrees: f(30) = 285,
  f(36) = 408, f(43) = 570 (121,276,769 nodes), and f(44), f(45)
  (see `logs.txt`).
- `verify.py`: recounts every witness from the definition; brute force
  over all subsets for N ≤ 20 agrees with the table; negative controls
  (tampered value, full set at N=43) are rejected. ALL CHECKS PASS.
- Clean-copy test: `run.sh` in a fresh copy rebuilds and reruns the
  checks (see `logs.txt`).

## Novelty check (2026-12-28, before computing and before publishing)

Negative search, not a priority claim:

- OEIS: term searches for the sequence (…408, 432, 454, 473, 495, 518,
  542, 570…) located no matching sequence; hence no b-file/Links to read.
- Erdős Problem a Day #356: only the author's own N ≤ 42 submission
  (VERIFIED 2026-12-27; reviewer found no OEIS entry and no earlier
  table in a DataCite query of 27 Dec). No N ≥ 43 table located.
- Zenodo/DataCite and teorth/erdosproblems searches for #356 exact
  consecutive-sum tables: no relevant record located (Dec-2026 claims
  found concern #357, the distinct-sums variant, not this f(N)).
- Prior work declared: Beker 2023 (main question), Konieczny 2015
  (permutation variant), own N ≤ 42 table above.

## Reproduce

    gcc -O3 -o bb356 bb356.c
    nice -n 10 ./bb356 43 569        # prints best=570
    gcc -O3 -o alt356 alt356.c
    nice -n 10 ./alt356 43 569       # independent descending check
    python3 verify.py                # witnesses + brute force + controls
    ./run.sh                         # clean-copy style full check (N=43)

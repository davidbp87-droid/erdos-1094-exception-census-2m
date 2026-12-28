# Erdős #1094 — exact exception census for n ≤ 2,000,000

**Outcome class: finite partial result. Not a complete solution, no
prize, nothing prize-eligible.** Problem #1094 asks whether, for
n ≥ 2k, the least prime factor of C(n,k) is at most max(k, n/k) with
only finitely many exceptions. Erdős–Lacampagne–Selfridge conjectured
the complete exception list is the 14 pairs below. Finiteness and
completeness remain open.

## Claim (exact, by computer)

For every pair (n,k) with 2 ≤ 2k ≤ n ≤ 2,000,000, the least prime
factor of C(n,k) exceeds max(k, floor(n/k)) **if and only if** (n,k)
is one of

(7,3), (13,4), (14,4), (23,5), (44,8), (46,10), (47,10), (47,11),
(62,6), (74,10), (94,10), (95,10), (241,16), (284,28).

(k=1 is never an exception: C(n,1)=n.) No new exception was found;
in particular there is no exception with 284 < n ≤ 2,000,000.

## Method

An exception needs p ∤ C(n,k) for every prime p ≤ max(k, n/k).
For p=2, Lucas/Kummer: 2 ∤ C(n,k) iff k is a bitwise submask of n,
so the scan enumerates submask pairs only: 4,309,861,386 pairs in
8 checkpoint shards of width 250,000 (census.log). For odd primes
p ≤ max(k,n/k) it applies the Lucas digit test (chunk tables for
p = 3,5,7,11,13; direct digit loop beyond). Survivors after p=3:
62,023,871; after p=5: 4,097,380 (sums over shards in census.log).

## Verification (adversarial, second implementations)

- `verify.py`: direct `math.comb` + trial division census n ≤ 400;
  Legendre-valuation census n ≤ 500; the 14 exceptions confirmed by
  Legendre; negative controls (62,7), (63,6), (284,27), (285,28),
  (241,15), (100,10), (2000000,999983) and a mutated list rejected.
- `verify2.cpp`: independent Legendre floor-sum implementation (no
  Lucas tables), census n ≤ 50,000, 11,955,193 submask pairs,
  exactly the same 14 exceptions.
- `run.sh` reruns everything including the full 2,000,000 census
  (nice -n 10, 8 shards). Clean-copy run: see clean_copy.log.
- SHA256SUMS lists every file.

## Novelty check (2026-12-28, before computing and before publishing)

OEIS (terms of the exception list; no sequence/b-file/Links found),
Zenodo/DataCite, Erdős Problem a Day #1094 submissions (DotCSV
18 Dec 2026 analytic partials, UNVERIFIED), teorth database, and
Dec-2026 claims: a Lean classification for n ≤ 1000 with a
computation to n ≤ 3000 (ErdosSwarm, 14 Dec 2026); an editor's scan
k ≤ 300, n ≤ 100,000 (isitsolved, 29 Nov 2026); Riasat
arXiv:2612.35241 (21 Dec 2026) verifies the n > k² form for
k ≤ 300. No complete census over all k with n ≤ 2,000,000 was
located. A negative search is not a priority claim.

## Authorship and disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: produced with Muse (Meta) Spark 1.3; David authorised
the submission and did not personally check the mathematics.
No peer review.

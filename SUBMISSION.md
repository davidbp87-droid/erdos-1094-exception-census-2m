# Submission — Erdős #1094 (finite partial, not complete, no prize)

Repository: https://github.com/davidbp87-droid/erdos-1094-exception-census-2m

Claim: for 2 ≤ 2k ≤ n ≤ 2,000,000, the least prime factor of C(n,k)
exceeds max(k, floor(n/k)) iff (n,k) is one of the 14 known
Erdős–Lacampagne–Selfridge exceptions (7,3), (13,4), (14,4), (23,5),
(44,8), (46,10), (47,10), (47,11), (62,6), (74,10), (94,10),
(95,10), (241,16), (284,28). No exception with 284 < n ≤ 2,000,000.
Finiteness/completeness of the list remains open; this is a finite
census only.

Method: p=2 forces k a bitwise submask of n (Lucas); 4,309,861,386
submask pairs in 8 checkpoint shards tested against every prime
p ≤ max(k,n/k) by the Lucas digit test. Verification: verify.py
(direct comb census n≤400, Legendre census n≤500, negative
controls), verify2.cpp (independent Legendre implementation,
n≤50,000, same 14), clean-copy run.sh PASS, SHA256SUMS.

Novelty checked 2026-12-28 before computing and before publishing:
OEIS terms/b-file/Links (none found), Zenodo/DataCite, EPAD #1094,
teorth, Dec-2026 claims (Lean n≤1000 / computation n≤3000; scan
k≤300, n≤100,000; Riasat arXiv:2612.35241 k≤300 for n>k²). No
all-k census to n≤2,000,000 located; negative search ≠ priority.

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: Muse (Meta) Spark 1.3; David authorised the
submission and did not personally check the mathematics.
No peer review.

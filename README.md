# Erdős #415 — exact strict totient-pattern census to 2·10^8; F(n)=4 first at n=185,910,725

**Status (checked 2026-12-25):** Erdős Problem #415 (erdosproblems.com/415)
asks about ordering patterns of phi(m+1),...,phi(m+k) and
F(n) = largest k such that every ordering pattern of length k occurs in a
window ending by n. Pollack–Pomerance–Treviño (2013) refuted the stated
asymptotic for monotone blocks; Chojecki (2026, with GPT-5.4) and a Lean
formalisation by Nashar (Nov 2026, unrefereed) claim sharp asymptotics for
all strict patterns. This package is finite exact data under the **strict**
reading (distinct phi values; ties excluded). It does not settle the
asymptotic or weak-order questions. No prize.

## Result (exact census, windows ending at position <= 2·10^8)
Distinct strict patterns occurring, by window length k:

| N | k=4 (/24) | k=5 (/120) | k=6 (/720) | k=7 (/5040) |
|---|---|---|---|---|
| 10^5 | 18 | 44 | 112 | 324 |
| 10^6 | 18 | 45 | 116 | 375 |
| 10^7 | 18 | 45 | 117 | 386 |
| 10^8 | 21 | 57 | 148 | 465 |
| 2·10^8 | **24** | 64 | 160 | 493 |

The six k=4 patterns previously reported missing up to 2·10^6
(0132, 0231, 1032, 1320, 2301, 2310; rank tuples, 0 = smallest phi)
first occur ending at 37,182,148 / 111,546,438 / 46,881,838 /
140,645,505 / 37,182,145 / **185,910,725** respectively.
All six k=3 patterns occur by end position 315, and k=5 is incomplete
(64/120) at 2·10^8, hence for the strict reading

  F(n) = 3 for 315 <= n < 185,910,725,  and  F(n) = 4 for
  185,910,725 <= n <= 2·10^8.

Full first-occurrence table for k=4..7 (and missing patterns): census.log.

## Method / reproduction
Segmented phi sieve (all primes <= N) + sliding pairwise-comparison
bitmasks per k, with a separate tie mask. 
  gcc -O2 -o census415 census415.c -lm && nice -n 10 ./census415 200000000
  python3 verify415.py census.log
Verifier: brute-force distinct counts k=3..7 to 10^5, k=3 completion at
315, and direct phi-factorisation check of all 88 first-occurrence
witnesses for k=4,5. See ADVERSARIAL.md (a segmented-sieve bug using only
primes <= sqrt(N) was caught by the brute-force control and fixed).

## Novelty check (2026-12-25)
Prior finite data found: 18/24 k=4 patterns up to 2·10^6 and F(1000)=3
(Thesis/Erdos415 formalisation notes); Chojecki/Nashar 2026 asymptotic
claims. OEIS, Zenodo/DataCite and web searches for #415 found no larger
exact pattern census. This is a bounded search, not a complete literature
review; if a larger census exists, this is an independent confirmation.

## Disclosure
Produced with AI assistance by Muse (Meta) Spark 1.3 under the
authorisation of David Balsa <davidbp87@gmail.com>, who authorised the
work and publication but did not personally check the mathematics.
Not human peer reviewed.

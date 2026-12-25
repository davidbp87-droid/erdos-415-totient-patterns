# Adversarial self-audit (AI, not human peer review)
Objections considered and resolved:
1. Segmented phi sieve initially used only primes <= sqrt(N), giving phi(p)=p
   for primes p in a block: caught by strict-window mismatch vs brute force,
   fixed to all primes <= N; revalidated at N=100000 (distinct 18/44/112/324,
   strict windows 99029/98291/97547/95621) and N=2e6 (18/24 k=4, matching
   the previously reported 18 of 24 up to 2e6).
2. Tie windows: separate tie bitmask; strict patterns only. Weak-order
   patterns (allow equality) are NOT counted; claims are strict-only.
3. Block carry: tested with block size 1000 vs 1e7 at N=100000, identical.
4. F inference: all 6 strict k=3 patterns occur by end 315 (brute-verified);
   the 24th k=4 pattern (2310) first ends at 185910725, and k=5 is only
   64/120 by 2e8, so strict F(n)=3 for 315<=n<185910725 and F(n)=4 for
   185910725<=n<=2e8. No claim about weak-order F or asymptotics.
5. Novelty: Chojecki/Nashar 2026 claims concern asymptotics/formalisation,
   not this finite first-occurrence census; no larger census found in
   searches 2026-12-25 (OEIS/Zenodo/DataCite/web). Caveat retained in README.

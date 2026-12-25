# Adversarial verification — Erdős #357 segment-sum witness

Checks performed 2026-12-25, designed to break the claim:

1. **Second implementation.** `alt_verify.c` (C; segment sums as sorted
   prefix-sum differences) vs `verify.py` (Python; literal enumeration of
   block sums). Both must report 32 terms, max 98, 528 distinct sums.
2. **Negative controls** (in `verify.py`, all must be rejected):
   - last term replaced by its predecessor (repeated term);
   - first term $27\to26$ (creates a repeated segment sum — the witness
     is not robust to this mutation, as expected at the frontier);
   - the false claim $\max\le97$ for this witness.
3. **Positive controls.** OEIS A364132 example for $A(6)=10$,
   $(1,2,4,5,8,10)$, and the published 31-term witness at $N=86$
   (EPAD 2dvngq) both verify under the same code, so the checker is not
   tuned to accept only our sequence.
4. **Definition audit.** Strictly increasing, terms in $[1,98]$, segments
   are nonempty consecutive blocks, count $32\cdot33/2=528$. This matches
   $f(N)$ / A364132 (increasing version), not the any-order companion
   A364153.
5. **What is NOT claimed.** $A(32)=98$ or any exact value; non-existence
   of a 32-term sequence below 98 (our DFS at $N=95,96,97$ found none within
   node limits, which proves nothing); $f(98)=32$; priority over
   unpublished witnesses; any asymptotic statement.
6. **Clean-copy test.** Package copied to a fresh directory without `.git`,
   `./run.sh` and `sha256sum -c SHA256SUMS` run there (see results.json).

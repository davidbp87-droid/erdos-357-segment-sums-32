# Submission — Erdős Problem #357 (finite partial result)

> **Correction / citation update (2026-12-26).** This result is **superseded** (submission as28oe): mj996t gives 32 terms ending at 89. A new advance would be 32 terms ending at ≤88, or 33 terms. Any novelty/record wording below for the 32-term sequence ending at 98 is withdrawn. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Problem.** Erdős #357 (Erdős–Harzheim): let $f(N)$ be the largest $k$
such that some $1\le a_1<\cdots<a_k\le N$ have all consecutive-block sums
pairwise distinct; how does $f(N)$ grow, and is $f(N)=o(N)$? $A(n)$
(OEIS A364132) is the least $N$ with $f(N)\ge n$.

**Outcome class: finite partial result.** The problem remains open. No
complete solution and no prize claim.

**Result.** An explicit 32-term strictly increasing sequence in
$\{1,\dots,98\}$ with all 528 segment sums distinct:

```
27 44 45 46 49 50 53 58 59 60 62 64 65 68 69 72 74 75 76 77 78 81 82 83 85 87 88 90 92 93 94 98
```

Hence $f(98)\ge32$ and $A(32)\le98$. With the published exact value
$A(31)=86$ (Erdős Problem a Day submission 2dvngq, reviewed 22 Dec 2026),
the next cell is bracketed as $87\le A(32)\le98$. The witness is
unconditional; the lower end uses that cited value. No exact $A(32)$ or
$f(98)$ is claimed.

**Prior state / novelty check (2026-12-25).** OEIS A364132 reaches
$A(29)=79$; the Erdős Frontier Atlas decided $A(23..29)$ (Oct 2026); EPAD
submissions 47dhm2/2dvngq give $A(30)=82$, $A(31)=86$ (21–22 Dec 2026).
December 2026 Zenodo/DataCite material found for #357 is asymptotic
(Yu, Zenodo 24721124, 24721128, 24765736, 24765753, 24765765) and searches
for "A364132(32)" found no upper bound $\le98$. Dated search caveat:
absence from search results is not proof of absence; unpublished witnesses
may exist.

**Method.** Randomised depth-first search (`search.c`, seed 22, restart 0,
391,441,524 nodes); exact verification by `verify.py` (literal segment sums,
negative and positive controls) and `alt_verify.c` (independent C
prefix-difference check). Details in `README.md`.

**Repository:** https://github.com/davidbp87-droid/erdos-357-segment-sums-32 (initial commit 6e12a12)

Signed: David Balsa <davidbp87@gmail.com>

Publish consent: yes.

AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work and publication and did not
personally check the mathematics.

Not peer reviewed.

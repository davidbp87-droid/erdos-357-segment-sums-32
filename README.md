# Erdős #357 — a 32-term increasing sequence in {1,…,98} with distinct segment sums (finite partial)

> **Correction / citation update (2026-12-26).** This result is **superseded** (submission as28oe): mj996t gives 32 terms ending at 89. A new advance would be 32 terms ending at ≤88, or 33 terms. Any novelty/record wording below for the 32-term sequence ending at 98 is withdrawn. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Outcome class: finite partial result. Erdős Problem #357 remains open;
this package does not solve it and claims no prize.**

## Problem

Let $f(N)$ be the largest $k$ such that some integers
$1\le a_1<\cdots<a_k\le N$ have all $\binom{k+1}{2}$ consecutive-block sums
$a_u+\cdots+a_v$ pairwise distinct. Erdős and Harzheim asked how $f(N)$
grows, in particular whether $f(N)=o(N)$. Let $A(n)$ (OEIS A364132) be the
least $N$ with $f(N)\ge n$.

## Result

The 32-term strictly increasing sequence

```
27 44 45 46 49 50 53 58 59 60 62 64 65 68 69 72 74 75 76 77 78 81 82 83 85 87 88 90 92 93 94 98
```

lies in $\{1,\dots,98\}$ and its 528 segment sums are pairwise distinct.
Hence

$$f(98)\ge 32,\qquad A(32)\le 98.$$

Together with the previously published exact value $A(31)=86$
($f(86)=31$, Erdős Problem a Day submission 2dvngq, reviewed 22 Dec 2026),
this brackets the next cell as $87\le A(32)\le98$. The witness is
unconditional; the lower end of the bracket uses that cited exact value,
which is not re-verified here. No exact value of $A(32)$ or $f(98)$ is
claimed, and nothing about $f(N)=o(N)$ follows.

## Prior state and novelty check (2026-12-25)

- OEIS A364132 lists $A(1..29)=1,2,4,5,7,10,12,13,15,18,21,24,25,29,30,33,
  36,38,41,47,50,52,56,60,63,67,69,75,79$ (b-file ends at $n=29$ in the
  copy read via search on 2026-12-25).
- Erdős Frontier Atlas (Oct 2026) decided $A(23..29)$; Erdős Problem a Day
  submissions 47dhm2 / 2dvngq (21–22 Dec 2026) give $A(30)=82$, $A(31)=86$
  by exhaustive search, so $f(N)$ is known for $N\le86$.
- December 2026 Zenodo/DataCite material found on 2026-12-25 for #357 is
  asymptotic (restricted families, run bounds, progression maxima; e.g.
  Yu, Zenodo 24721124 / 24721128 / 24765736 / 24765753 / 24765765, 1–3 Dec
  2026) and gives no 32-term witness or upper bound $A(32)\le98$.
- Searches for "A364132(32)" on 2026-12-25 found no such bound. This is a
  dated search result, not a proof of absence; the exact-$A(31)$ authors'
  repository may contain unpublished witnesses for larger $n$.

## Method

Randomised depth-first search (`search.c`): build the increasing sequence
left to right, maintaining the set of segment sums of the prefix; a next
term is allowed only if all segment sums ending at it are new. Candidate
order is shuffled with a seeded RNG; node limit per restart. Heuristic —
the search proves nothing about non-existence at smaller $N$.

Reproduce the witness deterministically:

```bash
cc -O2 -o search search.c
nice -n 10 ./search 32 98 22 500000000 20
```

(restart 0 finds the sequence above after 391,441,524 nodes.)

## Verification

```bash
./run.sh
```

- `verify.py` — literal check of all 528 segment sums; negative controls
  (repeated term, first term $27\to26$ giving a repeated segment sum,
  false max bound 97) and known witnesses (OEIS $A(6)=10$ example; the
  published 31-term $N=86$ witness) as positive controls.
- `alt_verify.c` — separate C implementation via prefix-sum differences:
  segment sums are $P_j-P_i$ for prefix sums $P$; sorts all 528 differences
  and checks they are strictly increasing.

## Files

- `witness.txt` — the 32-term sequence.
- `search.c` — randomised DFS that found it.
- `verify.py`, `alt_verify.c`, `run.sh` — verification.
- `results.json`, `ADVERSARIAL.md`, `SUBMISSION.md`, `SHA256SUMS`.

## Limitations

One explicit witness only. No lower-bound/exhaustive claim for $A(32)$
beyond the cited $A(31)=86$, no exact $f(98)$, and no asymptotic content.

#!/usr/bin/env python3
"""Verify Erdős #357 segment-sum witness (literal definition)."""
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
WITNESS = [27, 44, 45, 46, 49, 50, 53, 58, 59, 60, 62, 64, 65, 68, 69, 72,
           74, 75, 76, 77, 78, 81, 82, 83, 85, 87, 88, 90, 92, 93, 94, 98]


def segment_sums(seq):
    out = []
    for i in range(len(seq)):
        s = 0
        for j in range(i, len(seq)):
            s += seq[j]
            out.append(s)
    return out


def check(seq, n_expected=None, n_max=None):
    assert all(isinstance(v, int) and v >= 1 for v in seq)
    assert all(seq[i] < seq[i + 1] for i in range(len(seq) - 1)), "not strictly increasing"
    if n_expected is not None:
        assert len(seq) == n_expected, (len(seq), n_expected)
    if n_max is not None:
        assert max(seq) <= n_max, (max(seq), n_max)
    sums = segment_sums(seq)
    assert len(sums) == len(seq) * (len(seq) + 1) // 2
    assert len(set(sums)) == len(sums), "repeated segment sum"
    return sums


def main():
    stored = [int(t) for t in (HERE / "witness.txt").read_text().split()]
    assert stored == WITNESS, "witness.txt does not match embedded witness"
    sums = check(WITNESS, n_expected=32, n_max=98)
    print(f"OK 32 terms, max {max(WITNESS)}, {len(sums)} segment sums, all distinct")
    print("sequence:", " ".join(map(str, WITNESS)))

    # Negative controls.
    bad = WITNESS.copy(); bad[-1] = bad[-2]
    try:
        check(bad); raise AssertionError("control failed: repeated term accepted")
    except AssertionError as e:
        assert "increasing" in str(e)
    print("control OK: repeated term rejected")

    bad = WITNESS.copy(); bad[0] = 26
    try:
        check(bad); raise AssertionError("control failed: mutated witness accepted")
    except AssertionError as e:
        assert "repeated segment sum" in str(e), e
    print("control OK: first term 27->26 rejected (repeated segment sum)")

    try:
        check(WITNESS, n_max=97); raise AssertionError("control failed: max bound accepted")
    except AssertionError:
        pass
    print("control OK: claim max<=97 rejected for this witness")

    # Known small case from OEIS A364132: a(6)=10, witness (1,2,4,5,8,10).
    check([1, 2, 4, 5, 8, 10], n_expected=6, n_max=10)
    print("control OK: OEIS a(6)=10 witness verifies")
    # Known 31-term witness at N=86 (EPAD submission 2dvngq, 22 Dec 2026).
    check([8, 10, 11, 22, 28, 38, 45, 53, 54, 56, 57, 59, 60, 62, 63, 64,
           65, 67, 68, 70, 73, 74, 75, 76, 77, 78, 80, 81, 84, 85, 86],
          n_expected=31, n_max=86)
    print("control OK: known 31-term N=86 witness verifies")
    print("ALL CHECKS PASSED")
    return 0


if __name__ == "__main__":
    sys.exit(main())

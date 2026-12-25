/* Independent verifier: segment sums are differences of prefix sums.
 * Reads witness.txt, builds prefix sums P[0]=0<P[1]<...<P[n], enumerates
 * all differences P[j]-P[i] (i<j), sorts, and checks strict increase.
 */
#include <stdio.h>
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "witness.txt";
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); return 1; }
    int seq[256], n = 0, v;
    while (fscanf(f, "%d", &v) == 1) {
        if (n >= 256) { fprintf(stderr, "too many terms\n"); return 1; }
        seq[n++] = v;
    }
    fclose(f);
    if (n != 32) { fprintf(stderr, "expected 32 terms, got %d\n", n); return 1; }
    for (int i = 0; i < n; i++) {
        if (seq[i] < 1 || seq[i] > 98) {
            fprintf(stderr, "term %d out of [1,98]\n", seq[i]); return 1;
        }
        if (i && seq[i] <= seq[i - 1]) {
            fprintf(stderr, "not strictly increasing at %d\n", i); return 1;
        }
    }
    int prefix[257];
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + seq[i];
    static int diffs[256 * 257 / 2];
    int m = 0;
    for (int i = 0; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            diffs[m++] = prefix[j] - prefix[i];
    qsort(diffs, m, sizeof(int), cmp_int);
    for (int i = 1; i < m; i++) {
        if (diffs[i] == diffs[i - 1]) {
            fprintf(stderr, "repeated segment sum %d\n", diffs[i]);
            return 1;
        }
    }
    printf("OK %d terms, max %d, %d prefix differences, all distinct\n",
           n, seq[n - 1], m);
    return 0;
}

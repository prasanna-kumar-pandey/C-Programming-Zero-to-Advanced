# Day 047 · Classic Array Problems

_Arrays_

## Interview favourites (and their ideas)
| Problem | Idea | Time |
|---------|------|------|
| Second largest | track largest and second largest in one pass | O(n) |
| Remove duplicates from sorted array | two pointers: write index and read index | O(n) |
| Rotate by k | reverse whole array, reverse first k, reverse rest | O(n) |
| Merge two sorted arrays | two pointers | O(n + m) |
| **Maximum subarray sum (Kadane)** | best sum ending here = max(x, previous + x) | O(n) |
| Pair with given sum (sorted) | two pointers from both ends | O(n) |
| **Prefix sums** | `pre[i] = a[0] + … + a[i−1]`; range sum = pre[r+1] − pre[l] | O(1) per query |
| Missing number 1..n | n(n+1)/2 − sum (or XOR) | O(n) |
| Majority element | Boyer–Moore voting | O(n) |
| Leaders | elements greater than everything to their right: scan from the right | O(n) |

## Examples

### Example 1: Second largest, remove duplicates and rotate  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <limits.h>

void reverse(int a[], int lo, int hi)
{
    while (lo < hi) { int t = a[lo]; a[lo++] = a[hi]; a[hi--] = t; }
}

int main(void)
{
    int a[] = {12, 35, 1, 10, 34, 35};
    int first = INT_MIN, second = INT_MIN;
    for (int i = 0; i < 6; i++) {
        if (a[i] > first) { second = first; first = a[i]; }
        else if (a[i] > second && a[i] != first) second = a[i];
    }
    printf("largest %d, second largest %d\n", first, second);

    int s[] = {1, 1, 2, 3, 3, 3, 4, 5, 5};
    int n = 9, w = 1;                          /* w = next write position */
    for (int r = 1; r < n; r++)
        if (s[r] != s[w - 1]) s[w++] = s[r];
    printf("without duplicates (%d):", w);
    for (int i = 0; i < w; i++) printf(" %d", s[i]);

    int r[] = {1, 2, 3, 4, 5, 6, 7};
    int k = 3, m = 7;                          /* rotate right by 3 */
    reverse(r, 0, m - 1);
    reverse(r, 0, k - 1);
    reverse(r, k, m - 1);
    printf("\nrotated right by 3:");
    for (int i = 0; i < m; i++) printf(" %d", r[i]);
    printf("\n");
    return 0;
}
```

### Example 2: Kadane's algorithm, prefix sums and two pointers  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n = 9;
    int best = a[0], current = a[0], start = 0, best_l = 0, best_r = 0;
    for (int i = 1; i < n; i++) {
        if (current + a[i] < a[i]) { current = a[i]; start = i; }
        else current += a[i];
        if (current > best) { best = current; best_l = start; best_r = i; }
    }
    printf("Maximum subarray sum = %d (indexes %d..%d)\n", best, best_l, best_r);

    int energy[] = {5, 3, 8, 6, 2, 7, 4, 9};          /* kWh per hour */
    int pre[9] = {0};
    for (int i = 0; i < 8; i++) pre[i + 1] = pre[i] + energy[i];
    printf("Energy from hour 2 to 5 = %d kWh (one subtraction)\n", pre[6] - pre[2]);

    int sorted[] = {1, 3, 4, 6, 8, 11, 15};
    int target = 14, lo = 0, hi = 6;
    while (lo < hi) {
        int sum = sorted[lo] + sorted[hi];
        if (sum == target) { printf("Pair with sum %d: %d + %d\n", target, sorted[lo], sorted[hi]); break; }
        if (sum < target) lo++; else hi--;
    }
    return 0;
}
```

### Example 3: Missing number, majority element and leaders  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int a[] = {1, 2, 4, 6, 3, 7, 8};          /* numbers 1..8 with one missing */
    int n = 8, sum = 0;
    for (int i = 0; i < n - 1; i++) sum += a[i];
    printf("Missing number: %d\n", n * (n + 1) / 2 - sum);

    int votes[] = {2, 2, 1, 1, 2, 2, 3, 2};   /* Boyer-Moore voting */
    int candidate = 0, count = 0;
    for (int i = 0; i < 8; i++) {
        if (count == 0) candidate = votes[i];
        count += (votes[i] == candidate) ? 1 : -1;
    }
    int occurrences = 0;
    for (int i = 0; i < 8; i++) if (votes[i] == candidate) occurrences++;
    if (occurrences > 8 / 2) printf("Majority element: %d (%d of 8)\n", candidate, occurrences);

    int b[] = {16, 17, 4, 3, 5, 2};
    int m = 6, max_right = b[m - 1];
    printf("Leaders (from the right): %d", max_right);
    for (int i = m - 2; i >= 0; i--)
        if (b[i] > max_right) { max_right = b[i]; printf(" %d", b[i]); }
    printf("\n");
    return 0;
}
```

## Practice

1. Find the intersection and union of two sorted arrays.
2. Find the equilibrium index (sum of left part = sum of right part).
3. Find the longest run of consecutive increasing elements.
4. Given daily stock prices, find the maximum profit from one buy and one sell.
5. Find all pairs whose sum is k in an unsorted array of small numbers (use a counting array).

---

[⬅ Day 046](../Day-046-Sorting-II-Merge-Sort-Quick-Sort-Counting-Sort-and-qsort/README.md) · [🏠 Home](../README.md) · [Day 048 ➡](../Day-048-Strings-Character-Arrays-and-the-Null-Terminator/README.md)

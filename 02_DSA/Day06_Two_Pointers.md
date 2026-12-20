# Day 06 — Two Pointers (C++)

**Prerequisites:** Arrays, vectors, loops, references, sorting, basic time and space complexity. Do not skip them.

## 1. Definition

Two pointers is a problem-solving technique in which two indices (or iterators) are maintained and moved according to a condition, so that unnecessary comparisons or repeated traversals are avoided.

In array problems, a “pointer” often means an **integer index**, not a C++ memory pointer. No dereferencing or address arithmetic is needed.

| Term | Meaning |
|---|---|
| left, right | Boundaries of a range |
| read | Index that examines the next input value |
| write | Index at which the next output value belongs |
| invariant | Property that remains true after every iteration |
| stable | Relative order of retained elements is preserved |

## 2. Opposite-direction pointers

Use when comparing elements at two ends or exploiting sorted order.

```text
Array:      [ 1,  2,  4,  6,  8,  11 ]
Index:        0   1   2   3   4    5
              L ------------------ R

After moving one pointer: search region becomes smaller.
Stop when L >= R for pairs of distinct positions.
```

### Worked example — sorted pair sum

Given [1,2,4,6,8,11], target 10; find two different indices whose values add up to 10.

| L | R | Values | Sum | Decision |
|---:|---:|---|---:|---|
| 0 | 5 | 1 + 11 | 12 | R-- |
| 0 | 4 | 1 + 8 | 9 | L++ |
| 1 | 4 | 2 + 8 | 10 | Found (1,4) |

**Why can we discard an endpoint?** If a[L] + a[R] is too small, pairing a[L] with anything further left of R cannot increase the sum. Therefore a[L] is no longer needed. If the sum is too large, pairing a[R] with anything to its right is impossible within the range, and pairing it with a larger left value cannot decrease the sum. Discard R.

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a = {1, 2, 4, 6, 8, 11};
    long long target = 10;
    int left = 0, right = static_cast<int>(a.size()) - 1;
    while (left < right) {
        long long sum = 1LL * a[left] + a[right];
        if (sum == target) {
            cout << left << " " << right << '\n';
            return 0;
        }
        if (sum < target) left++;
        else right--;
    }
    cout << "No pair\n";
    return 0;
}
```

The brute-force nested loop examines O(n²) pairs. The sorted two-pointer approach moves at least one index on each iteration, so O(n) time and O(1) extra space. If sorting is required, sorting adds O(n log n) comparisons and may change original indices. For the original unsorted Two Sum problem a hash table is usually the better match.

### Other opposite-end tasks

- Reverse in-place: swap endpoints, then move both inward.
- Valid palindrome: compare ends and ignore permitted characters, then move inward.
- Sorted squares: compare squares at the ends, fill result from the back.
- For three-sum on sorted input, fix one element then use two pointers on its suffix (extension; handle duplicates carefully).

## 3. Same-direction pointers: read and write

Use when filtering or compacting data without allocating another vector.

```text
Original: [0, 1, 0, 3, 12]
           R
           W

Invariant before processing index read:
a[0 ... write-1] contains exactly the retained elements
from the original prefix [0 ... read-1], in original order.
```

### Worked example — move zeroes

| read | Value | Action | write after | Valid prefix |
|---:|---:|---|---:|---|
| 0 | 0 | Skip | 0 | [] |
| 1 | 1 | Copy to index 0 | 1 | [1] |
| 2 | 0 | Skip | 1 | [1] |
| 3 | 3 | Copy to index 1 | 2 | [1,3] |
| 4 | 12 | Copy to index 2 | 3 | [1,3,12] |

Fill positions 3 and 4 with zero. Result [1,3,12,0,0].

```cpp
#include <iostream>
#include <vector>
using namespace std;

void moveZeroes(vector<int>& a) {
    int write = 0;
    int n = static_cast<int>(a.size());
    for (int read = 0; read < n; read++) {
        if (a[read] != 0) {
            a[write] = a[read];
            write++;
        }
    }
    while (write < n) a[write++] = 0;
}
int main() {
    vector<int> a = {0, 1, 0, 3, 12};
    moveZeroes(a);
    for (int x : a) cout << x << " ";
    cout << '\n';
}
```

The vector is passed by reference because the caller's elements must change. Passing by value would create a copy.

## 4. Two sequences (merge pattern)

When both arrays are sorted, use one index in each. On equal values, record the match and advance both; otherwise advance the smaller. Since input is sorted, the smaller value cannot match any later element of the other array. Total work is O(n+m).

For merging sorted arrays, instead append the smaller value, then append remaining elements. Output memory is separate from the extra memory used by the indices.

## 5. Choosing the technique

| Question clue | Consider | Required condition |
|---|---|---|
| Pair with target sum | Opposite ends | Sorted input |
| Remove sorted duplicates | read/write | Equal values adjacent |
| Move zeros | read/write | No sorting needed |
| Merge or intersect | Two sequence indices | Both sorted |
| Contiguous substring/subarray | Sliding window | Validity can be maintained by expansion/shrinking |

## 6. Practical order

Programs 90–95 in [all programs](Day06_All_Programs.md). First solve 90, 91 and 93 independently with simple indexed loops. Then attempt 92 and 94; 95 is an extension.

### Common mistakes

- Starting right at n instead of n-1.
- Using left <= right for distinct-index pair sum.
- Applying sorted logic to unsorted data.
- Skipping a candidate by moving both pointers when only one should move.
- Forgetting empty input or all-duplicate arrays.
- Overflowing int when adding or multiplying large elements. Convert before the operation.
- Confusing a pointer index with a pointer declared as int*.
- Claiming O(1) memory for an algorithm returning a new length-n vector without separating output space.

### Recall questions (no notes)

1. Why can a sorted pair sum discard left when the sum is too small?
2. Trace read/write for [0,0,7,0,2].
3. What changes if the pair problem wants original unsorted indices?
4. Explain why two pointers are O(n) even though two indices exist.
5. Explain pass by reference in moveZeroes.

# Day 03 — Array Problem Solving

> Placement Academy | C++17 | Learn the logic before writing the code.

## 1. The problem-solving process

An array stores elements of the same type in consecutive memory locations. A vector
is a dynamically sized container whose elements are also contiguous. The fundamental
array algorithms below work with either representation.

```mermaid
flowchart TD
    A[Understand the problem and constraints] --> B[Walk through a small example]
    B --> C[Identify what must be tracked]
    C --> D[Write a simple approach]
    D --> E[Find redundant work]
    E --> F[Write and dry-run the improved approach]
    F --> G[Test edge cases and calculate complexity]
```

Before typing any code, answer these questions:

1. What is the input and expected output?
2. Can the input be empty, contain duplicates, negatives, or be sorted?
3. What does each variable represent at every iteration?
4. Can I solve it in a single traversal?
5. Am I changing the original input? Is that allowed?
6. What is my time and auxiliary space complexity?

## 2. Fundamental patterns

| Pattern | When to use | Variables to track |
| --- | --- | --- |
| Linear scan | Sum, minimum, maximum, search | Index and running answer |
| Two pointers (same direction) | Remove duplicates from sorted input | Read and write positions |
| Two pointers (different arrays) | Sorted union/intersection | One index per array |
| Two pointers (opposite ends) | Reverse a range | Left and right positions |
| Rotation | Move elements circularly | Shift count, temporary value, or reversal boundaries |
| Mathematical invariant | Missing number in a known range | Expected vs actual sum |

### A. Build the habit of dry-running

Find the maximum of `[4, -2, 7, 7, 1]`.

| Index | Current element | Maximum after processing |
| --- | ---: | ---: |
| 0 | 4 | 4 |
| 1 | -2 | 4 |
| 2 | 7 | 7 |
| 3 | 7 | 7 |
| 4 | 1 | 7 |

Initialize the maximum with the first element, after checking the array is nonempty.
Starting with zero fails for arrays containing only negative numbers.

A useful loop invariant: after processing index `i`, the running maximum is the
maximum of indices 0 through `i`. Use the same reasoning when building more complex
algorithms.

---

## 3. Program 59 — Second smallest distinct element

**Problem:** Return the second smallest **different** value; report if it does not exist.

Example: `[2, 2, 4, 1]` → `2`.

### Approaches

| Approach | Time | Auxiliary space |
| --- | --- | --- |
| Sort (modifies input), then find first different element | O(n log n) | Depends on sorting implementation |
| Find minimum in one pass; find least value greater than minimum in a second | O(n) | O(1) |
| Maintain smallest and second distinct smallest in one pass | O(n) | O(1) |

### One-pass logic

- Initialize `smallest` with the first element; mark the second as not found.
- If a value is smaller than `smallest`, the old minimum becomes the second minimum.
- Otherwise, if the value is strictly greater than the minimum and improves the
  second candidate (or no second exists), update the second.
- Equal values do not create a second distinct value.

| Element | Smallest | Second | Why |
| ---: | ---: | ---: | --- |
| 2 | 2 | — | First value |
| 2 | 2 | — | Duplicate |
| 4 | 2 | 4 | First different candidate |
| 1 | 1 | 2 | Old minimum moves to second |

**Invariant:** the two tracked values are the two smallest distinct values seen so far,
if two exist. Use a boolean rather than a sentinel such as INT_MAX (which could itself
be a legitimate answer).

**Edge cases:** empty, one element, all equal, negative values, extreme integer values.

---

## 4. Program 60 — Remove duplicates from a sorted array

**Problem:** Modify a sorted array so the unique values occupy the first `k` positions.
Return `k`. Order is preserved. The values after `k` are irrelevant.

Example: `[1,1,2,2,3]` → `k = 3`, prefix `[1,2,3]`.

### Approaches

- Extra vector: scan and append only new values. O(n) time, O(n) auxiliary storage.
- Read/write pointers: compress the unique prefix in the original array. O(n) time,
  O(1) auxiliary space.

### Logic

For a nonempty sorted array, put `write = 1` (one unique element is already present).
Visit each remaining index with `read`. Compare `arr[read]` with
`arr[write - 1]`. If different, assign it to `arr[write]` and increase `write`.

| read | Value | write before | Action | Unique prefix |
| ---: | ---: | ---: | --- | --- |
| 1 | 1 | 1 | Skip | [1] |
| 2 | 2 | 1 | Write at 1 | [1,2] |
| 3 | 2 | 2 | Skip | [1,2] |
| 4 | 3 | 2 | Write at 2 | [1,2,3] |

```text
Original: [1, 1, 2, 2, 3]
                ^ read
             ^ write
Result:   [1, 2, 3 | 2, 3]
           valid      ignored
```

**Edge cases:** empty → k=0; all equal → k=1; already unique → k=n.
Sorting is a precondition; this method alone will not remove nonadjacent duplicates
from an unsorted array.

**LeetCode connection:** #26 Remove Duplicates from Sorted Array (return k, not a vector).

---

## 5. Program 61 — Left rotate by one position

**Problem:** Move each element one position to the left and move the original first
element to the end.

```text
Array:      [ 1 | 2   3   4 ]
Save 1:       ^
Shift left: [ 2   3   4   4 ]
Place 1:    [ 2   3   4   1 ]
```

Steps:
1. If empty, do nothing.
2. Save the first element in a temporary variable.
3. For i from 0 through n-2, set `arr[i] = arr[i + 1]`.
4. Put the saved value at index n-1.

| Step | Array |
| --- | --- |
| Start | [1,2,3] |
| Save 1, shift index 0 | [2,2,3] |
| Shift index 1 | [2,3,3] |
| Restore saved 1 at end | [2,3,1] |

Time O(n), auxiliary space O(1). A single-element array remains unchanged.
The loop stops at n-2 because accessing arr[n] is beyond the array.

---

## 6. Program 62 — Left rotate by k positions

Given `[1,2,3,4,5]`, k=2, result is `[3,4,5,1,2]`.

If k >= n, a full rotation changes nothing; use `k %= n`. Check n=0 before modulo.
This lesson assumes k is nonnegative.

| Approach | Time | Auxiliary space |
| --- | --- | --- |
| Repeat one-position shift k times (normalized k) | O(nk) | O(1) |
| Store the first k elements, shift and restore | O(n) | O(k) |
| Three reversals | O(n) | O(1) |

### Three-reversal algorithm

Split the input into A (first k elements) and B (remaining elements).
We want A B → B A.

```text
Input:              [1 2 | 3 4 5]
Reverse A:          [2 1 | 3 4 5]
Reverse B:          [2 1 | 5 4 3]
Reverse everything: [3 4 5 | 1 2]
```

Mathematically, reversing the concatenation of reversed A and reversed B produces
B followed by A, with each segment restored to its original order.

With vectors, std::reverse takes a half-open interval [first,last).
Use `reverse(v.begin(), v.begin() + k)`, then
`reverse(v.begin() + k, v.end())`, then `reverse(v.begin(), v.end())`.
No extra vector is necessary. The three passes visit O(n) elements collectively.

**Edge cases:** empty, k=0, k=n, k>n, single element, duplicates.
**Interview distinction:** LeetCode #189 asks for RIGHT rotation, not left rotation.
For a nonempty array, right rotation by k equals left rotation by (n-k%n)%n.

---

## 7. Program 63 — Find the missing number

**Problem:** n distinct values are drawn from the range 0 to n inclusive. Find the one
missing value. This uniqueness/range condition is essential.

Example: `[3,0,1]`, n=3 → 2.

### Approaches

| Approach | Time | Auxiliary space |
| --- | --- | --- |
| For each number 0..n, search input | O(n²) | O(1) |
| Mark values in a boolean array | O(n) | O(n) |
| Difference of sums | O(n) | O(1) |
| XOR expected values and actual values | O(n) | O(1) |

### Arithmetic approach

Expected sum = n(n+1)/2.
Actual sum = sum of all elements.
Missing = expected sum − actual sum.

| Element | Running actual sum |
| ---: | ---: |
| 3 | 3 |
| 0 | 3 |
| 1 | 4 |

Expected = 3×4/2 = 6. Missing = 6−4 = 2.

Use `long long expected = 1LL * n * (n + 1) / 2;` with the exercise's n limit
of 100000 so the multiplication is not performed using 32-bit int.

**Edge cases:** n=0 → 0; missing 0; missing n; arbitrary input order.
**LeetCode connection:** #268 Missing Number.

The arithmetic approach assumes distinct input. Range checking alone cannot validate
uniqueness. A production system that must accept arbitrary data would need an explicit
validation step (for example a seen array).

---

## 8. Program 64 — Union of two sorted arrays (distinct)

**Problem:** Return every value that appears in either sorted array, exactly once,
in sorted order.

A = [1,2,2], B = [2,3] → [1,2,3].

### Two-pointer logic

- Start i=0 and j=0.
- If A[i] < B[j], consider A[i] and advance i.
- If A[i] > B[j], consider B[j] and advance j.
- If equal, consider that value once and advance both.
- Append a considered value only when result is empty or its last value differs.
- Process the remaining elements of either array using the same duplicate check.

| i,j | Comparison | Candidate | Result |
| --- | --- | --- | --- |
| 0,0 | 1 < 2 | 1 | [1] |
| 1,0 | 2 = 2 | 2 | [1,2] |
| 2,1 | 2 < 3 | 2 (skip) | [1,2] |
| 3,1 | A exhausted | 3 | [1,2,3] |

**Why this works:** the smaller unprocessed value must come next in sorted order.
Every iteration advances at least one pointer, so n+m is an upper bound on
the number of steps. O(n+m) time, O(1) working space excluding the output,
O(n+m) worst-case output storage (including the result vector).

Alternatives: concatenate and sort O((n+m) log(n+m)); insert into an ordered
set O((n+m) log(n+m)) and O(n+m) storage.

---

## 9. Program 65 — Intersection of two sorted arrays (distinct)

**Problem:** Return all values that occur in both arrays, once each, sorted.

A=[1,2,2,4], B=[2,2,3,4] → [2,4].

- If A[i] < B[j], A[i] cannot match B[j] or any later B element. Advance i.
- If A[i] > B[j], advance j.
- If equal, append once (check result.back()) and advance both.
- Stop when either array is exhausted.

| i,j | Values | Action | Result |
| --- | --- | --- | --- |
| 0,0 | 1,2 | i++ | [] |
| 1,0 | 2,2 | Append; i++,j++ | [2] |
| 2,1 | 2,2 | Skip duplicate; i++,j++ | [2] |
| 3,2 | 4,3 | j++ | [2] |
| 3,3 | 4,4 | Append; i++,j++ | [2,4] |

Brute force: compare every pair, with duplicate control; at least O(nm) comparisons.
Two pointers: O(n+m) time, O(1) auxiliary space excluding result;
O(min(n,m)) worst-case result storage.

**Important:** This is the distinct intersection. A multiset intersection retains
common occurrences up to the smaller frequency; that is a different requirement.

---

## 10. Practice progression (do not open solutions before attempting)

| Level | Exercise | Expected evidence |
| --- | --- | --- |
| 1 | Rewrite min/max and array sum from Day 02 | Independent loop with negative test case |
| 2 | Second smallest distinct | Dry run with duplicate minimum |
| 3 | Remove sorted duplicates | Read/write trace and returned unique count |
| 4 | Rotate left once and by k | Explain why k modulo n is required |
| 5 | Find missing number | Show expected/actual sum, explain overflow |
| 6 | Union and intersection | Explain pointer advancement and tail handling |

Spend 10–15 minutes reasoning and writing pseudocode before opening the reference;
if stuck, request a hint and try again. Write final code from memory, then test it.

## 11. Interview checklist

- Can I describe the brute-force approach before optimizing?
- Can I explain why duplicate handling belongs where it does?
- Can I state an invariant for my pointers?
- Did I avoid out-of-bounds access and invalid initialization?
- Do I distinguish input storage, auxiliary space and output storage?
- Did I test empty input, a single element, duplicates, negatives, and already sorted data?

Full standalone implementations: [Day03_All_Programs.md](Day03_All_Programs.md).
Combined executable practice file: [day03_practice.cpp](day03_practice.cpp).

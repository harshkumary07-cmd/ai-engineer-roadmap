# Day 13 — Mixed DSA Practice and Logic Recovery

## 1. Purpose

Today is not a race to advanced topics. Reconstruct earlier patterns from scratch, test unfamiliar inputs and explain your choices. The attached reference solutions are not an independent assessment.

**Entry gate:** without looking at files, write the two-integer calculator (guard zero divisor), array sum/min/max, iterative factorial and Fibonacci, and explain pass-by-value vs pass-by-reference. If a gate fails, spend the new problem block correcting it. Recursion is optional today.

## 2. Number problems: two different counters

To count digits of every array value:
- Outer loop visits each number.
- Inner loop repeatedly divides a local copy by 10.
- The digit counter belongs to that number; reset it each iteration.
- The answer counter belongs to the whole array; initialize once outside the outer loop.

```text
Input: [12, 345, 2, 6, 7896]
Digits: 2    3   1  1     4
Even?   Y    N   N  N     Y
Answer: 2
```

A single division counts only one digit. A do-while loop executes once, making zero's digit count one. For positive-only problems, a while loop works. A local value passed/copied by value avoids modifying the input array.

## 3. Concatenation and index mapping

```text
a = [1, 2, 1], n = 3
ans indices: 0 1 2 | 3 4 5
ans values:  1 2 1 | 1 2 1
from source: 0 1 2 | 0 1 2
```

Allocate 2*n positions. For each i in [0,n), place a[i] into ans[i] and ans[i+n]. Do not read a[i+n]; that index is outside the original vector. Answer storage is necessary when returning the result. In a print-only exercise you may traverse twice without storing the answer.

## 4. Two-pointer compaction

Given a nondecreasing array, preserve each distinct value once. Read index i scans every element; write index k is the number of unique elements already written.

Invariant before each iteration: positions [0,k) store the distinct values of the processed prefix in order.

| i | current | k before | action |
|---:|---:|---:|---|
| 0 | 0 | 0 | write 0 |
| 1 | 0 | 1 | skip |
| 2 | 1 | 1 | write 1 |
| 3 | 1 | 2 | skip |
| 4 | 1 | 2 | skip |
| 5 | 3 | 2 | write 3 |
| 6 | 3 | 3 | skip |

Result prefix [0,1,3]. The sortedness guarantee makes duplicate values adjacent. For arbitrary unsorted input, do not assume this approach works; consider hashing or sorting depending on whether order must be preserved.

## 5. Sliding window

Fixed k=3 over [2,-1,3,4,-2,5]:

| window | sum |
|---|---:|
| [2,-1,3] | 4 |
| [-1,3,4] | 6 |
| [3,4,-2] | 5 |
| [4,-2,5] | 7 |

Brute force sums each window from scratch: O((n-k+1)*k). Efficient update: subtract a[i-k], add a[i]. Start max with first actual window sum, not 0, because all sums may be negative. Use long long for accumulated sums and cast incoming value before subtracting if both are int.

Fixed-size windows work even with negative numbers. Variable-size sum windows that move one boundary based on sum may fail when negatives are present; decide based on the problem's invariant.

## 6. Binary search boundary

For target in sorted a, find the smallest index where a[i] >= target. Use [low,high), initialize high=n. If a[mid] < target, discard mid and earlier; else keep mid as possible boundary. Stop when low==high, which might be n. Complexity O(log(n+1)) given sorted input.

Compare:
- Linear scan: no ordering required.
- Exact binary search: returns any index of target.
- Lower bound: first index of value >= target.
- Upper bound: first index of value > target.

## 7. Recursion extension: max of a prefix

For [-3,-9,-1], maxPrefix(3) = max(-1,maxPrefix(2)); maxPrefix(2)=max(-9,maxPrefix(1)); maxPrefix(1)=-3. Unwind to -3 then -1. Empty input has no maximum under this exercise's contract. Complexity O(n) time and stack; iterative max is simpler and constant-space.

## 8. Recall debugging checklist

- Have I declared the array/vector before reading it?
- Does the loop stop at i<n?
- Does each counter reset at the correct scope?
- Do I need a local copy to protect the data?
- Did I handle zero, empty input, all-negative input, duplicates and overflow?
- Can I explain which property makes the optimization valid?
- Did I test with a fresh example?

## 9. Independent tasks

1. Programs 132–134: core logic (do not copy).
2. Programs 135–136: core pattern revision.
3. Program 137: optional after prerequisite gate.
4. Separately revise triangle conditions, Fibonacci, pattern printing and palindrome number.
5. Exactly two LeetCode problems from the scheduled daily pair; if no pair is available, reattempt #1295 (even digits) and #1929 (concatenation) independently.

**Rule:** a correct dry run plus a new independent solution is evidence; reading answers is not.

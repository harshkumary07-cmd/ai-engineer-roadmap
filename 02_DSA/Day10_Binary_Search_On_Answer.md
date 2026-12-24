# Day 10 — Binary Search on Answer

## 1. Prerequisite recall

Binary search halves a search interval using a property that separates possible answers into ordered regions. In Day 09 we searched for a boundary in a sorted array. Today the search space can be a range of integers, not array indices.

Before continuing, independently implement exact search and lower bound. Explain why each does not access an invalid index. If either fails, revise Day 08–09 first.

## 2. The idea

**Definition:** Binary search on answer searches an ordered range of candidate answers using a monotone predicate (a Boolean feasibility check).

| Pattern | Predicate values | Desired boundary |
|---|---|---|
| Minimum valid capacity, divisor, or speed | F F F T T T | First true |
| Maximum feasible distance or floor square root | T T T F F F | Last true |

A predicate is monotone if its truth values change direction at most once as the candidate increases. You do not need sorted input for every problem, but the candidate feasibility must be monotone.

```text
Possible rates:  1  2  3  4  5  6  7
Feasible?       F  F  F  T  T  T  T
                         ^
                     minimum answer
```

## 3. Logic-building workflow

1. Identify the quantity to minimize or maximize.
2. Decide reasonable inclusive lower and upper bounds.
3. Ask: given a candidate, can I finish the task?
4. Write the feasibility function separately.
5. Verify its monotonicity through examples AND reasoning.
6. Search for the boundary, using the correct midpoint.
7. Test the answer and its neighbor; handle impossible input.
8. State time and auxiliary space complexity.

```mermaid
flowchart TD
    A[Identify answer range] --> B[Build feasibility check]
    B --> C{Monotone?}
    C -- No --> D[Choose another technique]
    C -- Yes --> E[Check existence of feasible candidate]
    E --> F[Binary search boundary]
    F --> G[Test answer and neighbor]
```

## 4. First true template

For a nonempty range with at least one true candidate, and a false-to-true predicate:

```cpp
while (low < high) {
    long long mid = low + (high - low) / 2;
    if (feasible(mid)) {
        high = mid;       // mid could be the answer
    } else {
        low = mid + 1;    // mid cannot be the answer
    }
}
// low == high is the first true
```

Invariant: the first feasible answer is somewhere in [low, high]. If the middle is feasible, all greater values are feasible but the first might be smaller. If infeasible, the middle and all smaller candidates are impossible.

## 5. Last true template

True-to-false predicate with at least one true candidate:

```cpp
while (low < high) {
    long long mid = low + (high - low + 1) / 2;
    if (feasible(mid)) {
        low = mid;        // mid could be the last true
    } else {
        high = mid - 1;
    }
}
```

Use the upper midpoint in this version. With low=4 and high=5, the lower midpoint would be 4; setting low=mid would not shrink the range. These formulas assume the nonnegative bounded ranges used in today's programs.

## 6. Example A: integer square root

Input x=26. Find largest integer r with r*r <= x. Feasible candidates form a true-to-false sequence. Avoid overflow by testing r <= x/r for r > 0. Zero is feasible.

| low | high | upper mid | feasible? | new range |
|---:|---:|---:|---|---|
| 0 | 26 | 13 | No | [0,12] |
| 0 | 12 | 6 | No | [0,5] |
| 0 | 5 | 3 | Yes | [3,5] |
| 3 | 5 | 4 | Yes | [4,5] |
| 4 | 5 | 5 | Yes | [5,5] |

Answer = 5. Test x=0,1,2,25,26 and a large value. Complexity O(log(x+1)) time and O(1) space.

## 7. Example B: Koko eating bananas

Given piles [3,6,7,11], h=8. One pile per hour. At speed k, each pile requires ceil(pile/k) hours. Compute safely with x/k + (x%k != 0).

| Speed | Hours per pile | Total | Feasible? |
|---:|---|---:|---|
| 1 | 3,6,7,11 | 27 | No |
| 3 | 1,2,3,4 | 10 | No |
| 4 | 1,2,2,3 | 8 | Yes |
| 5 | 1,2,2,3 | 8 | Yes |
| 11 | 1,1,1,1 | 4 | Yes |

Minimize speed. Bounds: [1,max(piles)]. If h < number of positive piles, no speed can work. Increasing k never increases hours, so the predicate is monotone.

| low | high | mid | hours | next interval |
|---:|---:|---:|---:|---|
| 1 | 11 | 6 | 6 | [1,6] |
| 1 | 6 | 3 | 10 | [4,6] |
| 4 | 6 | 5 | 8 | [4,5] |
| 4 | 5 | 4 | 8 | [4,4] |

Each check scans n piles. Time O(n log M+n), M=max(piles), auxiliary search space O(1).

## 8. Extension: minimum shipping capacity

Weights [1,2,3,4,5], days=3. Capacity must be at least the largest weight and at most the sum. Test each candidate greedily: add next weight if it fits, else start a new day. Each greedy day takes the longest feasible consecutive prefix, which minimizes days for that capacity.

Capacity 5: [1,2], [3], [4], [5] = 4 days (false).
Capacity 6: [1,2,3], [4], [5] = 3 days (true).
Minimum = 6.

In contrast, when maximizing minimum distance between placed objects, a bigger proposed distance is harder, so search last true (program 119). Sort positions, then greedily place each next object at the earliest slot at least d away. Earliest placement leaves maximal remaining room; this proves feasibility of the greedy check.

## 9. Brute force versus optimal

| Problem | Brute-force idea | Binary-search approach |
|---|---|---|
| Square root | Try r until too large | Last feasible r |
| Smallest divisor | Check every d from 1 to M | First feasible d |
| Eating speed | Try every speed | First speed within h |
| Shipping | Try capacities from max weight to sum | First feasible capacity |

For range width R and a check costing C, binary search costs O(C log(R+1)) plus setup. Brute force may cost O(CR). Do not use binary search if the predicate is not monotone.

## 10. Common mistakes

- Starting search at index 0 when the answer is a rate starting at 1.
- Using integer division alone instead of ceiling division.
- Forgetting impossible cases and assuming the upper bound is feasible.
- Using int for accumulated weights or hours.
- Infinite loops when updating low=mid with a lower midpoint.
- Sorting data whose order matters (shipping packages).
- Searching the answer without explaining why feasibility is monotone.

## 11. Your practical assignments

Core: programs 114–117. Write the feasibility function first and run hand tests. Extensions: 118–119 after core passes. Use the two scheduled LeetCode questions; if unavailable, use #69 (re-solve independently) and #875 (new pattern). Do not consult the reference solutions before an honest attempt.

## 12. Revision questions

1. Difference between exact binary search, lower bound and binary search over answers?
2. Why is square root last true and eating speed first true?
3. Explain integer midpoint choice with a two-element interval.
4. Compute eating hours for speed 4 with piles [4,8,9].
5. Why might multiplying mid*mid overflow?
6. Derive bounds for minimum shipping capacity.
7. Give a nonmonotone predicate and explain why binary search fails.

**Quick recall:** answer range → predicate → monotonicity → feasible bounds → boundary → neighbor test.

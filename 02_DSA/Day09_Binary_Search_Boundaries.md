# Week 02 Day 02 — Binary Search Boundaries (Academy Day 09)

## 1. Prerequisite: sorted arrays and exact binary search

Before starting, independently solve exact search on a sorted array and explain why the rejected half cannot contain the target. Binary search in a nondecreasing array is O(log n) time and O(1) auxiliary space. Input reading and checking whether an array is sorted are separate O(n) operations.

Exact search returns any matching index; with duplicates, that may not be the first or last match. Boundary search solves that problem consistently.

## 2. Lower bound and upper bound

| Operation | Definition | No qualifying element |
|---|---|---|
| Lower bound | First index with value >= x | n |
| Upper bound | First index with value > x | n |

Example: a = [1, 2, 2, 2, 4, 7], x = 2.

```text
Index:  0  1  2  3  4  5    n=6
Value:  1  2  2  2  4  7
           ^        ^
         lower    upper
         bound    bound
           1        4
```

The occurrences occupy the half-open interval [lower, upper). Count = upper − lower = 3.

## 3. Lower bound: implement from scratch

```cpp
int lowerIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}
```

Invariant: everything strictly before low is smaller than target; everything at or beyond high (within the array) is at least target. The boundary remains within [low, high]. On exit low == high.

### Dry run for [1,2,2,2,4,7], target 2

| Step | low | high | mid | a[mid] | Action |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 6 | 3 | 2 | high = 3 |
| 2 | 0 | 3 | 1 | 2 | high = 1 |
| 3 | 0 | 1 | 0 | 1 | low = 1 |

Answer = 1. Never read a[n]; n is a valid insertion index, not a valid element index.

## 4. Upper bound

```cpp
int upperIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= target) low = mid + 1;
        else high = mid;
    }
    return low;
}
```

Only the comparison changes: values equal to target are discarded to the left, so the result points just after the last occurrence.

## 5. Boundary applications

Let L = lowerIndex(a,x), U = upperIndex(a,x).

| Problem | Solution |
|---|---|
| Search insert position | L |
| First occurrence | L if L < n and a[L] == x; otherwise -1 |
| Last occurrence | U - 1 if L < U; otherwise -1 |
| Count of x | U - L |
| Number of elements < x | L |
| Number of elements <= x | U |
| Floor index (greatest value <= x; rightmost tie) | U - 1 if U > 0; otherwise -1 |
| Ceiling index (smallest value >= x; leftmost tie) | L if L < n; otherwise -1 |

Do not use target+1 to emulate upper bound: it can overflow when target is INT_MAX.

## 6. STL equivalents

```cpp
auto lo = lower_bound(a.begin(), a.end(), target);
auto hi = upper_bound(a.begin(), a.end(), target);
int count = static_cast<int>(hi - lo);
```

Include <algorithm>. Sorted vector required for these examples. Convert iterators to indices using subtraction from begin(). Never dereference end(). Learn the manual version before relying on STL.

## 7. Closest value extension

Check only the two neighbors around lower bound (if they exist). The left and right candidates have the minimum distance among values on their respective sides. Use long long before subtracting two int values to avoid overflow. For equal distances, this exercise chooses the smaller value. Empty input has no answer.

## 8. Mandatory edge cases

Empty, singleton found/not found, all equal, target below/above all values, absent between two values, INT_MIN/INT_MAX, duplicates at each end. Record complexity separately from parsing.

## 9. Independent practice

Write lower and upper bound from memory, then first/last range and floor/ceiling. Reference programs 108–113 reinforce yesterday's 102–107; they are not claims of additional independent solves.

Suggested pair, if the daily reminder has not assigned problems:
- #34 Find First and Last Position of Element in Sorted Array
- #744 Find Smallest Letter Greater Than Target (upper bound + wraparound)

Explain why the second problem wraps to index 0 when no greater letter exists. Keep two LeetCode attempts for the day, not four.

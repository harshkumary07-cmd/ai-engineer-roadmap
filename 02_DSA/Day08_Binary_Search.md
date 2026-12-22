# Day 08 — Binary Search Foundations (C++)

## 1. Definition

Binary search is a divide-and-conquer search algorithm that repeatedly eliminates half of a sorted search space using a comparison. For a sorted array it performs O(log n) comparisons and an iterative implementation uses O(1) auxiliary space.

**Prerequisite:** exact-search examples here require a nondecreasing array. Never apply binary search to an arbitrary unsorted array without first establishing a valid monotone property.

## 2. From linear search to binary search

Linear search checks each value, O(n) time, O(1) auxiliary space. Binary search checks a midpoint, discards a half and repeats. If input is not already sorted, sorting costs additional time and can alter original indices. Do not silently sort when the problem needs original indices.

Example: sorted array [2, 5, 8, 12, 16, 23, 38], target 16.

| Step | low | high | mid | a[mid] | Decision |
|---:|---:|---:|---:|---:|---|
| 1 | 0 | 6 | 3 | 12 | low = 4 |
| 2 | 4 | 6 | 5 | 23 | high = 4 |
| 3 | 4 | 4 | 4 | 16 | Return 4 |

```text
  [2, 5, 8, 12, 16, 23, 38]
            ^
        mid < target
              [16, 23, 38]
                    ^
              mid > target
              [16]
                ^
              found
```

## 3. Exact search: closed interval [low, high]

```cpp
int binarySearch(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}
```

Assume the size is representable as int. The invariant: if the target occurs and has not been found, at least one matching index remains inside the current interval. Each unsuccessful comparison eliminates the midpoint and one side. Stop when low > high; the interval is empty.

**Why mid = low + (high-low)/2?** Avoids possible overflow of low+high for nonnegative valid indices.

**Why low<=high?** A single remaining element must be checked.

**Why +1 and -1?** The midpoint has already been checked; without removing it, the loop may fail to progress.

## 4. Search insert position: half-open interval [low, high)

Return the first index whose value is greater than or equal to target, or n if no such index exists. This is also a lower bound.

```cpp
int lowerBoundIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}
```

For [1,3,5,6]: target 5 → 2; 2 → 1; 7 → 4; 0 → 0. For duplicates [1,2,2,2,4], target 2 → 1.

Do not access a[low] without checking low < n; an insertion position can equal n.

## 5. Duplicate boundaries (preview for Day 09)

| Query | Meaning |
|---|---|
| lower bound | first index with value >= target |
| upper bound | first index with value > target |
| first occurrence | lower bound when it points to target, otherwise -1 |
| last occurrence | upper bound - 1 when target exists, otherwise -1 |
| count | upper bound - lower bound |

Both boundaries are O(log n), even for repeated values. An exact binary search need not return the first occurrence.

## 6. Mandatory tests

- Empty array: exact -1, insertion 0.
- Singleton: found and absent.
- Duplicates: first and last are different.
- Target smaller than all / greater than all.
- Negative numbers and existing targets.
- Unsorted: reject as invalid for the reference runner; the algorithm's complexity excludes its optional O(n) input validation.

## 7. Independent problems

1. Linear search as a baseline, then exact binary search.
2. Search insert position, dry run all four boundaries.
3. Explain what happens if low=mid rather than mid+1.
4. First/last occurrence (extension, attempt after mastering the core).

Suggested LeetCode pair: [704 Binary Search](https://leetcode.com/problems/binary-search/) and [35 Search Insert Position](https://leetcode.com/problems/search-insert-position/). Attempt each without reading the reference, test and record time complexity. Do not add extra questions if the scheduled daily pair already covers practice.

## 8. Interview recall

- What condition makes the discarded half safe to remove?
- What is the difference between closed and half-open intervals?
- Why is time logarithmic, and what does auxiliary space exclude?
- How do you search in the presence of duplicates?
- When is binary search inappropriate?

See Day08_All_Programs.md only after independent attempts.

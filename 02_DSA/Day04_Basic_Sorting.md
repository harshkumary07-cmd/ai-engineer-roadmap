# Day 04 — Elementary Sorting Algorithms

**AI Engineer Journey | Harsh Kumar | C++17**

## 1. What is sorting?

Sorting rearranges data according to a chosen order, such as ascending or descending numerical order. It can make later search and duplicate processing easier, but sorting has its own cost and changes input order if done in place.

```text
Input:       [5, 2, 4, 1, 3]
Ascending:  [1, 2, 3, 4, 5]
Descending: [5, 4, 3, 2, 1]
```

### Terminology

| Term | Meaning |
| --- | --- |
| In-place | Uses O(1) auxiliary working memory in this lesson |
| Stable | Equal-key records retain their original relative order |
| Adaptive | Can exploit existing order, reducing work for suitable input |
| Comparison sort | Orders elements by comparing their keys |
| Non-comparison sort | Uses other key properties, e.g. bounded integer counts |

Stability matters for records: sorting [(80,A), (70,B), (80,C)] by score stably retains A before C.

## 2. Selection sort

**Idea:** Select the smallest element in the unsorted suffix and put it into the next final position.

```mermaid
flowchart TD
    A[Start at position i] --> B[Find minimum in suffix i to n-1]
    B --> C[Swap minimum with position i]
    C --> D{More unsorted positions?}
    D -->|Yes| A
    D -->|No| E[Sorted]
```

Dry run for [5, 2, 4, 1, 3]:

| Pass | Minimum | After swap | Sorted prefix |
| ---: | ---: | --- | --- |
| 0 | 1 | [1,2,4,5,3] | [1] |
| 1 | 2 | [1,2,4,5,3] | [1,2] |
| 2 | 3 | [1,2,3,5,4] | [1,2,3] |
| 3 | 4 | [1,2,3,4,5] | [1,2,3,4] |

```cpp
for (int i = 0; i < n - 1; i++) {
    int minIndex = i;
    for (int j = i + 1; j < n; j++) {
        if (arr[j] < arr[minIndex]) {
            minIndex = j;
        }
    }
    if (minIndex != i) {
        swap(arr[i], arr[minIndex]);
    }
}
```

Invariant: after each pass, the prefix through i contains the smallest elements in sorted order and final positions. Comparisons: (n-1)+(n-2)+...+1 = n(n-1)/2.

Time Θ(n²) best, average and worst. Auxiliary O(1). At most n-1 swaps; standard swap-based version is not stable. Counterexample [2A,2B,1] -> [1,2B,2A].

## 3. Bubble sort (with early exit)

**Idea:** Compare adjacent elements; swap when out of order. Each full pass moves the largest remaining value to its final position at the right.

Dry run [5, 2, 4, 1, 3]:

```text
Pass 1:
[5,2,4,1,3] -> [2,5,4,1,3] -> [2,4,5,1,3]
            -> [2,4,1,5,3] -> [2,4,1,3,5]
Pass 2: [2,1,3,4,5]
Pass 3: [1,2,3,4,5]
Pass 4: no swap, stop
```

```cpp
for (int i = 0; i < n - 1; i++) {
    bool swapped = false;

    for (int j = 0; j < n - i - 1; j++) {
        if (arr[j] > arr[j + 1]) {
            swap(arr[j], arr[j + 1]);
            swapped = true;
        }
    }

    if (!swapped) {
        break;
    }
}
```

Invariant: after pass i, the last i+1 elements are in final sorted positions. The bound n-i-1 ensures j+1 is valid and skips already sorted elements.

Best Θ(n) for sorted input with early exit, average/worst Θ(n²), O(1) auxiliary. Stable when swapping only on strictly greater keys. Without early exit even sorted input incurs quadratic comparisons.

## 4. Insertion sort

**Idea:** Maintain a sorted prefix. Save the next key, shift larger prefix elements right and insert the key into its correct position.

A card-hand analogy: place the next card into an already sorted hand.

```text
Input      [5 | 2 4 1 3]
Insert 2   [2 5 | 4 1 3]
Insert 4   [2 4 5 | 1 3]
Insert 1   [1 2 4 5 | 3]
Insert 3   [1 2 3 4 5]
```

```cpp
for (int i = 1; i < n; i++) {
    int key = arr[i];
    int j = i - 1;

    while (j >= 0 && arr[j] > key) {
        arr[j + 1] = arr[j];
        j--;
    }

    arr[j + 1] = key;
}
```

### Why save key?

Shifting can overwrite arr[i]. Save it first. Evaluate j >= 0 before reading arr[j]; && short-circuits.

Dry run inserting 1 into [2,4,5,1,3]:

| Step | Current array | j |
| --- | --- | ---: |
| Save key=1 | [2,4,5,1,3] | 2 |
| Shift 5 | [2,4,5,5,3] | 1 |
| Shift 4 | [2,4,4,5,3] | 0 |
| Shift 2 | [2,2,4,5,3] | -1 |
| Place at j+1=0 | [1,2,4,5,3] | -1 |

Best Θ(n) sorted; average/worst Θ(n²), O(1) auxiliary. Stable with strict >. Efficient on nearly sorted small inputs; not the general choice for large unsorted data.

## 5. Compare algorithms

| Algorithm | Best | Average | Worst | Stable? | Auxiliary |
| --- | --- | --- | --- | --- | --- |
| Selection | Θ(n²) | Θ(n²) | Θ(n²) | No (usual implementation) | O(1) |
| Bubble + early exit | Θ(n) | Θ(n²) | Θ(n²) | Yes | O(1) |
| Insertion | Θ(n) | Θ(n²) | Θ(n²) | Yes | O(1) |
| std::sort | O(n log n) comparisons upper bound | O(n log n) upper bound | O(n log n) comparisons | Not guaranteed | Implementation-dependent |

For n=100000, roughly n²=10^10 operations is usually impractical. Learn elementary sorting for reasoning and interviews; use standard algorithms appropriately in production.

## 6. Bounded counting sort (extension)

When all integers lie in [0,100], count occurrences, then reconstruct the list in key order. This does not compare pairs.

```cpp
int count[101] = {};

for (int i = 0; i < n; i++) {
    count[arr[i]]++;
}

int position = 0;
for (int value = 0; value <= 100; value++) {
    for (int copies = 0; copies < count[value]; copies++) {
        arr[position++] = value;
    }
}
```

Precondition: all values are in range. Initialization and scanning counts cost O(R), and input/output visits cost O(n), total O(n+R). Auxiliary O(R). For R=101 fixed, O(n) time and O(1) space relative to n. This simple reconstruction handles integer values, not stable sorting of general records.

For values restricted to 0,1,2 use three counters and rewrite. A one-pass Dutch National Flag partition is later practice.

## 7. Practice plan and edge cases

Programs 73–75: manual selection, bubble and insertion sort. No std::sort in these implementations. Program 76 bounded counting sort; Program 77 sort 0s/1s/2s.

Test empty arrays, one element, already sorted, reverse sorted, duplicate keys, and negative numbers when supported. Counting exercises must reject keys outside the stated range.

For every pass, write the invariant before coding. Never confuse why selection finds a minimum with why bubble swaps adjacent values or why insertion shifts.

Interview questions:
1. Why does bubble sort's early exit improve the best case?
2. Why doesn't selection sort's sorted input become linear?
3. What makes insertion sort stable?
4. Which sorting algorithm is suitable for keys in a small bounded domain?
5. Why might sorting an array break an index-based problem?

Revision: Day 05 ___ | Day 07 ___ | Day 14 ___ | Day 30 ___

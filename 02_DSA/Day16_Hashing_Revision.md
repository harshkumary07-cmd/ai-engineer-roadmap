# Day 16 — Hashing Remediation: Frequency and Lookup

## 1. Motivation

For values [2, -1, 2, 5, -1, 2], repeatedly scanning the array for q queries takes O(nq) worst-case time. Count once, query many times.

```text
Input  -> preprocess frequencies -> query counts
2 -1 2 5 -1 2     {2:3, -1:2, 5:1}     2 -> 3, 9 -> 0
```

Frequency means how many times a value appears. Hashing maps a key to a storage location using a hash function; a hash table handles collisions. C++ unordered_map stores key/value pairs.

## 2. Start without STL

For integers constrained to 0..9, count with an array of ten zeros:

```cpp
int freq[10] = {};
int a[] = {2, 5, 2, 1, 5};
for (int i = 0; i < 5; ++i) {
    ++freq[a[i]];
}
```

Trace: after reading 2, freq[2] = 1; after the second 2, it becomes 2. Never index this array with negative values or values above 9. For a large or unbounded value range, use a map.

## 3. Unordered map syntax

```cpp
#include <unordered_map>
std::unordered_map<int, int> freq;
++freq[2];  // Inserts missing key with value 0, then increments.
++freq[2];  // Now count is 2.
auto it = freq.find(9);
int count = (it == freq.end()) ? 0 : it->second;
```

| Method | Meaning |
|---|---|
| freq[x] | Access value; inserts zero for a missing int value |
| freq.find(x) | Returns iterator or end() without inserting |
| freq.count(x) | Returns 0 or 1 for key presence |
| freq.size() | Number of distinct keys |

Expected O(1) per lookup/insertion; worst-case O(k) with k distinct keys. Map iteration order is unspecified. std::map uses ordered keys and O(log k) operations.

## 4. Dry run

| Value read | Count of 2 | Count of -1 | Count of 5 |
|---|---:|---:|---:|
| 2 | 1 | 0 | 0 |
| -1 | 1 | 1 | 0 |
| 2 | 2 | 1 | 0 |
| 5 | 2 | 1 | 1 |
| -1 | 2 | 2 | 1 |
| 2 | 3 | 2 | 1 |

Queries for 2, -1, 9, 5 return 3, 2, 0, 1. The number 9 is not inserted.

## 5. Independent practice

- Count occurrences of any integer in a plain array by linear scan.
- Count frequencies of digits 0..9 with a fixed array.
- Count occurrences of arbitrary integers using unordered_map (program 149).
- Variation: determine whether any value repeats. Explain the difference between distinct keys and total elements.
- Variation: find the first value that occurs exactly once, preserving input order.

Do not jump to Two Sum until you can construct and explain a frequency map without help.

## 6. Recall pattern

Repeated lookup or counting -> consider precomputation or hashing. Sorted order or guaranteed logarithmic lookup -> consider an ordered map. Small bounded domain -> consider a count array. First identify the input constraints.

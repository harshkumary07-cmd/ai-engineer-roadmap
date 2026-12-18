# Day 04 — Hashing and Frequency Counting (C++17)

**AI Engineer Journey | Harsh Kumar | Placement Academy**

Prerequisites: arrays, loops, vectors, references and time/space complexity. These are planned notes; implementation and independent assessment are pending.

## 1. Why hashing?

Suppose a list contains 1, 3, 2, 1, 3, 1 and we repeatedly ask how often a value occurs.

A brute-force query scans all n elements each time. For q queries, it costs O(nq) time.
Instead, preprocess the frequencies once and look up a key when needed.

```mermaid
flowchart LR
    A[Input data] --> B[Count or store keys]
    B --> C[Frequency table]
    D[Requested key] --> C
    C --> E[Answer]
```

**Hashing** maps a key to a hash value used to locate its associated entry in a hash table. Different keys can share a hash or bucket (a collision); the table must resolve collisions and compare keys correctly. Hash tables support efficient lookup, insertion and deletion on average.

Direct addressing uses a key itself (or an offset) as an array index. It is a related counting technique, not a general hash table. Learn direct addressing first, then hash-table containers.

## 2. Direct addressing for bounded nonnegative integers

Allowed values: 0 through 100 inclusive.

```cpp
int frequency[101] = {};
int arr[] = {1, 3, 2, 1, 3, 1};

for (int i = 0; i < 6; i++) {
    frequency[arr[i]]++;
}

cout << frequency[1];  // 3
cout << frequency[3];  // 2
```

| Input | freq[1] | freq[2] | freq[3] |
| ---: | ---: | ---: | ---: |
| Start | 0 | 0 | 0 |
| 1 | 1 | 0 | 0 |
| 3 | 1 | 0 | 1 |
| 2 | 1 | 1 | 1 |
| 1 | 2 | 1 | 1 |
| 3 | 2 | 1 | 2 |
| 1 | 3 | 1 | 2 |

Preprocessing costs O(n+R) including initialization for range size R; each query is O(1); memory O(R). If values may be negative, huge or sparse, a small frequency array is inappropriate. Validate the range before indexing.

## 3. Character frequency

For ASCII lowercase English letters, map 'a' to index 0, 'b' to 1, ..., 'z' to 25:

```cpp
int frequency[26] = {};
string text = "banana";

for (char ch : text) {
    frequency[ch - 'a']++;
}

cout << frequency['a' - 'a'];  // 3
```

The expression assumes the system's usual contiguous lowercase ASCII encoding and lowercase input only. For arbitrary text use a suitable map or proper Unicode-processing approach.

```text
character:  a  b  c ... n ... z
index:      0  1  2    13    25
banana:     3  1  0     2     0
```

## 4. Associative containers

| Container | Model | Unique keys? | Iteration order | Typical lookup/update |
| --- | --- | --- | --- | --- |
| map | Ordered associative container | Yes | Sorted by key | O(log k) |
| unordered_map | Hash table | Yes | Not specified | O(1) average; O(k) worst |
| set | Ordered unique values | Yes | Sorted | O(log k) |
| unordered_set | Hash-based unique values | Yes | Not specified | O(1) average; O(k) worst |

k is the number of distinct keys. Headers: <map>, <unordered_map>, <set>, <unordered_set>. Ordered map/set are commonly implemented with balanced trees. Do not call std::map a hash table.

### map and unordered_map syntax

```cpp
#include <iostream>
#include <map>
#include <unordered_map>
using namespace std;

int main() {
    map<int, int> ordered;
    unordered_map<int, int> counts;

    int arr[] = {5, -2, 5};
    for (int i = 0; i < 3; i++) {
        ordered[arr[i]]++;
        counts[arr[i]]++;
    }

    cout << counts.at(5) << "\n";  // 2

    for (const auto& entry : ordered) {
        cout << entry.first << " " << entry.second << "\n";
    }

    return 0;
}
```

Output:
```text
2
-2 1
5 2
```

Each entry is a key/value pair. first is the key and second is its count. const auto& avoids copying and prevents modification through entry.

| Expression | Meaning |
| --- | --- |
| counts[key]++ | Create missing int count as 0, then increment |
| counts.find(key) | Iterator to key, or end() if absent |
| counts.count(key) | 1 if present, otherwise 0 |
| counts.at(key) | Get existing value; throws if absent |
| counts.erase(key) | Remove key if present |
| counts.size() | Number of distinct keys |

Avoid counts[key] for a read-only existence test: it inserts a missing key. Use find or count. Iteration order of unordered_map is unspecified, so do not depend on it for sorted output or tie-breaking.

## 5. Frequency and distinct-element patterns

### Most frequent value

After frequency counting, scan entries, keeping the highest count. Define tie-breaking in the problem (for example, smaller key wins). Without an explicit rule, multiple answers might be valid.

Input [4,4,2,2,3]: count 4=2, 2=2, 3=1. With smallest-key tie-break, answer 2.

### First non-repeating number

Build full frequency counts. Traverse the original array left to right and return the first value with count == 1. Do not iterate through an unordered map to find the "first" original occurrence.

Input [5, 2, 5, 7, 2] -> 7 at index 3.

### Count distinct

Insert each value into unordered_set. The resulting size equals the number of distinct values. An alternative is map.size() after counting.

## 6. Anagram check

Two strings are anagrams if their character multisets (character frequencies) match. This exercise accepts lowercase ASCII letters only.

Input "listen", "silent": equal length and same frequencies.

- Check lengths.
- Increment the 26-element table for characters in first string.
- Decrement it for characters in second string.
- If all counts are zero, the strings are anagrams.

Time O(n+m+26), auxiliary O(26)=O(1) for fixed alphabet. Sort-and-compare alternative takes O(n log n + m log m) comparisons.

## 7. Two Sum — why a hash table improves brute force

Given an array and target, find two distinct indices whose values sum to target. Return any pair, or report none.

Brute force: compare every pair (i,j) with i < j. O(n²) time, O(1) auxiliary.

Improved hash approach:
1. Scan from left to right.
2. Need = target - current.
3. Check if need was already seen; if so, return those distinct indices.
4. Otherwise remember current's index.

| i | Current | Need (target=9) | Previously seen | Action |
| ---: | ---: | ---: | --- | --- |
| 0 | 2 | 7 | {} | store 2 -> 0 |
| 1 | 7 | 2 | {2:0} | return 0,1 |

Check before insertion so an element cannot match itself. [3,3], target 6 correctly uses indices 0 and 1. Use a sufficiently wide numeric type for target-current.

Expected O(n) time and O(n) memory; hash collisions can make worst-case time O(n²). A sorting/two-pointer alternative requires preserving original indices.

## 8. Common mistakes and interview checks

- Indexing beyond a frequency array's valid range.
- Forgetting to initialize the count array to zero.
- Confusing map's sorted order with unordered_map's unspecified order.
- Using [] to check existence and accidentally inserting a missing key.
- Assuming hash lookup is always O(1), even worst case.
- Ignoring negative numbers, duplicate values, empty arrays or tie-breaking.

**Practice:** Programs 66–72 in Day04_All_Programs.md. For each, first state input/output and do a dry run. Then implement without reading the solution. Hashing is a tool for logic, not a shortcut for understanding.

Revision: Day 05 ___ | Day 07 ___ | Day 14 ___ | Day 30 ___

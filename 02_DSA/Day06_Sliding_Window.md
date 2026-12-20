# Day 06 — Sliding Window (C++)

## 1. Definition

A sliding window is a technique for processing **contiguous** ranges of a sequence. Instead of recomputing every range from scratch, maintain information about the current window as its boundaries change.

A subarray or substring occupies consecutive positions. A subsequence may skip elements; a sliding window is not a general solution for subsequences.

```text
Array: [2, 1, 5, 1, 3, 2]
        [-----]            first window of length 3
           [-----]         remove 2, add 1
              [-----]      remove 1, add 3
                 [-----]   remove 5, add 2
```

| Type | Goal | Typical maintained state |
|---|---|---|
| Fixed window | Process exactly k consecutive elements | Running sum, frequencies |
| Variable maximum | Longest valid window | Count, distinct count, sum |
| Variable minimum | Shortest window meeting a condition | Sum, coverage |
| When it fails | Validity not predictable after moving boundaries | Consider prefixes, hashing, other methods |

All code examples here assume the input fits stated constraints.

## 2. Fixed-size window

**Problem:** Maximum sum of k consecutive elements in [2,1,5,1,3,2], k=3.

Brute force calculates each sum using k operations; O((n-k+1)k), commonly O(nk). Optimized approach calculates first window once, then removes the outgoing element and adds the incoming element.

| [left,right] | Values | Running sum | Best |
|---|---|---:|---:|
| [0,2] | 2,1,5 | 8 | 8 |
| [1,3] | 1,5,1 | 7 | 8 |
| [2,4] | 5,1,3 | 9 | 9 |
| [3,5] | 1,3,2 | 6 | 9 |

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> a = {2, 1, 5, 1, 3, 2};
    int k = 3;
    int n = static_cast<int>(a.size());
    if (k < 1 || k > n) return 0;
    long long sum = 0;
    for (int i = 0; i < k; i++) sum += a[i];
    long long best = sum;
    for (int right = k; right < n; right++) {
        sum += a[right];
        sum -= a[right - k];
        best = max(best, sum);
    }
    cout << best << '\n';
}
```

**Invariant:** After updating sum at right, it equals the sum of exactly k elements from right-k+1 to right.

**Time O(n)**, **auxiliary space O(1)**. Use long long for sums of potentially large ints under the stated constraints. Do not initialize best to 0: [-6,-2,-3], k=2 has maximum sum -5.

## 3. Variable-size window (longest valid)

**Problem:** Longest run of ones with at most one zero flipped, [1,0,1,1,0,1], k=1.

```text
Expand right -> Update zero count -> While zeros > k:
                                        remove left
                                        move left
                                   -> Record valid length
```

| right | Incoming | left after shrinking | Zero count | Length | Best |
|---:|---:|---:|---:|---:|---:|
| 0 | 1 | 0 | 0 | 1 | 1 |
| 1 | 0 | 0 | 1 | 2 | 2 |
| 2 | 1 | 0 | 1 | 3 | 3 |
| 3 | 1 | 0 | 1 | 4 | 4 |
| 4 | 0 | 2 | 1 | 3 | 4 |
| 5 | 1 | 2 | 1 | 4 | 4 |

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> a = {1, 0, 1, 1, 0, 1};
    int k = 1, left = 0, zeros = 0, best = 0;
    for (int right = 0; right < static_cast<int>(a.size()); right++) {
        if (a[right] == 0) zeros++;
        while (zeros > k) {
            if (a[left] == 0) zeros--;
            left++;
        }
        best = max(best, right - left + 1);
    }
    cout << best << '\n';
}
```

Although a while loop is nested inside the for loop, left never retreats; it advances at most n times in total, just as right does. Thus O(n) total time, not O(n²).

The same approach works for longest substring with no repeated bytes: frequencies in the current window track whether the incoming byte repeats. Remove left until the new byte's frequency is one. Track distinct-count transitions for at-most-k distinct characters.

## 4. Variable-size window (shortest valid)

Target=7, array [2,3,1,2,4,3]. All values strictly positive.

| right | Sum before shrinking | Valid lengths recorded | Window after shrinking |
|---:|---:|---|---|
| 0 | 2 | — | [2] |
| 1 | 5 | — | [2,3] |
| 2 | 6 | — | [2,3,1] |
| 3 | 8 | 4 | [3,1,2] |
| 4 | 10 | 4,3 | [2,4] |
| 5 | 9 | 3,2 | [3] |

Best=2 ([4,3]).

For minimum length, record the length **inside** the shrinking loop while the current window is valid. For maximum length, record **after** invalid windows have been repaired.

With negative values, shrinking could increase sum; the simple positive-only algorithm is not valid. Example [1,-1,5], target 5: the algorithm records length 3, removes 1, stops at sum 4 and misses the length-1 answer [5]. Other problems may require prefix sums and a deque. Do not memorize sliding window as a universal solution.

## 5. Decision and pseudocode

```text
Is the requested range contiguous?
    No  -> Usually not a sliding-window problem.
    Yes -> Exact k?
               Yes -> Fixed-size running state.
               No  -> Can adding/removing boundaries repair validity?
                          Yes -> Variable-size window.
                          No  -> Find another strategy.
```

Longest: expand, update state, WHILE invalid shrink, update best.

Shortest (positive-sum example): expand, update sum, WHILE valid update minimum and shrink.

## 6. Edge cases and mistakes

- Fixed k=0 or k>n: invalid input in these exercises.
- Empty input: longest length is 0; minimum returns 0 if impossible.
- All-negative fixed maximum: initialize from first window.
- Using if instead of while for repeated shrinking.
- Updating maximum while the window is invalid.
- Forgetting +1 for inclusive endpoints.
- Confusing exact k with at most k or at least k.
- Using an entire-input frequency map rather than updating as bytes leave the window.
- Forgetting to cast char to unsigned char before using it as an array index.
- Unicode text needs different handling; these C++ exercises count bytes.

## 7. Practice progression

| Stage | Program | Reasoning checkpoint |
|---|---|---|
| Core | 96 | State the outgoing index |
| Core | 97 | Count only complete windows |
| Core | 98 | Why must we shrink more than once? |
| Intermediate | 99 | Which frequency changes? |
| Intermediate | 100 | Why strictly positive inputs? |
| Stretch | 101 | Maintain distinct count |

See [all programs](Day06_All_Programs.md) *after* writing your own attempt. For each, first state constraints, draw a dry run, write pseudocode, then implement.

Independent tasks: maximum average of k elements; revisit maximum consecutive ones with k=0; smallest positive-sum window; identify a counterexample to using variable sum windows on negative values.

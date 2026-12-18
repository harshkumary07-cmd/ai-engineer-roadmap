# Day 04 — All C++ Practice Programs (66–77)

**Reference solutions — attempt independently before opening code.**

Use C++17. Copy one complete block into one source file; the combined runner contains the same implementations with a single program selector. Inputs are whitespace separated. All array exercises accept 0 <= n <= 10000. Numeric inputs must fit int. Lowercase-word tasks accept nonempty ASCII lowercase words. Output is concise to simplify testing. Auxiliary memory excludes input and required output.

| Number | Exercise |
| ---: | --- |
| 66 | Frequency Queries Using an Array |
| 67 | Count Integer Frequencies Using map |
| 68 | First Non-Repeating Element Index |
| 69 | Lowercase Character Frequency |
| 70 | Most Frequent Number (Smallest Tie Break) |
| 71 | Check Anagram (Lowercase Words) |
| 72 | Two Sum Using Hashing |
| 73 | Selection Sort |
| 74 | Bubble Sort With Early Exit |
| 75 | Insertion Sort |
| 76 | Counting Sort for Integers 0 to 100 |
| 77 | Sort 0s, 1s and 2s by Counting |

## Practice program details

---

## Program 66 — Frequency Queries Using an Array

**Approach:** Count values in [0,100], then answer each query by direct indexing.

**Sample input**

```text
6
1 3 2 1 3 1
3
1 3 0
```

**Sample output**

```text
3
2
0
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int frequency[101] = {};

    for (int i = 0; i < n; i++) {
        if (nums[i] < 0 || nums[i] > 100) {
            cout << "Value out of range\n";
            return 0;
        }
        frequency[nums[i]]++;
    }

    int q;
    if (!(cin >> q) || q < 0 || q > 10000) {
        cout << "Invalid query count\n";
        return 0;
    }

    for (int i = 0; i < q; i++) {
        int key;
        if (!(cin >> key) || key < 0 || key > 100) {
            cout << "Invalid query\n";
            return 0;
        }

        cout << frequency[key] << "\n";
    }
    return 0;
}
```

**Complexity:** O(n+q+R) time, O(R) auxiliary; R=101 here.

**Revision point:** Initialize every frequency to zero; reject out-of-range keys.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0 2 0 100` | `0; 0` |
| `2 1 101` | `Value out of range` |
| `1 100 1 100` | `1` |

---

## Program 67 — Count Integer Frequencies Using map

**Approach:** Use keys as values and entries as counts; iterate in sorted key order.

**Sample input**

```text
5
3 -2 3 5 -2
```

**Sample output**

```text
-2 2
3 2
5 1
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    map<int, int> frequency;

    for (int i = 0; i < n; i++) {
        frequency[nums[i]]++;
    }

    for (const auto& entry : frequency) {
        cout << entry.first << " " << entry.second << "\n";
    }
    return 0;
}
```

**Complexity:** O(n log(k+1)+k) time, O(k) extra; k distinct keys.

**Revision point:** map is ordered and supports negative and sparse keys.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | (no visible text) |
| `3 8 8 8` | `8 3` |

---

## Program 68 — First Non-Repeating Element Index

**Approach:** Count all values, then scan original order and stop at first count of one.

**Sample input**

```text
5
5 2 5 7 2
```

**Sample output**

```text
3
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    unordered_map<int, int> frequency;

    for (int i = 0; i < n; i++) {
        frequency[nums[i]]++;
    }

    int index = -1;

    for (int i = 0; i < n; i++) {
        if (frequency.at(nums[i]) == 1) {
            index = i;
            break;
        }
    }

    cout << index << "\n";
    return 0;
}
```

**Complexity:** Expected O(n) time, worst O(n²); O(k) extra memory.

**Revision point:** Do not use unordered_map iteration to infer original positions.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `4 1 1 2 2` | `-1` |
| `1 -5` | `0` |
| `0` | `-1` |

---

## Program 69 — Lowercase Character Frequency

**Approach:** Count ASCII lowercase letters; print nonzero counts in alphabetical order.

**Sample input**

```text
banana
```

**Sample output**

```text
a 3
b 1
n 2
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    string text;

    if (!(cin >> text)) {
        cout << "Invalid input\n";
        return 0;
    }

    int frequency[26] = {};

    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            cout << "Lowercase letters only\n";
            return 0;
        }
        frequency[ch - 'a']++;
    }

    for (int i = 0; i < 26; i++) {
        if (frequency[i] > 0) {
            cout << static_cast<char>('a' + i)
                 << " " << frequency[i] << "\n";
        }
    }
    return 0;
}
```

**Complexity:** O(n+26) time and O(26) auxiliary.

**Revision point:** Input is one nonempty lowercase word on an ASCII-compatible system.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `z` | `z 1` |
| `aB` | `Lowercase letters only` |

---

## Program 70 — Most Frequent Number (Smallest Tie Break)

**Approach:** Count distinct keys; choose highest frequency, smallest numerical value in a tie.

**Sample input**

```text
5
4 4 2 2 3
```

**Sample output**

```text
2 2
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    if (nums.empty()) {
        cout << "No element\n";
        return 0;
    }

    unordered_map<int, int> frequency;

    for (int i = 0; i < n; i++) {
        frequency[nums[i]]++;
    }

    int answer = nums[0];
    int bestCount = 0;

    for (const auto& entry : frequency) {
        int value = entry.first;
        int count = entry.second;

        if (count > bestCount ||
            (count == bestCount && value < answer)) {
            answer = value;
            bestCount = count;
        }
    }

    cout << answer << " " << bestCount << "\n";
    return 0;
}
```

**Complexity:** Expected O(n), worst O(n²); O(k) auxiliary.

**Revision point:** Use explicit tie-breaking, not accidental hash iteration order.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `3 -3 -2 -3` | `-3 2` |
| `0` | `No element` |
| `3 1 2 3` | `1 1` |

---

## Program 71 — Check Anagram (Lowercase Words)

**Approach:** Reject unsupported characters; increment first word counts and decrement second; verify all zero.

**Sample input**

```text
listen silent
```

**Sample output**

```text
Anagram
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    string first, second;

    if (!(cin >> first >> second)) {
        cout << "Invalid input\n";
        return 0;
    }

    int frequency[26] = {};

    for (char ch : first) {
        if (ch < 'a' || ch > 'z') {
            cout << "Lowercase letters only\n";
            return 0;
        }
        frequency[ch - 'a']++;
    }

    for (char ch : second) {
        if (ch < 'a' || ch > 'z') {
            cout << "Lowercase letters only\n";
            return 0;
        }
        frequency[ch - 'a']--;
    }

    bool isAnagram = (first.size() == second.size());
    for (int i = 0; i < 26; i++) {
        if (frequency[i] != 0) {
            isAnagram = false;
            break;
        }
    }

    cout << (isAnagram ? "Anagram" : "Not anagram") << "\n";
    return 0;
}
```

**Complexity:** O(n+m+26) time, O(26) extra.

**Revision point:** Same length alone is insufficient; exact counts matter.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `aab aba` | `Anagram` |
| `ab aa` | `Not anagram` |
| `a aa` | `Not anagram` |
| `a A` | `Lowercase letters only` |

---

## Program 72 — Two Sum Using Hashing

**Approach:** For each value, search complement in earlier elements before storing current index.

**Sample input**

```text
4
2 7 11 15
9
```

**Sample output**

```text
0 1
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int target;
    if (!(cin >> target)) {
        cout << "Invalid target\n";
        return 0;
    }

    unordered_map<long long, int> seen;

    for (int i = 0; i < n; i++) {
        long long need = static_cast<long long>(target) - nums[i];

        auto it = seen.find(need);
        if (it != seen.end()) {
            cout << it->second << " " << i << "\n";
            return 0;
        }

        if (seen.find(nums[i]) == seen.end()) {
            seen[nums[i]] = i;
        }
    }

    cout << "No pair\n";
    return 0;
}
```

**Complexity:** Expected O(n), worst O(n²); O(n) extra.

**Revision point:** Check before insertion; long long complement avoids int overflow.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `2 3 3 6` | `0 1` |
| `1 3 6` | `No pair` |
| `3 -2147483648 2147483647 0 -1` | `0 1` |
| `0 0` | `No pair` |

---

## Program 73 — Selection Sort

**Approach:** Select minimum remaining element and put into first unsorted position.

**Sample input**

```text
5
5 2 4 1 3
```

**Sample output**

```text
1 2 3 4 5
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (nums[j] < nums[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            swap(nums[i], nums[minIndex]);
        }
    }

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Θ(n²) all cases, O(1) auxiliary.

**Revision point:** The sorted prefix grows one element per pass.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | (no visible text) |
| `1 -7` | `-7` |
| `4 3 -2 3 -8` | `-8 -2 3 3` |
| `4 1 2 3 4` | `1 2 3 4` |
| `4 4 3 2 1` | `1 2 3 4` |

---

## Program 74 — Bubble Sort With Early Exit

**Approach:** Swap adjacent out-of-order values, shrink unsorted suffix, stop after no swaps.

**Sample input**

```text
5
5 2 4 1 3
```

**Sample output**

```text
1 2 3 4 5
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (nums[j] > nums[j + 1]) {
                swap(nums[j], nums[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Best Θ(n), average/worst Θ(n²); O(1) auxiliary.

**Revision point:** Compare adjacent elements and avoid reading nums[n].

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | (no visible text) |
| `1 -7` | `-7` |
| `4 3 -2 3 -8` | `-8 -2 3 3` |
| `4 1 2 3 4` | `1 2 3 4` |
| `4 4 3 2 1` | `1 2 3 4` |

---

## Program 75 — Insertion Sort

**Approach:** Save key, shift larger preceding elements right, place key into gap.

**Sample input**

```text
5
5 2 4 1 3
```

**Sample output**

```text
1 2 3 4 5
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    for (int i = 1; i < n; i++) {
        int key = nums[i];
        int j = i - 1;

        while (j >= 0 && nums[j] > key) {
            nums[j + 1] = nums[j];
            j--;
        }

        nums[j + 1] = key;
    }

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** Best Θ(n), average/worst Θ(n²); O(1) auxiliary.

**Revision point:** Check j >= 0 before indexing; keep key before shifting.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | (no visible text) |
| `1 -7` | `-7` |
| `4 3 -2 3 -8` | `-8 -2 3 3` |
| `4 1 2 3 4` | `1 2 3 4` |
| `4 4 3 2 1` | `1 2 3 4` |

---

## Program 76 — Counting Sort for Integers 0 to 100

**Approach:** Count bounded values, then write them in ascending key order.

**Sample input**

```text
5
100 0 3 3 1
```

**Sample output**

```text
0 1 3 3 100
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int frequency[101] = {};

    for (int i = 0; i < n; i++) {
        if (nums[i] < 0 || nums[i] > 100) {
            cout << "Value out of range\n";
            return 0;
        }
        frequency[nums[i]]++;
    }

    int position = 0;
    for (int value = 0; value <= 100; value++) {
        for (int copies = 0; copies < frequency[value]; copies++) {
            nums[position] = value;
            position++;
        }
    }

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** O(n+R) time, O(R) auxiliary, R=101.

**Revision point:** Nested loops reconstruct exactly n total values, not n*R.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | (no visible text) |
| `2 -1 2` | `Value out of range` |
| `3 100 100 100` | `100 100 100` |

---

## Program 77 — Sort 0s, 1s and 2s by Counting

**Approach:** Count occurrences of each of the three values, then overwrite array.

**Sample input**

```text
6
2 0 2 1 1 0
```

**Sample output**

```text
0 0 1 1 2 2
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n) || n < 0 || n > 10000) {
        cout << "Invalid size\n";
        return 0;
    }

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> nums[i])) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int count[3] = {};

    for (int i = 0; i < n; i++) {
        if (nums[i] < 0 || nums[i] > 2) {
            cout << "Value out of range\n";
            return 0;
        }
        count[nums[i]]++;
    }

    int position = 0;

    for (int value = 0; value < 3; value++) {
        for (int copies = 0; copies < count[value]; copies++) {
            nums[position++] = value;
        }
    }

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }
    cout << "\n";
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Values are restricted to 0,1,2. Do not claim it sorts arbitrary inputs.

**Additional cases:**

| Input (space-separated) | Expected output |
| --- | --- |
| `0` | (no visible text) |
| `3 1 1 1` | `1 1 1` |
| `2 0 3` | `Value out of range` |

## Independent assessment

- Build frequency query logic and explain direct addressing versus hashing.
- Reimplement first unique index and Two Sum without a reference.
- Dry-run selection, bubble and insertion sort on [4,1,3,2,1].
- Write one sorting algorithm from memory, then test all-equal, sorted and reverse input.
- Record assistance and mistakes; no completed status for copied solutions.

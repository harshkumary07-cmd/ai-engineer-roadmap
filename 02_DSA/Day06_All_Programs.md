# Day 06 — All C++ Programs (90–101)

**Reference solutions, not completed assignments. Attempt first.**

Compile one complete code block at a time using C++17. Each array begins with its size followed by its elements; additional inputs are shown below. Sorted inputs must already be sorted. All positions are zero-based unless stated. For byte-string exercises use ordinary ASCII text (not Unicode graphemes).

| No. | Program |
|---:|---|
| 90 | Reverse an Array In Place |
| 91 | Two Sum in a Sorted Array |
| 92 | Remove Duplicates from Sorted Array |
| 93 | Move Zeroes to the End |
| 94 | Squares of a Sorted Array |
| 95 | Intersection of Two Sorted Arrays |
| 96 | Maximum Sum of K Consecutive Elements |
| 97 | Count Windows with Average at Least Threshold |
| 98 | Longest Ones After Flipping at Most K Zeroes |
| 99 | Longest Substring Without Repeating Characters |
| 100 | Minimum Size Subarray With Sum at Least Target |
| 101 | Longest Substring With At Most K Distinct Bytes |

---

## Program 90 — Reverse an Array In Place

**Input:** Any integer array, including empty.

**Approach:** Start at both ends; swap while left < right, then move inward.

**Sample input**

```text
5
1 2 3 4 5
```

**Sample output**

```text
5 4 3 2 1
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

template <typename T>
void printArray(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i != 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    if (!readArray(a)) return invalidInput();
    int left = 0, right = static_cast<int>(a.size()) - 1;
    while (left < right) {
        swap(a[left], a[right]);
        left++;
        right--;
    }
    printArray(a);
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary space.

**Revision point:** After one swap the outer two positions are final. An empty array starts with right = -1, so the loop does not run.


---

## Program 91 — Two Sum in a Sorted Array

**Input:** Sorted nondecreasing integers; return zero-based indices or -1 -1. Target is a long long.

**Approach:** Compare the sum of the endpoints to target. Move left if too small and right if too large.

**Sample input**

```text
6
1 2 4 6 8 11
10
```

**Sample output**

```text
1 4
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    long long target;
    if (!readArray(a) || !(cin >> target)) return invalidInput();
    int left = 0, right = static_cast<int>(a.size()) - 1;
    while (left < right) {
        long long sum = static_cast<long long>(a[left]) + a[right];
        if (sum == target) {
            cout << left << ' ' << right << '\n';
            return 0;
        }
        if (sum < target) left++;
        else right--;
    }
    cout << "-1 -1\n";
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Sorting an unsorted input would change its original indices. LeetCode 167 instead uses one-based indices.


---

## Program 92 — Remove Duplicates from Sorted Array

**Input:** Sorted nondecreasing integers. Print unique values.

**Approach:** Read pointer visits each element. Write pointer marks the first unused position of the unique prefix.

**Sample input**

```text
7
1 1 2 2 2 4 4
```

**Sample output**

```text
1 2 4
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

template <typename T>
void printArray(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i != 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    if (!readArray(a)) return invalidInput();
    int write = 0;
    for (int read = 0; read < static_cast<int>(a.size()); read++) {
        if (write == 0 || a[read] != a[write - 1]) {
            a[write] = a[read];
            write++;
        }
    }
    a.resize(write);
    printArray(a);
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary; output is the compacted prefix.

**Revision point:** write is the number of unique values so far, not the last index. LeetCode 26 asks for that count and the prefix, not resizing.


---

## Program 93 — Move Zeroes to the End

**Input:** Any integer array.

**Approach:** Copy nonzero elements into the front in original order, then fill the remaining positions with zeros.

**Sample input**

```text
6
0 1 0 3 12 0
```

**Sample output**

```text
1 3 12 0 0 0
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

template <typename T>
void printArray(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i != 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    if (!readArray(a)) return invalidInput();
    int write = 0, n = static_cast<int>(a.size());
    for (int read = 0; read < n; read++) {
        if (a[read] != 0) a[write++] = a[read];
    }
    while (write < n) a[write++] = 0;
    printArray(a);
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Never write ahead of read. The approach is stable: nonzero order is preserved.


---

## Program 94 — Squares of a Sorted Array

**Input:** Sorted integers; square int values using long long.

**Approach:** Largest remaining square must be at one of the ends. Fill a second vector from right to left.

**Sample input**

```text
5
-7 -3 2 3 11
```

**Sample output**

```text
4 9 9 49 121
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

template <typename T>
void printArray(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i != 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    if (!readArray(a)) return invalidInput();
    int n = static_cast<int>(a.size());
    vector<long long> result(n);
    int left = 0, right = n - 1;
    for (int pos = n - 1; pos >= 0; pos--) {
        long long l = 1LL * a[left] * a[left];
        long long r = 1LL * a[right] * a[right];
        if (l > r) {
            result[pos] = l;
            left++;
        } else {
            result[pos] = r;
            right--;
        }
    }
    printArray(result);
    return 0;
}
```

**Complexity:** O(n) time, O(n) output space; O(1) other auxiliary.

**Revision point:** Use 1LL before multiplying. Do not use abs(int) on INT_MIN.


---

## Program 95 — Intersection of Two Sorted Arrays

**Input:** Two sorted arrays. Preserve multiplicity (minimum count in the two arrays).

**Approach:** Advance the pointer with the smaller element; on equality record it and advance both.

**Sample input**

```text
5
1 2 2 4 7
5
2 2 3 4 8
```

**Sample output**

```text
2 2 4
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

template <typename T>
void printArray(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i != 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a, b, result;
    if (!readArray(a) || !readArray(b)) return invalidInput();
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) i++;
        else if (a[i] > b[j]) j++;
        else {
            result.push_back(a[i]);
            i++;
            j++;
        }
    }
    printArray(result);
    return 0;
}
```

**Complexity:** O(n + m) time, O(min(n,m)) output; O(1) other auxiliary.

**Revision point:** Each iteration advances at least one pointer. For distinct intersection, suppress repeated output.


---

## Program 96 — Maximum Sum of K Consecutive Elements

**Input:** Array may contain negative values; 1 <= k <= n.

**Approach:** Compute the first window, then add the incoming element and subtract the outgoing element.

**Sample input**

```text
6
2 1 5 1 3 2
3
```

**Sample output**

```text
9
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    int k;
    if (!readArray(a) || !(cin >> k)) return invalidInput();
    int n = static_cast<int>(a.size());
    if (k < 1 || k > n) return invalidInput();
    long long sum = 0;
    for (int i = 0; i < k; i++) sum += a[i];
    long long best = sum;
    for (int right = k; right < n; right++) {
        sum += a[right];
        sum -= a[right - k];
        best = max(best, sum);
    }
    cout << best << '\n';
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Initialize best with the first valid window, not zero. All sums might be negative.


---

## Program 97 — Count Windows with Average at Least Threshold

**Input:** 1 <= k <= n; integer threshold.

**Approach:** Use a fixed-size sum and compare sum >= k * threshold without floating-point division.

**Sample input**

```text
8
2 2 2 2 5 5 5 8
3 4
```

**Sample output**

```text
3
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    int k, threshold;
    if (!readArray(a) || !(cin >> k >> threshold)) return invalidInput();
    int n = static_cast<int>(a.size());
    if (k < 1 || k > n) return invalidInput();
    long long required = 1LL * k * threshold;
    long long sum = 0;
    int count = 0;
    for (int right = 0; right < n; right++) {
        sum += a[right];
        if (right >= k) sum -= a[right - k];
        if (right >= k - 1 && sum >= required) count++;
    }
    cout << count << '\n';
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Only check full windows. Convert before multiplication.


---

## Program 98 — Longest Ones After Flipping at Most K Zeroes

**Input:** Binary array (0 or 1), k >= 0.

**Approach:** Expand right, count zeros, shrink from the left until the zero count is within budget.

**Sample input**

```text
9
1 1 0 0 1 1 1 0 1
1
```

**Sample output**

```text
5
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    int k;
    if (!readArray(a) || !(cin >> k) || k < 0) return invalidInput();
    for (int x : a) if (x != 0 && x != 1) return invalidInput();
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < static_cast<int>(a.size()); right++) {
        if (a[right] == 0) zeros++;
        while (zeros > k) {
            if (a[left] == 0) zeros--;
            left++;
        }
        best = max(best, right - left + 1);
    }
    cout << best << '\n';
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** This generalizes Day 01's Max Consecutive Ones: k = 0 yields the same result.


---

## Program 99 — Longest Substring Without Repeating Characters

**Input:** Read a whole line, including spaces; ASCII/8-bit byte text.

**Approach:** Maintain byte frequencies. When the newly added byte repeats, shrink until no duplicate remains.

**Sample input**

```text
abcabcbb
```

**Sample output**

```text
3
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    string s;
    if (!getline(cin, s) || s.size() > 100000) return invalidInput();
    array<int, 256> freq{};
    int left = 0, best = 0;
    for (int right = 0; right < static_cast<int>(s.size()); right++) {
        unsigned char current = static_cast<unsigned char>(s[right]);
        freq[current]++;
        while (freq[current] > 1) {
            freq[static_cast<unsigned char>(s[left])]--;
            left++;
        }
        best = max(best, right - left + 1);
    }
    cout << best << '\n';
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary for fixed 256-byte alphabet.

**Revision point:** A set/frequency array tracks the current window, not every character ever seen.


---

## Program 100 — Minimum Size Subarray With Sum at Least Target

**Input:** Strictly positive integer elements and positive long long target. Print 0 when impossible.

**Approach:** Expand until the sum reaches target, record a valid length, then shrink while still valid.

**Sample input**

```text
6
2 3 1 2 4 3
7
```

**Sample output**

```text
2
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    vector<int> a;
    long long target;
    if (!readArray(a) || !(cin >> target) || target <= 0) return invalidInput();
    for (int value : a) if (value <= 0) return invalidInput();
    int n = static_cast<int>(a.size());
    int left = 0, best = n + 1;
    long long sum = 0;
    for (int right = 0; right < n; right++) {
        sum += a[right];
        while (sum >= target) {
            best = min(best, right - left + 1);
            sum -= a[left++];
        }
    }
    cout << (best == n + 1 ? 0 : best) << '\n';
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** The positive-element constraint makes shrinking predictable. Negative values invalidate this reasoning.


---

## Program 101 — Longest Substring With At Most K Distinct Bytes

**Input:** First line k >= 0, second line ASCII/byte string (may be empty).

**Approach:** Maintain frequencies and a count of nonzero buckets. Shrink whenever distinct > k.

**Sample input**

```text
2
eceba
```

**Sample output**

```text
3
```

**Complete working code**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

int main() {
    int k;
    if (!(cin >> k) || k < 0) return invalidInput();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string s;
    if (!getline(cin, s) || s.size() > 100000) return invalidInput();
    array<int, 256> freq{};
    int left = 0, distinct = 0, best = 0;
    for (int right = 0; right < static_cast<int>(s.size()); right++) {
        unsigned char ch = static_cast<unsigned char>(s[right]);
        if (freq[ch] == 0) distinct++;
        freq[ch]++;
        while (distinct > k) {
            unsigned char old = static_cast<unsigned char>(s[left++]);
            freq[old]--;
            if (freq[old] == 0) distinct--;
        }
        best = max(best, right - left + 1);
    }
    cout << best << '\n';
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary for fixed alphabet.

**Revision point:** Only increment distinct for a 0-to-1 transition and decrement for a 1-to-0 transition. k = 0 gives length 0.

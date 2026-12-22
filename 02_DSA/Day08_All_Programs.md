# Day 08 — Complete Reference Programs (102–107)
Attempt the problems first. All code below is reference material, not evidence of independent completion.
Input: n, then n integers, then target. The standalone reference programs validate sorted input except 102. Input and validation cost O(n); search complexity refers only to the search. All indices are zero-based.

## Program 102 — Linear Search (baseline)
**Concept / complexity:** O(n) time, O(1) extra space; unsorted input is allowed.

**Input**
```text
5
8 3 1 3 9
3
```
**Expected output**
```text
1
```

**Complete working C++17 code**
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool readInput(vector<int>& a, int& target) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return static_cast<bool>(cin >> target);
}

int solve(const vector<int>& a, int target) {
    for (int i = 0; i < static_cast<int>(a.size()); i++)
        if (a[i] == target) return i;
    return -1;
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    cout << solve(a, target) << '\n';
    return 0;
}

```

## Program 103 — Exact Binary Search
**Concept / complexity:** O(log n) search time, O(1) extra space.

**Input**
```text
7
2 5 8 12 16 23 38
16
```
**Expected output**
```text
4
```

**Complete working C++17 code**
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool readInput(vector<int>& a, int& target) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return static_cast<bool>(cin >> target);
}

int solve(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    if (!is_sorted(a.begin(), a.end())) {
        cout << "Invalid input: expected sorted array\n";
        return 0;
    }
    cout << solve(a, target) << '\n';
    return 0;
}

```

## Program 104 — Search Insert Position
**Concept / complexity:** First index whose value is >= target, or n. O(log n) search time.

**Input**
```text
4
1 3 5 6
2
```
**Expected output**
```text
1
```

**Complete working C++17 code**
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool readInput(vector<int>& a, int& target) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return static_cast<bool>(cin >> target);
}

int solve(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    if (!is_sorted(a.begin(), a.end())) {
        cout << "Invalid input: expected sorted array\n";
        return 0;
    }
    cout << solve(a, target) << '\n';
    return 0;
}

```

## Program 105 — First Occurrence
**Concept / complexity:** O(log n) search time; continue left after recording a match.

**Input**
```text
5
1 2 2 2 4
2
```
**Expected output**
```text
1
```

**Complete working C++17 code**
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool readInput(vector<int>& a, int& target) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return static_cast<bool>(cin >> target);
}

int solve(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size()) - 1, answer = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] >= target) {
            if (a[mid] == target) answer = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return answer;
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    if (!is_sorted(a.begin(), a.end())) {
        cout << "Invalid input: expected sorted array\n";
        return 0;
    }
    cout << solve(a, target) << '\n';
    return 0;
}

```

## Program 106 — Last Occurrence
**Concept / complexity:** O(log n) search time; continue right after recording a match.

**Input**
```text
5
1 2 2 2 4
2
```
**Expected output**
```text
3
```

**Complete working C++17 code**
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool readInput(vector<int>& a, int& target) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return static_cast<bool>(cin >> target);
}

int solve(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size()) - 1, answer = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= target) {
            if (a[mid] == target) answer = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return answer;
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    if (!is_sorted(a.begin(), a.end())) {
        cout << "Invalid input: expected sorted array\n";
        return 0;
    }
    cout << solve(a, target) << '\n';
    return 0;
}

```

## Program 107 — Count Occurrences
**Concept / complexity:** Two logarithmic searches; O(log n) search time and O(1) extra space.

**Input**
```text
5
1 2 2 2 4
2
```
**Expected output**
```text
3
```

**Complete working C++17 code**
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool readInput(vector<int>& a, int& target) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return static_cast<bool>(cin >> target);
}

int solve(const vector<int>& a, int target) {
    auto first = lower_bound(a.begin(), a.end(), target);
    auto after = upper_bound(a.begin(), a.end(), target);
    return static_cast<int>(after - first);
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    if (!is_sorted(a.begin(), a.end())) {
        cout << "Invalid input: expected sorted array\n";
        return 0;
    }
    cout << solve(a, target) << '\n';
    return 0;
}

```

## Run the combined file
Compile `g++ -std=c++17 -Wall -Wextra day08_practice.cpp -o day08.exe`. Enter the program number, then the same input as above. For example:
```text
103
7
2 5 8 12 16 23 38
16
```
Output: 4.

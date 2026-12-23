# Day 09 — All Reference Programs (108–113)
Attempt independently first. Input: n, n nondecreasing integers, target. Output indices are zero-based; n is a possible boundary, not an element. Each search takes O(log n), plus O(n) input parsing/validation; O(1) auxiliary search space.

## Program 108 — Manual Lower Bound
**Sample input:**
```text
6
1 2 2 2 4 7
2
```
**Expected output:**
```text
1
```
**Full working C++17 code:**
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
    return static_cast<bool>(cin >> target) && is_sorted(a.begin(), a.end());
}

int lowerIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve(const vector<int>& a, int x) {
    cout << lowerIndex(a, x) << '\n';
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a, target);
    return 0;
}

```

## Program 109 — Manual Upper Bound
**Sample input:**
```text
6
1 2 2 2 4 7
2
```
**Expected output:**
```text
4
```
**Full working C++17 code:**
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
    return static_cast<bool>(cin >> target) && is_sorted(a.begin(), a.end());
}

int upperIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= target) low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve(const vector<int>& a, int x) {
    cout << upperIndex(a, x) << '\n';
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a, target);
    return 0;
}

```

## Program 110 — First and Last Occurrence
**Sample input:**
```text
6
1 2 2 2 4 7
2
```
**Expected output:**
```text
1 3
```
**Full working C++17 code:**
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
    return static_cast<bool>(cin >> target) && is_sorted(a.begin(), a.end());
}

int lowerIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}
int upperIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= target) low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve(const vector<int>& a, int x) {
    int l = lowerIndex(a, x), u = upperIndex(a, x);
    if (l == u) cout << "-1 -1\n";
    else cout << l << ' ' << u - 1 << '\n';
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a, target);
    return 0;
}

```

## Program 111 — Count Occurrences Manually
**Sample input:**
```text
6
1 2 2 2 4 7
2
```
**Expected output:**
```text
3
```
**Full working C++17 code:**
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
    return static_cast<bool>(cin >> target) && is_sorted(a.begin(), a.end());
}

int lowerIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}
int upperIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= target) low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve(const vector<int>& a, int x) {
    cout << upperIndex(a, x) - lowerIndex(a, x) << '\n';
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a, target);
    return 0;
}

```

## Program 112 — Floor and Ceiling Indices
**Sample input:**
```text
6
1 2 2 2 4 7
3
```
**Expected output:**
```text
3 4
```
**Full working C++17 code:**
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
    return static_cast<bool>(cin >> target) && is_sorted(a.begin(), a.end());
}

int lowerIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}
int upperIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] <= target) low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve(const vector<int>& a, int x) {
    int l = lowerIndex(a, x), u = upperIndex(a, x);
    int floorIndex = u - 1;
    int ceilIndex = l < static_cast<int>(a.size()) ? l : -1;
    cout << floorIndex << ' ' << ceilIndex << '\n';
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a, target);
    return 0;
}

```

## Program 113 — Closest Value in Sorted Array
**Sample input:**
```text
6
1 2 2 2 4 7
3
```
**Expected output:**
```text
2
```
**Full working C++17 code:**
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
    return static_cast<bool>(cin >> target) && is_sorted(a.begin(), a.end());
}

int lowerIndex(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve(const vector<int>& a, int x) {
    if (a.empty()) {
        cout << "No value\n";
        return;
    }
    int l = lowerIndex(a, x), n = static_cast<int>(a.size());
    if (l == 0) cout << a[0] << '\n';
    else if (l == n) cout << a[n - 1] << '\n';
    else {
        long long left = static_cast<long long>(x) - a[l - 1];
        long long right = static_cast<long long>(a[l]) - x;
        cout << (left <= right ? a[l - 1] : a[l]) << '\n';
    }
}

int main() {
    vector<int> a;
    int target;
    if (!readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a, target);
    return 0;
}

```

## Combined runner
Compile with `g++ -std=c++17 -Wall -Wextra day09_practice.cpp -o day09.exe` and input the program number before n, values and target. Example:
```text
110
6
1 2 2 2 4 7
2
```
Output: 1 3.

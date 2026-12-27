# Day 13 — All Reference Programs (132–137)

Practice the first five independently before viewing the reference. Program 137 is optional after the recursion gate. Inputs contain n in 0..100000 and n int values unless the problem specifies other limits. Each full program is standalone C++17. The combined runner takes the program ID first.

## Program 132 — Find numbers with even digit counts

**Problem:** Input n and n nonnegative integers including zero. Count elements whose decimal representation has an even number of digits. Zero has one digit.

**Sample input:**
```text
5
12 345 2 6 7896
```

**Expected output:**
```text
2
```

**Think first:** Reset the digit count for each number. Keep the original element unchanged.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int& x : a) if (!(cin >> x)) return false;
    return true;
}


void solve(const vector<int>& a) {
    int answer = 0;
    for (int value : a) {
        if (value < 0) { cout << "Invalid input\n"; return; }
        int digits = 0;
        do {
            ++digits;
            value /= 10;
        } while (value != 0);
        if (digits % 2 == 0) ++answer;
    }
    cout << answer << '\n';
}

int main() {
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    solve(a);
    return 0;
}
```

**Complexity:** O(n*d) time for at most d digits per element, O(1) auxiliary space. For fixed-width int, d is bounded. Input storage O(n).

## Program 133 — Concatenate an array with itself

**Problem:** Input n and n integers. Print a vector of length 2*n containing the original sequence twice.

**Sample input:**
```text
3
1 2 1
```

**Expected output:**
```text
1 2 1 1 2 1
```

**Think first:** If the original index is i, what index should the same value occupy in the second half?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int& x : a) if (!(cin >> x)) return false;
    return true;
}

void printArray(const vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

void solve(const vector<int>& a) {
    int n = static_cast<int>(a.size());
    vector<int> ans(2 * n);
    for (int i = 0; i < n; ++i) {
        ans[i] = a[i];
        ans[i + n] = a[i];
    }
    printArray(ans);
}

int main() {
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    solve(a);
    return 0;
}
```

**Complexity:** O(n) time, O(n) required output space; O(1) auxiliary space excluding output. Input storage O(n).

## Program 134 — Remove duplicates from a sorted array

**Problem:** Input n and n nondecreasing integers. Print the unique count and the distinct values. Compact in-place in the input vector.

**Sample input:**
```text
7
0 0 1 1 1 3 3
```

**Expected output:**
```text
3
0 1 3
```

**Think first:** Keep a write index that marks the next available unique position.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int& x : a) if (!(cin >> x)) return false;
    return true;
}

void printArray(const vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

void solve(vector<int>& a) {
    if (!is_sorted(a.begin(), a.end())) {
        cout << "Invalid input\n"; return;
    }
    int k = 0;
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        if (k == 0 || a[i] != a[k - 1]) {
            a[k] = a[i];
            ++k;
        }
    }
    a.resize(k);
    cout << k << '\n';
    printArray(a);
}

int main() {
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    solve(a);
    return 0;
}
```

**Complexity:** O(n) time including validation and O(1) auxiliary space. Input storage O(n).

## Program 135 — Maximum sum of fixed-size subarray

**Problem:** Input n, n integers and window size k in 1..n. Print the largest sum among contiguous subarrays of exactly k elements.

**Sample input:**
```text
6
2 -1 3 4 -2 5
3
```

**Expected output:**
```text
7
```

**Think first:** When the window moves, subtract its outgoing element and add its incoming element.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int& x : a) if (!(cin >> x)) return false;
    return true;
}


void solve(const vector<int>& a) {
    int k, n = static_cast<int>(a.size());
    if (!(cin >> k) || k < 1 || k > n) {
        cout << "Invalid input\n"; return;
    }
    long long sum = 0;
    for (int i = 0; i < k; ++i) sum += a[i];
    long long best = sum;
    for (int i = k; i < n; ++i) {
        sum += static_cast<long long>(a[i]) - a[i - k];
        best = max(best, sum);
    }
    cout << best << '\n';
}

int main() {
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    solve(a);
    return 0;
}
```

**Complexity:** O(n) time, O(1) auxiliary space. Input storage O(n).

## Program 136 — Search insert position — boundary revision

**Problem:** Input n, n nondecreasing integers and target. Return first index where a value >= target, or n when none exists.

**Sample input:**
```text
4
1 3 5 6
2
```

**Expected output:**
```text
1
```

**Think first:** Maintain a half-open search interval and never access a[n].

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int& x : a) if (!(cin >> x)) return false;
    return true;
}


void solve(const vector<int>& a) {
    int target;
    if (!(cin >> target) || !is_sorted(a.begin(), a.end())) {
        cout << "Invalid input\n"; return;
    }
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    cout << low << '\n';
}

int main() {
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    solve(a);
    return 0;
}
```

**Complexity:** O(log(n+1)) search time; O(n) input and validation; O(1) auxiliary space. Input storage O(n).

## Program 137 — Recursive maximum — optional extension

**Problem:** Input n (1..1000) and n integers. Find maximum by recursively shrinking the remaining prefix.

**Sample input:**
```text
5
-3 -9 -1 -7 -4
```

**Expected output:**
```text
-1
```

**Think first:** Base case: the maximum of a one-element prefix is its only element. Avoid initializing maximum to zero.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int& x : a) if (!(cin >> x)) return false;
    return true;
}


int maxPrefix(const vector<int>& a, int n) {
    if (n == 1) return a[0];
    return max(a[n - 1], maxPrefix(a, n - 1));
}

void solve(const vector<int>& a) {
    if (a.empty() || a.size() > 1000) {
        cout << "Invalid input\n"; return;
    }
    cout << maxPrefix(a, static_cast<int>(a.size())) << '\n';
}

int main() {
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    solve(a);
    return 0;
}
```

**Complexity:** O(n) time, O(n) call stack. A loop is preferable for a simple maximum scan. Input storage O(n).

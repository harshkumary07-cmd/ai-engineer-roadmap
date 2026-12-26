# Day 12 — All Reference Programs (126–131)

Programs 126–127 are the prerequisite revision. Attempt them before reading solutions. Start recursion only after explaining loops, function calls, pass by reference, and the binary search invariant. Each example has a complete C++17 program. The combined runner expects the program ID on the first line.

## Program 126 — First and last occurrence — revision

**Problem:** Read n (0..100000), n nondecreasing integers, and a target. Return first and last matching indices or -1 -1.

**Sample input:**
```text
7
1 2 2 2 4 7 9
2
```

**Expected output:**
```text
1 3
```

**Think first:** Find the first index >= target and the first index > target.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

int boundary(const vector<int>& a, int target, bool upper) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target || (upper && a[mid] == target))
            low = mid + 1;
        else high = mid;
    }
    return low;
}

void solve() {
    int n, target;
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid input\n"; return;
    }
    vector<int> a(n);
    for (int& x : a)
        if (!(cin >> x)) { cout << "Invalid input\n"; return; }
    if (!(cin >> target) || !is_sorted(a.begin(), a.end())) {
        cout << "Invalid input\n"; return;
    }
    int l = boundary(a, target, false);
    int u = boundary(a, target, true);
    if (l == u) cout << "-1 -1\n";
    else cout << l << ' ' << u - 1 << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(log(n+1)) search time and O(1) auxiliary space; reading and sortedness validation O(n).

## Program 127 — Minimum feasible divisor — revision

**Problem:** Read n (1..100000), n positive integers <= 10^9 and threshold h >= 0. Find smallest positive d with sum(ceil(a[i]/d)) <= h; -1 if impossible.

**Sample input:**
```text
4
1 2 5 9
6
```

**Expected output:**
```text
5
```

**Think first:** Prove that the sum never increases as d increases.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

bool feasible(const vector<int>& a, long long d, long long h) {
    long long total = 0;
    for (int x : a) {
        total += x / d + (x % d != 0);
        if (total > h) return false;
    }
    return true;
}

void solve() {
    int n;
    long long h;
    if (!(cin >> n) || n < 1 || n > 100000) {
        cout << "Invalid input\n"; return;
    }
    vector<int> a(n);
    for (int& x : a)
        if (!(cin >> x) || x < 1 || x > 1000000000) {
            cout << "Invalid input\n"; return;
        }
    if (!(cin >> h) || h < 0) {
        cout << "Invalid input\n"; return;
    }
    if (h < n) { cout << "-1\n"; return; }
    long long low = 1, high = *max_element(a.begin(), a.end());
    while (low < high) {
        long long mid = low + (high - low) / 2;
        if (feasible(a, mid, h)) high = mid;
        else low = mid + 1;
    }
    cout << low << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n log(M+1)) time, M=max(a); O(1) auxiliary space excluding input.

## Program 128 — Recursive sum of natural numbers

**Problem:** Read n in 0..1000, compute 1+2+...+n recursively. The bound limits stack depth.

**Sample input:**
```text
5
```

**Expected output:**
```text
15
```

**Think first:** What should sum(0) return? What smaller input moves toward it?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

long long sumTo(int n) {
    if (n == 0) return 0;
    return n + sumTo(n - 1);
}

void solve() {
    int n;
    if (!(cin >> n) || n < 0 || n > 1000) {
        cout << "Invalid input\n"; return;
    }
    cout << sumTo(n) << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n+1) time and O(n+1) call stack. O(1) formula exists; recursion here is educational.

## Program 129 — Recursive factorial

**Problem:** Read n in 0..20; return n!. 20! fits in signed long long; 21! does not.

**Sample input:**
```text
5
```

**Expected output:**
```text
120
```

**Think first:** The base case for 0! is 1; explain why.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

void solve() {
    int n;
    if (!(cin >> n) || n < 0 || n > 20) {
        cout << "Invalid input\n"; return;
    }
    cout << factorial(n) << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n+1) time and O(n+1) stack; iteration uses O(1) auxiliary space.

## Program 130 — Recursive string palindrome

**Problem:** Read one line (possibly empty, at most 1000 characters) after the program ID in the runner. Compare exactly as written, case-sensitive including spaces. Print YES or NO.

**Sample input:**
```text
racecar
```

**Expected output:**
```text
YES
```

**Think first:** Compare outside characters, then shrink the interval at both ends.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

bool palindrome(const string& s, int left, int right) {
    if (left >= right) return true;
    if (s[left] != s[right]) return false;
    return palindrome(s, left + 1, right - 1);
}

void solve() {
    string s;
    if (!getline(cin, s) || s.size() > 1000) {
        cout << "Invalid input\n"; return;
    }
    cout << (palindrome(s, 0, static_cast<int>(s.size()) - 1) ? "YES" : "NO") << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n+1) time and O(n+1) recursion stack. String passed by const reference, not copied.

## Program 131 — Fibonacci — recursion tree and memoization extension

**Problem:** Read n in 0..92; compute F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2). Cache computed values. 92 fits signed long long, 93 does not.

**Sample input:**
```text
10
```

**Expected output:**
```text
55
```

**Think first:** How often does F(3) occur in an uncached recursion tree for F(5)?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

long long fib(int n, vector<long long>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = fib(n - 1, memo) + fib(n - 2, memo);
    return memo[n];
}

void solve() {
    int n;
    if (!(cin >> n) || n < 0 || n > 92) {
        cout << "Invalid input\n"; return;
    }
    vector<long long> memo(n + 1, -1);
    cout << fib(n, memo) << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n+1) time and space including cache and stack. Iteration can use O(1) auxiliary space; memoization is an optional introduction.

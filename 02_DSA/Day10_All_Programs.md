# Day 10 — All Reference Programs (114–119)

**Practice rule:** Read the problem and hint, dry-run, then write your own solution before opening the reference. Programs 114–117 are core; 118–119 are extensions. All code is standalone C++17. The combined runner expects the program ID before the sample input.

## Program 114 — Integer square root

**Problem:** Given nonnegative x <= 10^18, return floor(sqrt(x)).

**Sample input:**
```text
26
```

**Expected output:**
```text
5
```

**Think first:** How can you test whether mid squared is at most x without multiplying?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

long long floorSqrt(long long x) {
    long long low = 0, high = x;
    while (low < high) {
        long long mid = low + (high - low + 1) / 2;
        // mid > 0 here. Division avoids multiplication overflow.
        if (mid <= x / mid) low = mid;
        else high = mid - 1;
    }
    return low;
}

void solve() {
    long long x;
    if (!(cin >> x) || x < 0 || x > 1000000000000000000LL) {
        cout << "Invalid input\n"; return;
    }
    cout << floorSqrt(x) << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(log(x + 1)) time; O(1) extra space.

## Program 115 — Find first true — bad version simulation

**Problem:** Versions 1..n. Input n and first bad version b; b = n+1 means no bad version. Return first bad or -1. This is a local simulation, not an external API.

**Sample input:**
```text
10 6
```

**Expected output:**
```text
6
```

**Think first:** When a version is bad, can the first bad version be to its right?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

bool isBad(long long version, long long firstBad) {
    return version >= firstBad;
}

void solve() {
    long long n, b;
    if (!(cin >> n >> b) || n < 1 || n > 1000000000LL ||
        b < 1 || b > n + 1) {
        cout << "Invalid input\n"; return;
    }
    long long low = 1, high = n + 1;
    while (low < high) {
        long long mid = low + (high - low) / 2;
        if (isBad(mid, b)) high = mid;
        else low = mid + 1;
    }
    cout << (low == n + 1 ? -1 : low) << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(log n) time; O(1) extra space.

## Program 116 — Smallest divisor under a threshold

**Problem:** Choose smallest positive divisor d such that sum of ceil(a[i]/d) <= limit. All values are positive; return -1 if impossible.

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

**Think first:** Try divisors 1, 2, 3, 4, 5; write the ceiling sum each time.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

// Input: n (1..100000), n positive integers (<= 10^9), then limit.
bool readPositive(vector<long long>& a, long long& limit) {
    int n;
    if (!(cin >> n) || n < 1 || n > 100000) return false;
    a.resize(n);
    for (auto& x : a)
        if (!(cin >> x) || x < 1 || x > 1000000000LL) return false;
    return static_cast<bool>(cin >> limit);
}

bool feasible(const vector<long long>& a, long long d, long long limit) {
    long long total = 0;
    for (long long x : a) {
        total += x / d + (x % d != 0);
        if (total > limit) return false;
    }
    return true;
}

void solve() {
    vector<long long> a;
    long long limit;
    if (!readPositive(a, limit) || limit < 0) {
        cout << "Invalid input\n"; return;
    }
    if (limit < static_cast<long long>(a.size())) {
        cout << "-1\n"; return;
    }
    long long low = 1, high = *max_element(a.begin(), a.end());
    while (low < high) {
        long long mid = low + (high - low) / 2;
        if (feasible(a, mid, limit)) high = mid;
        else low = mid + 1;
    }
    cout << low << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n log M + n) time, M = max(a); O(1) auxiliary search space, O(n) input storage.

## Program 117 — Minimum eating speed (Koko pattern)

**Problem:** Given positive pile sizes and h hours, one pile per hour, at most k bananas per hour. Return minimum integer k that finishes in h hours, or -1 if impossible.

**Sample input:**
```text
4
3 6 7 11
8
```

**Expected output:**
```text
4
```

**Think first:** Why does every nonempty pile require at least one hour?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

// Input: n (1..100000), n positive integers (<= 10^9), then limit.
bool readPositive(vector<long long>& a, long long& limit) {
    int n;
    if (!(cin >> n) || n < 1 || n > 100000) return false;
    a.resize(n);
    for (auto& x : a)
        if (!(cin >> x) || x < 1 || x > 1000000000LL) return false;
    return static_cast<bool>(cin >> limit);
}

bool canFinish(const vector<long long>& piles, long long speed, long long h) {
    long long hours = 0;
    for (long long pile : piles) {
        hours += pile / speed + (pile % speed != 0);
        if (hours > h) return false;
    }
    return true;
}

void solve() {
    vector<long long> piles;
    long long h;
    if (!readPositive(piles, h) || h < 0) {
        cout << "Invalid input\n"; return;
    }
    if (h < static_cast<long long>(piles.size())) {
        cout << "-1\n"; return;
    }
    long long low = 1, high = *max_element(piles.begin(), piles.end());
    while (low < high) {
        long long mid = low + (high - low) / 2;
        if (canFinish(piles, mid, h)) high = mid;
        else low = mid + 1;
    }
    cout << low << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n log M + n) time; O(1) auxiliary space, O(n) input storage.

## Program 118 — Minimum shipping capacity

**Problem:** Ship positive package weights in the given order, no splitting; minimize daily capacity to finish within d days. Return -1 if d = 0.

**Sample input:**
```text
5
1 2 3 4 5
3
```

**Expected output:**
```text
6
```

**Think first:** Explain why the minimum possible capacity is the heaviest package.

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

// Input: n (1..100000), n positive integers (<= 10^9), then limit.
bool readPositive(vector<long long>& a, long long& limit) {
    int n;
    if (!(cin >> n) || n < 1 || n > 100000) return false;
    a.resize(n);
    for (auto& x : a)
        if (!(cin >> x) || x < 1 || x > 1000000000LL) return false;
    return static_cast<bool>(cin >> limit);
}

bool canShip(const vector<long long>& weights, long long capacity, long long days) {
    long long usedDays = 1, load = 0;
    for (long long w : weights) {
        if (w > capacity) return false;
        if (load + w > capacity) {
            ++usedDays;
            load = 0;
        }
        load += w;
        if (usedDays > days) return false;
    }
    return true;
}

void solve() {
    vector<long long> weights;
    long long days;
    if (!readPositive(weights, days) || days < 0) {
        cout << "Invalid input\n"; return;
    }
    if (days == 0) { cout << "-1\n"; return; }
    long long low = *max_element(weights.begin(), weights.end());
    long long high = accumulate(weights.begin(), weights.end(), 0LL);
    while (low < high) {
        long long mid = low + (high - low) / 2;
        if (canShip(weights, mid, days)) high = mid;
        else low = mid + 1;
    }
    cout << low << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n log(S + 1)) time; S = sum(weights); O(1) auxiliary space, O(n) input storage.

## Program 119 — Maximize minimum placement distance (extension)

**Problem:** Input n, n nonnegative positions <= 10^9, and count k (2 <= k <= n). Place k objects at distinct input slots, maximizing the minimum distance. Duplicate coordinates allowed.

**Sample input:**
```text
5
1 2 4 8 9
3
```

**Expected output:**
```text
3
```

**Think first:** Why is this last true rather than first true?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

bool canPlace(const vector<long long>& positions, long long distance, int k) {
    int placed = 1;
    long long last = positions[0];
    for (size_t i = 1; i < positions.size(); ++i) {
        if (positions[i] - last >= distance) {
            ++placed;
            last = positions[i];
            if (placed >= k) return true;
        }
    }
    return false;
}

void solve() {
    int n, k;
    if (!(cin >> n) || n < 2 || n > 100000) {
        cout << "Invalid input\n"; return;
    }
    vector<long long> positions(n);
    for (auto& x : positions) {
        if (!(cin >> x) || x < 0 || x > 1000000000LL) {
            cout << "Invalid input\n"; return;
        }
    }
    if (!(cin >> k) || k < 2 || k > n) {
        cout << "Invalid input\n"; return;
    }
    sort(positions.begin(), positions.end());
    long long low = 0, high = positions.back() - positions.front();
    while (low < high) {
        long long mid = low + (high - low + 1) / 2;
        if (canPlace(positions, mid, k)) low = mid;
        else high = mid - 1;
    }
    cout << low << '\n';
}

int main() {
    solve();
    return 0;
}
```

**Complexity:** O(n log n + n log(R + 1)) time, R = coordinate span; O(n) input storage, O(log n) typical sort stack; search itself O(1) extra.

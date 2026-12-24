// Day 10: reference runner. Enter program ID first, followed by its input.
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


// Program 114: Integer square root
namespace program114 {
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
}

// Program 115: Find first true — bad version simulation
namespace program115 {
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
}

// Program 116: Smallest divisor under a threshold
namespace program116 {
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
}

// Program 117: Minimum eating speed (Koko pattern)
namespace program117 {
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
}

// Program 118: Minimum shipping capacity
namespace program118 {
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
}

// Program 119: Maximize minimum placement distance (extension)
namespace program119 {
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
}

int main() {
    int id;
    if (!(cin >> id)) return 0;
    switch (id) {
        case 114: program114::solve(); break;
        case 115: program115::solve(); break;
        case 116: program116::solve(); break;
        case 117: program117::solve(); break;
        case 118: program118::solve(); break;
        case 119: program119::solve(); break;
        default: cout << "Invalid program ID\n";
    }
    return 0;
}

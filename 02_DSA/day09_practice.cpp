// Day 09 reference runner: program id, n, n sorted values, target.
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

// Program 108: Manual Lower Bound
namespace program108 {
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
}

// Program 109: Manual Upper Bound
namespace program109 {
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
}

// Program 110: First and Last Occurrence
namespace program110 {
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
}

// Program 111: Count Occurrences Manually
namespace program111 {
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
}

// Program 112: Floor and Ceiling Indices
namespace program112 {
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
}

// Program 113: Closest Value in Sorted Array
namespace program113 {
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
}

int main() {
    int id, target;
    vector<int> a;
    if (!(cin >> id) || id < 108 || id > 113 || !readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    switch (id) {
        case 108: program108::solve(a, target); break;
        case 109: program109::solve(a, target); break;
        case 110: program110::solve(a, target); break;
        case 111: program111::solve(a, target); break;
        case 112: program112::solve(a, target); break;
        case 113: program113::solve(a, target); break;
        default: return 1;
    }
    return 0;
}

// Day 13 runner: enter ID, then n, n integers, and any additional input.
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

// Program 132: Find numbers with even digit counts
namespace program132 {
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
}

// Program 133: Concatenate an array with itself
namespace program133 {
void solve(const vector<int>& a) {
    int n = static_cast<int>(a.size());
    vector<int> ans(2 * n);
    for (int i = 0; i < n; ++i) {
        ans[i] = a[i];
        ans[i + n] = a[i];
    }
    printArray(ans);
}
}

// Program 134: Remove duplicates from a sorted array
namespace program134 {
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
}

// Program 135: Maximum sum of fixed-size subarray
namespace program135 {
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
}

// Program 136: Search insert position — boundary revision
namespace program136 {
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
}

// Program 137: Recursive maximum — optional extension
namespace program137 {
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
}

int main() {
    int id;
    if (!(cin >> id)) return 0;
    if (id < 132 || id > 137) { cout << "Invalid program ID\n"; return 0; }
    vector<int> a;
    if (!readArray(a)) { cout << "Invalid input\n"; return 0; }
    switch (id) {
        case 132: program132::solve(a); break;
        case 133: program133::solve(a); break;
        case 134: program134::solve(a); break;
        case 135: program135::solve(a); break;
        case 136: program136::solve(a); break;
        case 137: program137::solve(a); break;
    }
    return 0;
}

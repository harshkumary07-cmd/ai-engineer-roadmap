// Day 12: enter program ID then inputs. For 130, text goes on the next line.
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

// Program 126: First and last occurrence — revision
namespace program126 {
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
}

// Program 127: Minimum feasible divisor — revision
namespace program127 {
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
}

// Program 128: Recursive sum of natural numbers
namespace program128 {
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
}

// Program 129: Recursive factorial
namespace program129 {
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
}

// Program 130: Recursive string palindrome
namespace program130 {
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
}

// Program 131: Fibonacci — recursion tree and memoization extension
namespace program131 {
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
}

int main() {
    int id;
    if (!(cin >> id)) return 0;
    switch (id) {
        case 126: program126::solve(); break;
        case 127: program127::solve(); break;
        case 128: program128::solve(); break;
        case 129: program129::solve(); break;
        case 130: cin.ignore(1000000, '\n'); program130::solve(); break;
        case 131: program131::solve(); break;
        default: cout << "Invalid program ID\n";
    }
    return 0;
}

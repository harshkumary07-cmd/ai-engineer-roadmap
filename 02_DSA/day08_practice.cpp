// Day 08 reference runner. Input: program id, n, n elements, target.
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

// Program 102: Linear Search (baseline)
namespace program102 {
int solve(const vector<int>& a, int target) {
    for (int i = 0; i < static_cast<int>(a.size()); i++)
        if (a[i] == target) return i;
    return -1;
}
}

// Program 103: Exact Binary Search
namespace program103 {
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
}

// Program 104: Search Insert Position
namespace program104 {
int solve(const vector<int>& a, int target) {
    int low = 0, high = static_cast<int>(a.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low;
}
}

// Program 105: First Occurrence
namespace program105 {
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
}

// Program 106: Last Occurrence
namespace program106 {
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
}

// Program 107: Count Occurrences
namespace program107 {
int solve(const vector<int>& a, int target) {
    auto first = lower_bound(a.begin(), a.end(), target);
    auto after = upper_bound(a.begin(), a.end(), target);
    return static_cast<int>(after - first);
}
}

int main() {
    int id;
    vector<int> a;
    int target;
    if (!(cin >> id) || id < 102 || id > 107 || !readInput(a, target)) {
        cout << "Invalid input\n";
        return 0;
    }
    if (id != 102 && !is_sorted(a.begin(), a.end())) {
        cout << "Invalid input: expected sorted array\n";
        return 0;
    }
    int result;
    switch (id) {
        case 102: result = program102::solve(a, target); break;
        case 103: result = program103::solve(a, target); break;
        case 104: result = program104::solve(a, target); break;
        case 105: result = program105::solve(a, target); break;
        case 106: result = program106::solve(a, target); break;
        case 107: result = program107::solve(a, target); break;
        default: return 1;
    }
    cout << result << '\n';
    return 0;
}

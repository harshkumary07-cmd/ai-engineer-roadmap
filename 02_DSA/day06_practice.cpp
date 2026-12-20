// Day 06 reference practice runner. Enter program number on its own line.
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <array>
#include <limits>
using namespace std;

// Read n followed by n integer elements (0 <= n <= 100000).
bool readArray(vector<int>& a) {
    int n;
    if (!(cin >> n) || n < 0 || n > 100000) return false;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) return false;
    }
    return true;
}

template <typename T>
void printArray(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i != 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

int invalidInput() {
    cout << "Invalid input\n";
    return 0;
}

// Program 90: Reverse an Array In Place
namespace program90 {
    int run() {
        vector<int> a;
        if (!readArray(a)) return invalidInput();
        int left = 0, right = static_cast<int>(a.size()) - 1;
        while (left < right) {
            swap(a[left], a[right]);
            left++;
            right--;
        }
        printArray(a);
        return 0;
    }
}

// Program 91: Two Sum in a Sorted Array
namespace program91 {
    int run() {
        vector<int> a;
        long long target;
        if (!readArray(a) || !(cin >> target)) return invalidInput();
        int left = 0, right = static_cast<int>(a.size()) - 1;
        while (left < right) {
            long long sum = static_cast<long long>(a[left]) + a[right];
            if (sum == target) {
                cout << left << ' ' << right << '\n';
                return 0;
            }
            if (sum < target) left++;
            else right--;
        }
        cout << "-1 -1\n";
        return 0;
    }
}

// Program 92: Remove Duplicates from Sorted Array
namespace program92 {
    int run() {
        vector<int> a;
        if (!readArray(a)) return invalidInput();
        int write = 0;
        for (int read = 0; read < static_cast<int>(a.size()); read++) {
            if (write == 0 || a[read] != a[write - 1]) {
                a[write] = a[read];
                write++;
            }
        }
        a.resize(write);
        printArray(a);
        return 0;
    }
}

// Program 93: Move Zeroes to the End
namespace program93 {
    int run() {
        vector<int> a;
        if (!readArray(a)) return invalidInput();
        int write = 0, n = static_cast<int>(a.size());
        for (int read = 0; read < n; read++) {
            if (a[read] != 0) a[write++] = a[read];
        }
        while (write < n) a[write++] = 0;
        printArray(a);
        return 0;
    }
}

// Program 94: Squares of a Sorted Array
namespace program94 {
    int run() {
        vector<int> a;
        if (!readArray(a)) return invalidInput();
        int n = static_cast<int>(a.size());
        vector<long long> result(n);
        int left = 0, right = n - 1;
        for (int pos = n - 1; pos >= 0; pos--) {
            long long l = 1LL * a[left] * a[left];
            long long r = 1LL * a[right] * a[right];
            if (l > r) {
                result[pos] = l;
                left++;
            } else {
                result[pos] = r;
                right--;
            }
        }
        printArray(result);
        return 0;
    }
}

// Program 95: Intersection of Two Sorted Arrays
namespace program95 {
    int run() {
        vector<int> a, b, result;
        if (!readArray(a) || !readArray(b)) return invalidInput();
        size_t i = 0, j = 0;
        while (i < a.size() && j < b.size()) {
            if (a[i] < b[j]) i++;
            else if (a[i] > b[j]) j++;
            else {
                result.push_back(a[i]);
                i++;
                j++;
            }
        }
        printArray(result);
        return 0;
    }
}

// Program 96: Maximum Sum of K Consecutive Elements
namespace program96 {
    int run() {
        vector<int> a;
        int k;
        if (!readArray(a) || !(cin >> k)) return invalidInput();
        int n = static_cast<int>(a.size());
        if (k < 1 || k > n) return invalidInput();
        long long sum = 0;
        for (int i = 0; i < k; i++) sum += a[i];
        long long best = sum;
        for (int right = k; right < n; right++) {
            sum += a[right];
            sum -= a[right - k];
            best = max(best, sum);
        }
        cout << best << '\n';
        return 0;
    }
}

// Program 97: Count Windows with Average at Least Threshold
namespace program97 {
    int run() {
        vector<int> a;
        int k, threshold;
        if (!readArray(a) || !(cin >> k >> threshold)) return invalidInput();
        int n = static_cast<int>(a.size());
        if (k < 1 || k > n) return invalidInput();
        long long required = 1LL * k * threshold;
        long long sum = 0;
        int count = 0;
        for (int right = 0; right < n; right++) {
            sum += a[right];
            if (right >= k) sum -= a[right - k];
            if (right >= k - 1 && sum >= required) count++;
        }
        cout << count << '\n';
        return 0;
    }
}

// Program 98: Longest Ones After Flipping at Most K Zeroes
namespace program98 {
    int run() {
        vector<int> a;
        int k;
        if (!readArray(a) || !(cin >> k) || k < 0) return invalidInput();
        for (int x : a) if (x != 0 && x != 1) return invalidInput();
        int left = 0, zeros = 0, best = 0;
        for (int right = 0; right < static_cast<int>(a.size()); right++) {
            if (a[right] == 0) zeros++;
            while (zeros > k) {
                if (a[left] == 0) zeros--;
                left++;
            }
            best = max(best, right - left + 1);
        }
        cout << best << '\n';
        return 0;
    }
}

// Program 99: Longest Substring Without Repeating Characters
namespace program99 {
    int run() {
        string s;
        if (!getline(cin, s) || s.size() > 100000) return invalidInput();
        array<int, 256> freq{};
        int left = 0, best = 0;
        for (int right = 0; right < static_cast<int>(s.size()); right++) {
            unsigned char current = static_cast<unsigned char>(s[right]);
            freq[current]++;
            while (freq[current] > 1) {
                freq[static_cast<unsigned char>(s[left])]--;
                left++;
            }
            best = max(best, right - left + 1);
        }
        cout << best << '\n';
        return 0;
    }
}

// Program 100: Minimum Size Subarray With Sum at Least Target
namespace program100 {
    int run() {
        vector<int> a;
        long long target;
        if (!readArray(a) || !(cin >> target) || target <= 0) return invalidInput();
        for (int value : a) if (value <= 0) return invalidInput();
        int n = static_cast<int>(a.size());
        int left = 0, best = n + 1;
        long long sum = 0;
        for (int right = 0; right < n; right++) {
            sum += a[right];
            while (sum >= target) {
                best = min(best, right - left + 1);
                sum -= a[left++];
            }
        }
        cout << (best == n + 1 ? 0 : best) << '\n';
        return 0;
    }
}

// Program 101: Longest Substring With At Most K Distinct Bytes
namespace program101 {
    int run() {
        int k;
        if (!(cin >> k) || k < 0) return invalidInput();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string s;
        if (!getline(cin, s) || s.size() > 100000) return invalidInput();
        array<int, 256> freq{};
        int left = 0, distinct = 0, best = 0;
        for (int right = 0; right < static_cast<int>(s.size()); right++) {
            unsigned char ch = static_cast<unsigned char>(s[right]);
            if (freq[ch] == 0) distinct++;
            freq[ch]++;
            while (distinct > k) {
                unsigned char old = static_cast<unsigned char>(s[left++]);
                freq[old]--;
                if (freq[old] == 0) distinct--;
            }
            best = max(best, right - left + 1);
        }
        cout << best << '\n';
        return 0;
    }
}

int main() {
    int choice;
    if (!(cin >> choice)) return invalidInput();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    switch (choice) {
        case 90: return program90::run();
        case 91: return program91::run();
        case 92: return program92::run();
        case 93: return program93::run();
        case 94: return program94::run();
        case 95: return program95::run();
        case 96: return program96::run();
        case 97: return program97::run();
        case 98: return program98::run();
        case 99: return program99::run();
        case 100: return program100::run();
        case 101: return program101::run();
        default: return invalidInput();
    }
}

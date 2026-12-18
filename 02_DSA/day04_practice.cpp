// Day 04 — C++17 reference programs 66–77
// Enter program number, then supply its sample input.
// Namespaces isolate the implementations; only one main().
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <utility>
using namespace std;

// Program 66: Frequency Queries Using an Array
namespace program66 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        int frequency[101] = {};

        for (int i = 0; i < n; i++) {
            if (nums[i] < 0 || nums[i] > 100) {
                cout << "Value out of range\n";
                return 0;
            }
            frequency[nums[i]]++;
        }

        int q;
        if (!(cin >> q) || q < 0 || q > 10000) {
            cout << "Invalid query count\n";
            return 0;
        }

        for (int i = 0; i < q; i++) {
            int key;
            if (!(cin >> key) || key < 0 || key > 100) {
                cout << "Invalid query\n";
                return 0;
            }

            cout << frequency[key] << "\n";
        }
        return 0;
    }
} // namespace program66

// Program 67: Count Integer Frequencies Using map
namespace program67 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        map<int, int> frequency;

        for (int i = 0; i < n; i++) {
            frequency[nums[i]]++;
        }

        for (const auto& entry : frequency) {
            cout << entry.first << " " << entry.second << "\n";
        }
        return 0;
    }
} // namespace program67

// Program 68: First Non-Repeating Element Index
namespace program68 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        unordered_map<int, int> frequency;

        for (int i = 0; i < n; i++) {
            frequency[nums[i]]++;
        }

        int index = -1;

        for (int i = 0; i < n; i++) {
            if (frequency.at(nums[i]) == 1) {
                index = i;
                break;
            }
        }

        cout << index << "\n";
        return 0;
    }
} // namespace program68

// Program 69: Lowercase Character Frequency
namespace program69 {
    int run() {
        string text;

        if (!(cin >> text)) {
            cout << "Invalid input\n";
            return 0;
        }

        int frequency[26] = {};

        for (char ch : text) {
            if (ch < 'a' || ch > 'z') {
                cout << "Lowercase letters only\n";
                return 0;
            }
            frequency[ch - 'a']++;
        }

        for (int i = 0; i < 26; i++) {
            if (frequency[i] > 0) {
                cout << static_cast<char>('a' + i)
                     << " " << frequency[i] << "\n";
            }
        }
        return 0;
    }
} // namespace program69

// Program 70: Most Frequent Number (Smallest Tie Break)
namespace program70 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        if (nums.empty()) {
            cout << "No element\n";
            return 0;
        }

        unordered_map<int, int> frequency;

        for (int i = 0; i < n; i++) {
            frequency[nums[i]]++;
        }

        int answer = nums[0];
        int bestCount = 0;

        for (const auto& entry : frequency) {
            int value = entry.first;
            int count = entry.second;

            if (count > bestCount ||
                (count == bestCount && value < answer)) {
                answer = value;
                bestCount = count;
            }
        }

        cout << answer << " " << bestCount << "\n";
        return 0;
    }
} // namespace program70

// Program 71: Check Anagram (Lowercase Words)
namespace program71 {
    int run() {
        string first, second;

        if (!(cin >> first >> second)) {
            cout << "Invalid input\n";
            return 0;
        }

        int frequency[26] = {};

        for (char ch : first) {
            if (ch < 'a' || ch > 'z') {
                cout << "Lowercase letters only\n";
                return 0;
            }
            frequency[ch - 'a']++;
        }

        for (char ch : second) {
            if (ch < 'a' || ch > 'z') {
                cout << "Lowercase letters only\n";
                return 0;
            }
            frequency[ch - 'a']--;
        }

        bool isAnagram = (first.size() == second.size());
        for (int i = 0; i < 26; i++) {
            if (frequency[i] != 0) {
                isAnagram = false;
                break;
            }
        }

        cout << (isAnagram ? "Anagram" : "Not anagram") << "\n";
        return 0;
    }
} // namespace program71

// Program 72: Two Sum Using Hashing
namespace program72 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        int target;
        if (!(cin >> target)) {
            cout << "Invalid target\n";
            return 0;
        }

        unordered_map<long long, int> seen;

        for (int i = 0; i < n; i++) {
            long long need = static_cast<long long>(target) - nums[i];

            auto it = seen.find(need);
            if (it != seen.end()) {
                cout << it->second << " " << i << "\n";
                return 0;
            }

            if (seen.find(nums[i]) == seen.end()) {
                seen[nums[i]] = i;
            }
        }

        cout << "No pair\n";
        return 0;
    }
} // namespace program72

// Program 73: Selection Sort
namespace program73 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        for (int i = 0; i < n - 1; i++) {
            int minIndex = i;

            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[minIndex]) {
                    minIndex = j;
                }
            }

            if (minIndex != i) {
                swap(nums[i], nums[minIndex]);
            }
        }

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program73

// Program 74: Bubble Sort With Early Exit
namespace program74 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        for (int i = 0; i < n - 1; i++) {
            bool swapped = false;

            for (int j = 0; j < n - i - 1; j++) {
                if (nums[j] > nums[j + 1]) {
                    swap(nums[j], nums[j + 1]);
                    swapped = true;
                }
            }

            if (!swapped) {
                break;
            }
        }

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program74

// Program 75: Insertion Sort
namespace program75 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        for (int i = 1; i < n; i++) {
            int key = nums[i];
            int j = i - 1;

            while (j >= 0 && nums[j] > key) {
                nums[j + 1] = nums[j];
                j--;
            }

            nums[j + 1] = key;
        }

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program75

// Program 76: Counting Sort for Integers 0 to 100
namespace program76 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        int frequency[101] = {};

        for (int i = 0; i < n; i++) {
            if (nums[i] < 0 || nums[i] > 100) {
                cout << "Value out of range\n";
                return 0;
            }
            frequency[nums[i]]++;
        }

        int position = 0;
        for (int value = 0; value <= 100; value++) {
            for (int copies = 0; copies < frequency[value]; copies++) {
                nums[position] = value;
                position++;
            }
        }

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program76

// Program 77: Sort 0s, 1s and 2s by Counting
namespace program77 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            if (!(cin >> nums[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        int count[3] = {};

        for (int i = 0; i < n; i++) {
            if (nums[i] < 0 || nums[i] > 2) {
                cout << "Value out of range\n";
                return 0;
            }
            count[nums[i]]++;
        }

        int position = 0;

        for (int value = 0; value < 3; value++) {
            for (int copies = 0; copies < count[value]; copies++) {
                nums[position++] = value;
            }
        }

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program77

int main() {
    cout << "Enter program number (66-77):\n";
    int choice;
    if (!(cin >> choice)) {
        cout << "Invalid program number\n";
        return 0;
    }
    switch (choice) {
        case 66: return program66::run();
        case 67: return program67::run();
        case 68: return program68::run();
        case 69: return program69::run();
        case 70: return program70::run();
        case 71: return program71::run();
        case 72: return program72::run();
        case 73: return program73::run();
        case 74: return program74::run();
        case 75: return program75::run();
        case 76: return program76::run();
        case 77: return program77::run();
        default:
            cout << "Invalid program number\n";
            return 0;
    }
}

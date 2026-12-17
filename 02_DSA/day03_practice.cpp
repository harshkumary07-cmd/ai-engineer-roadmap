// Day 03 — C++ practice programs 51–65 (C++17)
// Reference implementations, not evidence of independent completion.
// Enter program number, then its input as shown in Day03_All_Programs.md.
// Namespaces keep helpers separate while providing a single main().

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// =============================================================
// Program 51: Swap Two Numbers Using Pointers
// =============================================================
namespace program51 {
    void swapNumbers(int* first, int* second) {
        int temp = *first;
        *first = *second;
        *second = temp;
    }

    int run() {
        int a, b;
        if (!(cin >> a >> b)) {
            cout << "Invalid input\n";
            return 0;
        }

        swapNumbers(&a, &b);
        cout << a << " " << b << "\n";
        return 0;
    }
} // namespace program51

// =============================================================
// Program 52: Traverse an Array Using a Pointer
// =============================================================
namespace program52 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100) {
            cout << "Invalid size\n";
            return 0;
        }

        int arr[100];
        for (int i = 0; i < n; i++) {
            if (!(cin >> arr[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        int* p = arr;

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << *(p + i);
        }
        cout << "\n";
        return 0;
    }
} // namespace program52

// =============================================================
// Program 53: Calculate Array Sum Using Pointers
// =============================================================
namespace program53 {
    long long calculateSum(const int* p, int n) {
        long long sum = 0;

        for (int i = 0; i < n; i++) {
            sum += *(p + i);
        }

        return sum;
    }

    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100) {
            cout << "Invalid size\n";
            return 0;
        }

        int arr[100];
        for (int i = 0; i < n; i++) {
            if (!(cin >> arr[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        long long sum = calculateSum(arr, n);
        cout << sum << "\n";
        return 0;
    }
} // namespace program53

// =============================================================
// Program 54: Vector Input and Traversal
// =============================================================
namespace program54 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program54

// =============================================================
// Program 55: Vector Insertion and Deletion
// =============================================================
namespace program55 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        int index, value;
        if (!(cin >> index >> value) || index < 0 || index > n) {
            cout << "Invalid index or value\n";
            return 0;
        }

        nums.insert(nums.begin() + index, value);
        nums.pop_back();

        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program55

// =============================================================
// Program 56: Vector Pass by Value vs Pass by Reference
// =============================================================
namespace program56 {
    void changeByValue(vector<int> nums) {
        if (!nums.empty()) {
            nums[0] = 100;
        }
    }

    void changeByReference(vector<int>& nums) {
        if (!nums.empty()) {
            nums[0] = 100;
        }
    }

    void printVector(const vector<int>& nums) {
        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
    }

    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        changeByValue(nums);
        cout << "After pass by value: ";
        printVector(nums);

        changeByReference(nums);
        cout << "After pass by reference: ";
        printVector(nums);
        return 0;
    }
} // namespace program56

// =============================================================
// Program 57: Sort a Vector Using STL
// =============================================================
namespace program57 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        sort(nums.begin(), nums.end());

        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program57

// =============================================================
// Program 58: Reverse a Vector Using STL
// =============================================================
namespace program58 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        reverse(nums.begin(), nums.end());

        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program58

// =============================================================
// Program 59: Find the Second Smallest Distinct Element
// =============================================================
namespace program59 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        if (n < 2) {
            cout << "No second smallest\n";
            return 0;
        }

        int smallest = nums[0];
        int secondSmallest = nums[0];
        bool hasSecond = false;

        for (int i = 1; i < n; i++) {
            if (nums[i] < smallest) {
                secondSmallest = smallest;
                smallest = nums[i];
                hasSecond = true;
            }
            else if (nums[i] > smallest &&
                     (!hasSecond || nums[i] < secondSmallest)) {
                secondSmallest = nums[i];
                hasSecond = true;
            }
        }

        if (hasSecond) {
            cout << secondSmallest << "\n";
        }
        else {
            cout << "No second smallest\n";
        }
        return 0;
    }
} // namespace program59

// =============================================================
// Program 60: Remove Duplicates from a Sorted Vector
// =============================================================
namespace program60 {
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) {
            return 0;
        }

        int write = 1;

        for (int read = 1; read < static_cast<int>(nums.size()); read++) {
            if (nums[read] != nums[write - 1]) {
                nums[write] = nums[read];
                write++;
            }
        }

        return write;
    }

    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        if (!is_sorted(nums.begin(), nums.end())) {
            cout << "Input must be sorted\n";
            return 0;
        }

        int k = removeDuplicates(nums);
        cout << "Unique count: " << k << "\n";

        for (int i = 0; i < k; i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program60

// =============================================================
// Program 61: Left Rotate an Array by One Position
// =============================================================
namespace program61 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        if (n > 0) {
            int first = nums[0];

            for (int i = 0; i < n - 1; i++) {
                nums[i] = nums[i + 1];
            }

            nums[n - 1] = first;
        }

        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program61

// =============================================================
// Program 62: Left Rotate an Array by K Positions
// =============================================================
namespace program62 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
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

        long long k;
        if (!(cin >> k) || k < 0) {
            cout << "Invalid rotation count\n";
            return 0;
        }

        if (n > 0) {
            int shift = static_cast<int>(k % n);

            reverse(nums.begin(), nums.begin() + shift);
            reverse(nums.begin() + shift, nums.end());
            reverse(nums.begin(), nums.end());
        }

        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << nums[i];
        }
        cout << "\n";
        return 0;
    }
} // namespace program62

// =============================================================
// Program 63: Find the Missing Number from 0 to N
// =============================================================
namespace program63 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 100000) {
            cout << "Invalid size\n";
            return 0;
        }

        long long actualSum = 0;

        for (int i = 0; i < n; i++) {
            int value;
            if (!(cin >> value) || value < 0 || value > n) {
                cout << "Value out of range or invalid input\n";
                return 0;
            }

            actualSum += value;
        }

        long long expectedSum = 1LL * n * (n + 1) / 2;
        long long missing = expectedSum - actualSum;

        cout << missing << "\n";
        return 0;
    }
} // namespace program63

// =============================================================
// Program 64: Find the Distinct Union of Two Sorted Arrays
// =============================================================
namespace program64 {
    void appendUnique(vector<int>& result, int value) {
        if (result.empty() || result.back() != value) {
            result.push_back(value);
        }
    }

    vector<int> findUnion(const vector<int>& first, const vector<int>& second) {
        int i = 0;
        int j = 0;
        int n = static_cast<int>(first.size());
        int m = static_cast<int>(second.size());

        vector<int> result;

        while (i < n && j < m) {
            if (first[i] < second[j]) {
                appendUnique(result, first[i]);
                i++;
            }
            else if (first[i] > second[j]) {
                appendUnique(result, second[j]);
                j++;
            }
            else {
                appendUnique(result, first[i]);
                i++;
                j++;
            }
        }

        while (i < n) {
            appendUnique(result, first[i]);
            i++;
        }

        while (j < m) {
            appendUnique(result, second[j]);
            j++;
        }

        return result;
    }

    int run() {
        int n, m;
        if (!(cin >> n >> m) || n < 0 || m < 0 ||
            n > 100000 || m > 100000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> first(n);
        vector<int> second(m);

        for (int i = 0; i < n; i++) {
            if (!(cin >> first[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        for (int j = 0; j < m; j++) {
            if (!(cin >> second[j])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        if (!is_sorted(first.begin(), first.end()) ||
            !is_sorted(second.begin(), second.end())) {
            cout << "Both arrays must be sorted\n";
            return 0;
        }

        vector<int> result = findUnion(first, second);

        for (int index = 0; index < static_cast<int>(result.size()); index++) {
            if (index > 0) {
                cout << " ";
            }
            cout << result[index];
        }
        cout << "\n";
        return 0;
    }
} // namespace program64

// =============================================================
// Program 65: Find the Distinct Intersection of Two Sorted Arrays
// =============================================================
namespace program65 {
    vector<int> findIntersection(const vector<int>& first,
                                 const vector<int>& second) {
        int i = 0;
        int j = 0;
        int n = static_cast<int>(first.size());
        int m = static_cast<int>(second.size());

        vector<int> result;

        while (i < n && j < m) {
            if (first[i] < second[j]) {
                i++;
            }
            else if (first[i] > second[j]) {
                j++;
            }
            else {
                if (result.empty() || result.back() != first[i]) {
                    result.push_back(first[i]);
                }

                i++;
                j++;
            }
        }

        return result;
    }

    int run() {
        int n, m;
        if (!(cin >> n >> m) || n < 0 || m < 0 ||
            n > 100000 || m > 100000) {
            cout << "Invalid size\n";
            return 0;
        }

        vector<int> first(n);
        vector<int> second(m);

        for (int i = 0; i < n; i++) {
            if (!(cin >> first[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        for (int j = 0; j < m; j++) {
            if (!(cin >> second[j])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        if (!is_sorted(first.begin(), first.end()) ||
            !is_sorted(second.begin(), second.end())) {
            cout << "Both arrays must be sorted\n";
            return 0;
        }

        vector<int> result = findIntersection(first, second);

        for (int index = 0; index < static_cast<int>(result.size()); index++) {
            if (index > 0) {
                cout << " ";
            }
            cout << result[index];
        }
        cout << "\n";
        return 0;
    }
} // namespace program65

int main() {
    cout << "Enter program number (51-65):\n";
    int choice;
    if (!(cin >> choice)) {
        cout << "Invalid program number\n";
        return 0;
    }

    switch (choice) {
        case 51: return program51::run();
        case 52: return program52::run();
        case 53: return program53::run();
        case 54: return program54::run();
        case 55: return program55::run();
        case 56: return program56::run();
        case 57: return program57::run();
        case 58: return program58::run();
        case 59: return program59::run();
        case 60: return program60::run();
        case 61: return program61::run();
        case 62: return program62::run();
        case 63: return program63::run();
        case 64: return program64::run();
        case 65: return program65::run();
        default:
            cout << "Invalid program number\n";
            return 0;
    }
}

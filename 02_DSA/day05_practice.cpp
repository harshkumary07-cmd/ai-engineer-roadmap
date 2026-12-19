// Day 05 — C++17 string reference programs 78–89
// Program number on its own line; then provide the shown inputs.
#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <limits>
#include <sstream>
using namespace std;

// Program 78: Count Characters Manually
namespace program78 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t length = 0;

        for (char ch : s) {
            (void)ch; // only the iteration count matters
            length++;
        }

        cout << length << "\n";
        return 0;
    }
} // namespace program78

// Program 79: Count Letters, Digits, Whitespace and Other Characters
namespace program79 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t letters = 0, digits = 0, spaces = 0, other = 0;

        for (unsigned char ch : s) {
            if (isalpha(ch)) {
                letters++;
            }
            else if (isdigit(ch)) {
                digits++;
            }
            else if (isspace(ch)) {
                spaces++;
            }
            else {
                other++;
            }
        }

        cout << letters << " " << digits << " "
             << spaces << " " << other << "\n";
        return 0;
    }
} // namespace program79

// Program 80: Reverse a String Manually
namespace program80 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t left = 0;
        size_t right = s.size();

        while (left < right) {
            --right;
            if (left >= right) {
                break;
            }

            char temp = s[left];
            s[left] = s[right];
            s[right] = temp;
            left++;
        }

        cout << s << "\n";
        return 0;
    }
} // namespace program80

// Program 81: Exact Palindrome String
namespace program81 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t left = 0;
        size_t right = s.size();
        bool palindrome = true;

        while (left < right) {
            --right;
            if (left >= right) {
                break;
            }
            if (s[left] != s[right]) {
                palindrome = false;
                break;
            }
            left++;
        }

        cout << (palindrome ? "Palindrome" : "Not palindrome") << "\n";
        return 0;
    }
} // namespace program81

// Program 82: Normalized Palindrome
namespace program82 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t left = 0;
        size_t right = s.size(); // exclusive boundary
        bool palindrome = true;

        while (left < right) {
            while (left < right && !isalnum(static_cast<unsigned char>(s[left]))) {
                left++;
            }
            while (left < right && !isalnum(static_cast<unsigned char>(s[right - 1]))) {
                right--;
            }

            if (left >= right) {
                break;
            }

            unsigned char a = static_cast<unsigned char>(s[left]);
            unsigned char b = static_cast<unsigned char>(s[right - 1]);

            if (tolower(a) != tolower(b)) {
                palindrome = false;
                break;
            }
            if (right - left <= 1) {
                break;
            }
            left++;
            right--;
        }

        cout << (palindrome ? "Palindrome" : "Not palindrome") << "\n";
        return 0;
    }
} // namespace program82

// Program 83: Count Words in a Sentence
namespace program83 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t words = 0;
        bool inWord = false;

        for (unsigned char ch : s) {
            if (isspace(ch)) {
                inWord = false;
            }
            else if (!inWord) {
                words++;
                inWord = true;
            }
        }

        cout << words << "\n";
        return 0;
    }
} // namespace program83

// Program 84: Find Longest Word (First Tie)
namespace program84 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t bestStart = 0;
        size_t bestLength = 0;
        size_t i = 0;

        while (i < s.size()) {
            while (i < s.size() && isspace(static_cast<unsigned char>(s[i]))) {
                i++;
            }

            size_t start = i;

            while (i < s.size() && !isspace(static_cast<unsigned char>(s[i]))) {
                i++;
            }

            size_t length = i - start;
            if (length > bestLength) {
                bestLength = length;
                bestStart = start;
            }
        }

        cout << s.substr(bestStart, bestLength) << "\n";
        return 0;
    }
} // namespace program84

// Program 85: Remove All Whitespace
namespace program85 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        string result;

        for (unsigned char ch : s) {
            if (!isspace(ch)) {
                result.push_back(static_cast<char>(ch));
            }
        }

        cout << result << "\n";
        return 0;
    }
} // namespace program85

// Program 86: First Non-Repeating Byte Index
namespace program86 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        size_t frequency[256] = {};

        for (unsigned char ch : s) {
            frequency[ch]++;
        }

        for (size_t i = 0; i < s.size(); i++) {
            unsigned char ch = static_cast<unsigned char>(s[i]);
            if (frequency[ch] == 1) {
                cout << i << "\n";
                return 0;
            }
        }

        cout << -1 << "\n";
        return 0;
    }
} // namespace program86

// Program 87: Remove Repeated Characters Preserving Order
namespace program87 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        bool seen[256] = {};
        string result;

        for (unsigned char ch : s) {
            if (!seen[ch]) {
                seen[ch] = true;
                result.push_back(static_cast<char>(ch));
            }
        }

        cout << result << "\n";
        return 0;
    }
} // namespace program87

// Program 88: Longest Common Prefix
namespace program88 {
    int run() {
        int n;
        if (!(cin >> n) || n < 0 || n > 10000) {
            cout << "Invalid size\n";
            return 0;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        vector<string> words(n);

        for (int i = 0; i < n; i++) {
            if (!getline(cin, words[i])) {
                cout << "Invalid input\n";
                return 0;
            }
        }

        if (words.empty()) {
            cout << "\n";
            return 0;
        }

        size_t length = 0;

        while (length < words[0].size()) {
            bool matches = true;

            for (int i = 1; i < n; i++) {
                if (length >= words[i].size() ||
                    words[i][length] != words[0][length]) {
                    matches = false;
                    break;
                }
            }

            if (!matches) {
                break;
            }
            length++;
        }

        cout << words[0].substr(0, length) << "\n";
        return 0;
    }
} // namespace program88

// Program 89: Reverse Word Order
namespace program89 {
    int run() {
        string s;
        if (!getline(cin, s)) {
            cout << "Invalid input\n";
            return 0;
        }

        istringstream input(s);
        vector<string> words;
        string word;

        while (input >> word) {
            words.push_back(word);
        }

        for (size_t i = words.size(); i > 0; i--) {
            if (i != words.size()) {
                cout << " ";
            }
            cout << words[i - 1];
        }

        cout << "\n";
        return 0;
    }
} // namespace program89

int main() {
    cout << "Enter program number (78-89):\n";
    int choice;
    if (!(cin >> choice)) {
        cout << "Invalid program number\n";
        return 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    switch (choice) {
        case 78: return program78::run();
        case 79: return program79::run();
        case 80: return program80::run();
        case 81: return program81::run();
        case 82: return program82::run();
        case 83: return program83::run();
        case 84: return program84::run();
        case 85: return program85::run();
        case 86: return program86::run();
        case 87: return program87::run();
        case 88: return program88::run();
        case 89: return program89::run();
        default:
            cout << "Invalid program number\n";
            return 0;
    }
}

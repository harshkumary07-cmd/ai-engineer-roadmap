# Day 05 — All C++ String Programs (78–89)

**Reference solutions. Attempt independently first.**

Input for most exercises is one complete line, including spaces and empty lines; the prefix exercise takes n on its own line followed by n lines. The runner requires the program number on its own line. ASCII/8-bit byte text; no Unicode normalization. Copy one full code block at a time and compile as C++17.

| No. | Program |
| ---: | --- |
| 78 | Count Characters Manually |
| 79 | Count Letters, Digits, Whitespace and Other Characters |
| 80 | Reverse a String Manually |
| 81 | Exact Palindrome String |
| 82 | Normalized Palindrome |
| 83 | Count Words in a Sentence |
| 84 | Find Longest Word (First Tie) |
| 85 | Remove All Whitespace |
| 86 | First Non-Repeating Byte Index |
| 87 | Remove Repeated Characters Preserving Order |
| 88 | Longest Common Prefix |
| 89 | Reverse Word Order |

---

## Program 78 — Count Characters Manually

**Approach:** Increment a counter for each character, including spaces.

**Sample input**

```text
Hello World
```

**Sample output**

```text
11
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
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
```

**Complexity:** O(n) traversal, O(1) auxiliary; s.size() itself is O(1).

**Revision point:** Counts bytes in this ASCII-compatible exercise, not Unicode grapheme clusters.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'\n'` | `'0\n'` |
| `'  \n'` | `'2\n'` |
| `'a\n'` | `'1\n'` |

---

## Program 79 — Count Letters, Digits, Whitespace and Other Characters

**Approach:** Classify each byte into exactly one category using an if/else-if chain.

**Sample input**

```text
A1 b!
```

**Sample output**

```text
2 1 1 1
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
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
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Unsigned char avoids invalid negative arguments to cctype functions.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'\n'` | `'0 0 0 0\n'` |
| `'a\t99_\n'` | `'1 2 1 1\n'` |
| `'123\n'` | `'0 3 0 0\n'` |

---

## Program 80 — Reverse a String Manually

**Approach:** Use left and right indices; swap opposite ends and move inward.

**Sample input**

```text
hello
```

**Sample output**

```text
olleh
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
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
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Use an exclusive right boundary to avoid underflow when empty.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'\n'` | `'\n'` |
| `'x\n'` | `'x\n'` |
| `'ab cd\n'` | `'dc ba\n'` |

---

## Program 81 — Exact Palindrome String

**Approach:** Compare opposite ends; any mismatch makes the answer false.

**Sample input**

```text
level
```

**Sample output**

```text
Palindrome
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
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
```

**Complexity:** O(n) worst-case time, O(1) auxiliary.

**Revision point:** This exact comparison is case-sensitive and includes spaces.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'hello\n'` | `'Not palindrome\n'` |
| `'\n'` | `'Palindrome\n'` |
| `'Aba\n'` | `'Not palindrome\n'` |

---

## Program 82 — Normalized Palindrome

**Approach:** Ignore non-alphanumeric bytes, compare lowercase letters/digits using two inward indices.

**Sample input**

```text
A man, a plan, a canal: Panama
```

**Sample output**

```text
Palindrome
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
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
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** Every index moves inward; nested skipping loops together visit O(n) bytes.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'race a car\n'` | `'Not palindrome\n'` |
| `'!!!\n'` | `'Palindrome\n'` |
| `'1aA1\n'` | `'Palindrome\n'` |
| `'a\n'` | `'Palindrome\n'` |
| `'0P\n'` | `'Not palindrome\n'` |

---

## Program 83 — Count Words in a Sentence

**Approach:** Count transitions from whitespace to a non-whitespace token.

**Sample input**

```text
  C++   is fun  
```

**Sample output**

```text
3
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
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
```

**Complexity:** O(n) time, O(1) auxiliary.

**Revision point:** The state flag prevents multiple whitespace characters from creating extra words.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'\n'` | `'0\n'` |
| `' \t  \n'` | `'0\n'` |
| `'one\n'` | `'1\n'` |
| `'a\tb\n'` | `'2\n'` |

---

## Program 84 — Find Longest Word (First Tie)

**Approach:** Scan token boundaries, keep the best start and length; use a strict improvement test.

**Sample input**

```text
I love programming
```

**Sample output**

```text
programming
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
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
```

**Complexity:** O(n) time, O(1) tracking plus O(k) returned substring.

**Revision point:** A strictly larger length retains the first word in a tie.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'  aa bb  \n'` | `'aa\n'` |
| `'\n'` | `'\n'` |
| `'  \t \n'` | `'\n'` |
| `'word\n'` | `'word\n'` |

---

## Program 85 — Remove All Whitespace

**Approach:** Append each non-whitespace byte in original order.

**Sample input**

```text
a b	 c
```

**Sample output**

```text
abc
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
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
```

**Complexity:** O(n) amortized time, O(n) result storage.

**Revision point:** Removing all spaces differs from trimming leading/trailing spaces.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'\n'` | `'\n'` |
| `'  \n'` | `'\n'` |
| `'abc\n'` | `'abc\n'` |

---

## Program 86 — First Non-Repeating Byte Index

**Approach:** Count every byte, then scan in original order for the first count of one.

**Sample input**

```text
swiss
```

**Sample output**

```text
1
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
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
```

**Complexity:** O(n+256) time, O(256) fixed counting space.

**Revision point:** Use original order, not alphabetic or hash-table iteration order. Assumes 8-bit bytes.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'aabb\n'` | `'-1\n'` |
| `'\n'` | `'-1\n'` |
| `'z\n'` | `'0\n'` |
| `'  x\n'` | `'2\n'` |

---

## Program 87 — Remove Repeated Characters Preserving Order

**Approach:** Track seen bytes with a boolean table and append the first occurrence only.

**Sample input**

```text
banana
```

**Sample output**

```text
ban
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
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
```

**Complexity:** O(n+256) amortized time, O(256) counting space plus output.

**Revision point:** Case and whitespace are meaningful here; alphabet assumes 8-bit bytes.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'aaaa\n'` | `'a\n'` |
| `'\n'` | `'\n'` |
| `'a b a\n'` | `'a b\n'` |

---

## Program 88 — Longest Common Prefix

**Approach:** Compare each column against the first string; stop at first mismatch or shorter word.

**Sample input**

```text
3
flower
flow
flight
```

**Sample output**

```text
fl
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

int main() {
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
```

**Complexity:** O(k(L+1)) upper bound on comparison phase for k strings and shortest length L; input reading O(total bytes). O(1) working variables plus output.

**Revision point:** Read n lines after consuming newline; empty strings are valid.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'3\ndog\nracecar\ncar\n'` | `'\n'` |
| `'0\n'` | `'\n'` |
| `'2\na\n\n'` | `'\n'` |
| `'1\nsolo\n'` | `'solo\n'` |

---

## Program 89 — Reverse Word Order

**Approach:** Tokenize whitespace-delimited words; print from last to first with single spaces.

**Sample input**

```text
  hello   world  
```

**Sample output**

```text
world hello
```

**Complete working code**

```cpp
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {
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
```

**Complexity:** O(n) time and O(n) token/buffer storage.

**Revision point:** Reversing word order does not reverse characters inside words.

**Additional examples**

| Input (escaped newline / tab) | Output |
| --- | --- |
| `'\n'` | `'\n'` |
| `'a\tb c\n'` | `'c b a\n'` |
| `'single\n'` | `'single\n'` |

## Independent assessment

Explain input with getline, trace a palindrome, count words with leading/trailing spaces, write first unique character independently, and compare reverse versus reverse-word order. Record test results and assistance level.

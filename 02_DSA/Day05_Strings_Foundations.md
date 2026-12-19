# Day 05 — C++ Strings: Foundations

**AI Engineer Journey | Harsh Kumar | C++17**

Prerequisites: loops, functions, arrays, pointers/reference basics, STL vector and hashing. Notes are planned learning material; attempt the practical tasks independently.

## 1. What is a string?

A string represents a sequence of characters. In C++, a C-style string is a character array with a terminating null character, while std::string is a dynamically managed string type supplied by the standard library.

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    char word[] = "Hello";
    string text = "Hello";

    cout << text.size() << "\n"; // 5
    cout << sizeof(word) << "\n"; // 6, including null terminator

    return 0;
}
```

```text
Index:       0    1    2    3    4     5
C string:   'H'  'e'  'l'  'l'  'o'  '\0'
std::string logical elements: H e l l o
```

C-style strings require a valid terminating null character; writing beyond the array or treating an unterminated array as a string is invalid. std::string owns/manages its storage, allows resizing and provides useful methods.

| C-style char array | std::string |
| --- | --- |
| Fixed extent (for a built-in array) | Logical length can change |
| Null terminator marks text end | size() tracks length |
| strlen requires a valid null-terminated string | size() is constant time |
| Manual bounds and capacity management | Dynamic managed storage, but indexing still requires valid positions |
| <cstring> functions | <string> and standard algorithms |

std::string stores char code units, not automatically Unicode user-perceived characters. This lesson uses ASCII text; lengths and indices count bytes.

## 2. Declaration and initialization

```cpp
string a;              // empty
string b = "Harsh";
string c("Python");
string d(3, '*');      // ***
string e = b;         // independent copy
```

Ordinary string literals use double quotes, characters use single quotes: "A" is a string literal, 'A' is one character.

## 3. Read and print strings

```cpp
string word;
cin >> word;  // reads one whitespace-delimited token
```

```cpp
string line;
getline(cin, line);  // reads a whole line, including spaces
cout << line;
```

When switching from formatted input (cin >> n) to getline, consume the remainder of the preceding line.

```cpp
#include <iostream>
#include <limits>
#include <string>
using namespace std;

int main() {
    int age;
    string name;

    if (!(cin >> age)) {
        return 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (getline(cin, name)) {
        cout << name << " " << age << "\n";
    }
    return 0;
}
```

Input: 20 on the first line; Harsh Kumar on the second. Output: Harsh Kumar 20.

getline(cin >> ws, line) can be convenient, but skips all leading whitespace and empty lines; do not use it when those are meaningful.

## 4. Indexing and traversal

```cpp
string s = "code";
cout << s[0];  // c
cout << s.at(2); // d (bounds checked)
s[0] = 'C';     // mutable
```

Valid character indices are 0 through size()-1. Do not use s[size()] as an ordinary character position to modify. at() throws for out-of-range positions.

```cpp
for (size_t i = 0; i < s.size(); i++) {
    cout << s[i] << " ";
}
for (char ch : s) {
    cout << ch << " ";
}
for (char& ch : s) {
    if (ch == ' ') ch = '_';
}
```

size_t is an unsigned size type. Avoid size()-1 on an empty string. In simple bounded exercises, a carefully chosen signed index or half-open range can simplify loop bounds.

## 5. Useful string operations

| Operation | Example | Cost / note |
| --- | --- | --- |
| size, length | s.size() | O(1) |
| empty | s.empty() | O(1) |
| Index access | s[i] | O(1) for valid index |
| Append character | s.push_back('x') | Amortized O(1), growth may reallocate |
| Remove last character | s.pop_back() | O(1), nonempty required |
| Concatenation | a + b | O(a.size()+b.size()) for resulting copy |
| Substring | s.substr(1,3) | O(k) copied characters |
| Find | s.find("ab") | Returns position or string::npos; cost depends on search implementation/pattern |
| Insert | s.insert(1,"abc") | May shift/reallocate, linear in affected length and inserted data |
| Erase | s.erase(1,2) | May shift suffix |
| Compare | a == b, a < b | Up to linear comparisons |
| Clear | s.clear() | Removes logical characters |

substr(pos,count) uses a start position and a length, not an ending index. If pos exceeds size, it throws; a long count is clipped to the remaining length.

```cpp
string s = "programming";
cout << s.substr(0, 7);  // program
size_t pos = s.find("gram");
if (pos != string::npos) {
    cout << pos;  // 3
}
```

## 6. Lexicographical comparison

Lexicographical order compares characters from the start until one differs; if all shared-prefix characters match, the shorter string comes first.

"apple" < "banana", "app" < "apple". Ordinarily case-sensitive; do not assume locale-aware dictionary sorting or Unicode collation.

## 7. Character classification and conversion

Use <cctype>. Pass an unsigned char value (or EOF) to its character functions to avoid undefined behavior for negative signed char values.

```cpp
#include <cctype>
#include <iostream>
using namespace std;

int main() {
    char ch = 'A';
    unsigned char byte = static_cast<unsigned char>(ch);

    cout << static_cast<char>(tolower(byte)) << "\n"; // a
    cout << (isdigit(byte) ? "Digit" : "Not digit") << "\n";
    return 0;
}
```

| Function | Checks / converts |
| --- | --- |
| isalpha | Alphabetic character |
| isdigit | Decimal digit |
| isalnum | Alphanumeric |
| isspace | Whitespace |
| tolower | Lowercase equivalent if available |
| toupper | Uppercase equivalent if available |

Checks return zero or nonzero, not necessarily exactly 1. This package assumes ordinary ASCII input and the default C locale.

## 8. Passing strings to functions

```cpp
void byValue(string s) {
    s += "!";
}
void byReference(string& s) {
    s += "!";
}
size_t readLength(const string& s) {
    return s.size();
}
```

By value copies an ordinary lvalue string (time/storage proportional to its length); a reference accesses original data. const reference avoids unnecessary copying and prevents modification through the parameter.

## 9. STL helpers

```cpp
#include <algorithm>
#include <string>
using namespace std;

// Inside main or a function:
string s = "dcba";
sort(s.begin(), s.end());    // abcd
reverse(s.begin(), s.end()); // dcba
```

sort uses O(n log n) comparisons; reverse uses O(n) swaps and constant auxiliary working variables. Learn manual logic first. Sorting changes input order and may destroy positional information.

## 10. Common mistakes and viva

- Using cin >> for full sentences and losing text after the first space.
- Mixing cin >> and getline without handling the remaining newline.
- Treating substr second argument as an end index.
- Accessing empty strings with size()-1.
- Comparing find result with -1 instead of string::npos.
- Repeatedly creating large temporary substrings; include copying in complexity.
- Assuming a byte is always a whole Unicode character.

Revision: Explain C array vs string, input modes, reference passing, lexicographic order, and valid indices. Practice programs 78–89 in Day05_All_Programs.md.

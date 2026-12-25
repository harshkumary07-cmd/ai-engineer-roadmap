# Day 11 — All Reference Programs (120–125)

Every program is a standalone C++17 example. Inputs are rectangular nonempty matrices with rows and columns in 1..1000 and int entries, except program 122 requires a square matrix. Index outputs are zero-based. Always attempt independently first. Combined runner expects the program number before the sample input.

## Program 120 — Row and column sums

**Problem:** Read a rectangular matrix; print all row sums, then all column sums.

**Sample input:**
```text
2 3
1 2 3
4 5 6
```

**Expected output:**
```text
6 15
5 7 9
```

**Think first:** Write nested loops. Which index stays fixed for each sum?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Read a nonempty rectangular matrix. Dimensions <= 1000; int values.
bool readMatrix(vector<vector<int>>& a) {
    int rows, cols;
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 ||
        rows > 1000 || cols > 1000) return false;
    a.assign(rows, vector<int>(cols));
    for (auto& row : a)
        for (int& x : row)
            if (!(cin >> x)) return false;
    return true;
}

void solve(const vector<vector<int>>& a) {
    int rows = static_cast<int>(a.size());
    int cols = static_cast<int>(a[0].size());
    for (int i = 0; i < rows; ++i) {
        long long total = 0;
        for (int j = 0; j < cols; ++j) total += a[i][j];
        if (i > 0) cout << ' ';
        cout << total;
    }
    cout << '\n';
    for (int j = 0; j < cols; ++j) {
        long long total = 0;
        for (int i = 0; i < rows; ++i) total += a[i][j];
        if (j > 0) cout << ' ';
        cout << total;
    }
    cout << '\n';
}

int main() {
    vector<vector<int>> a;
    if (!readMatrix(a)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a);
    return 0;
}
```

**Complexity:** O(r*c) time, O(1) auxiliary space. All examples store O(r*c) input elements.

## Program 121 — Transpose a rectangular matrix

**Problem:** Print the transpose, mapping output[j][i] = input[i][j]. For a rectangular matrix the dimensions swap.

**Sample input:**
```text
2 3
1 2 3
4 5 6
```

**Expected output:**
```text
1 4
2 5
3 6
```

**Think first:** For printing, can you traverse columns first instead of allocating a second matrix?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Read a nonempty rectangular matrix. Dimensions <= 1000; int values.
bool readMatrix(vector<vector<int>>& a) {
    int rows, cols;
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 ||
        rows > 1000 || cols > 1000) return false;
    a.assign(rows, vector<int>(cols));
    for (auto& row : a)
        for (int& x : row)
            if (!(cin >> x)) return false;
    return true;
}

void solve(const vector<vector<int>>& a) {
    int rows = static_cast<int>(a.size());
    int cols = static_cast<int>(a[0].size());
    for (int j = 0; j < cols; ++j) {
        for (int i = 0; i < rows; ++i) {
            if (i > 0) cout << ' ';
            cout << a[i][j];
        }
        cout << '\n';
    }
}

int main() {
    vector<vector<int>> a;
    if (!readMatrix(a)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a);
    return 0;
}
```

**Complexity:** O(r*c) time, O(1) auxiliary space for printing; storing the transpose costs O(r*c). All examples store O(r*c) input elements.

## Program 122 — Diagonal sum without double counting

**Problem:** For a square matrix, add primary and secondary diagonals. Count a shared center only once. Reject nonsquare input.

**Sample input:**
```text
3 3
1 2 3
4 5 6
7 8 9
```

**Expected output:**
```text
25
```

**Think first:** When does i equal n-1-i?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Read a nonempty rectangular matrix. Dimensions <= 1000; int values.
bool readMatrix(vector<vector<int>>& a) {
    int rows, cols;
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 ||
        rows > 1000 || cols > 1000) return false;
    a.assign(rows, vector<int>(cols));
    for (auto& row : a)
        for (int& x : row)
            if (!(cin >> x)) return false;
    return true;
}

void solve(const vector<vector<int>>& a) {
    int n = static_cast<int>(a.size());
    if (static_cast<int>(a[0].size()) != n) {
        cout << "Invalid input\n";
        return;
    }
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i][i];
        if (i != n - 1 - i) sum += a[i][n - 1 - i];
    }
    cout << sum << '\n';
}

int main() {
    vector<vector<int>> a;
    if (!readMatrix(a)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a);
    return 0;
}
```

**Complexity:** O(n) computation, O(1) auxiliary space; reading the matrix takes O(n^2). All examples store O(r*c) input elements.

## Program 123 — Linear search in an arbitrary matrix

**Problem:** Read a rectangular matrix, then target. Print the first matching row and column indices in row-major order, or -1 -1.

**Sample input:**
```text
2 3
9 2 7
3 2 8
2
```

**Expected output:**
```text
0 1
```

**Think first:** Can you conclude that a target is absent before checking every element, without an ordering guarantee?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Read a nonempty rectangular matrix. Dimensions <= 1000; int values.
bool readMatrix(vector<vector<int>>& a) {
    int rows, cols;
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 ||
        rows > 1000 || cols > 1000) return false;
    a.assign(rows, vector<int>(cols));
    for (auto& row : a)
        for (int& x : row)
            if (!(cin >> x)) return false;
    return true;
}

void solve(const vector<vector<int>>& a) {
    int target;
    if (!(cin >> target)) { cout << "Invalid input\n"; return; }
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        for (int j = 0; j < static_cast<int>(a[0].size()); ++j) {
            if (a[i][j] == target) {
                cout << i << ' ' << j << '\n';
                return;
            }
        }
    }
    cout << "-1 -1\n";
}

int main() {
    vector<vector<int>> a;
    if (!readMatrix(a)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a);
    return 0;
}
```

**Complexity:** O(r*c) worst-case time, O(1) auxiliary space. All examples store O(r*c) input elements.

## Program 124 — Binary search in a globally sorted matrix

**Problem:** Read matrix and target. Matrix entries must be nondecreasing in row-major order. Print one matching row and column or -1 -1. This reference validates sortedness before searching.

**Sample input:**
```text
3 4
1 3 5 7
10 11 16 20
23 30 34 60
16
```

**Expected output:**
```text
1 2
```

**Think first:** If the flattened index is k, which quotient and remainder recover its row and column?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Read a nonempty rectangular matrix. Dimensions <= 1000; int values.
bool readMatrix(vector<vector<int>>& a) {
    int rows, cols;
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 ||
        rows > 1000 || cols > 1000) return false;
    a.assign(rows, vector<int>(cols));
    for (auto& row : a)
        for (int& x : row)
            if (!(cin >> x)) return false;
    return true;
}

bool globallySorted(const vector<vector<int>>& a) {
    int cols = static_cast<int>(a[0].size());
    int total = static_cast<int>(a.size()) * cols;
    for (int k = 1; k < total; ++k)
        if (a[(k - 1) / cols][(k - 1) % cols] > a[k / cols][k % cols])
            return false;
    return true;
}

void solve(const vector<vector<int>>& a) {
    int target;
    if (!(cin >> target) || !globallySorted(a)) {
        cout << "Invalid input\n"; return;
    }
    int cols = static_cast<int>(a[0].size());
    int low = 0, high = static_cast<int>(a.size()) * cols - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int row = mid / cols, col = mid % cols;
        if (a[row][col] == target) {
            cout << row << ' ' << col << '\n'; return;
        }
        if (a[row][col] < target) low = mid + 1;
        else high = mid - 1;
    }
    cout << "-1 -1\n";
}

int main() {
    vector<vector<int>> a;
    if (!readMatrix(a)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a);
    return 0;
}
```

**Complexity:** Search O(log(r*c)), O(1) auxiliary space; input and validation O(r*c). All examples store O(r*c) input elements.

## Program 125 — Staircase search in a row-and-column sorted matrix

**Problem:** Read matrix and target. Every row and every column must be nondecreasing, but adjacent rows may overlap. Print any matching indices or -1 -1. This reference validates the ordering.

**Sample input:**
```text
3 3
1 4 7
2 5 8
3 6 9
6
```

**Expected output:**
```text
2 1
```

**Think first:** Start at the top-right. If the value is greater than target, which entire column can you eliminate?

**Full working code:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Read a nonempty rectangular matrix. Dimensions <= 1000; int values.
bool readMatrix(vector<vector<int>>& a) {
    int rows, cols;
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 ||
        rows > 1000 || cols > 1000) return false;
    a.assign(rows, vector<int>(cols));
    for (auto& row : a)
        for (int& x : row)
            if (!(cin >> x)) return false;
    return true;
}

bool rowsColsSorted(const vector<vector<int>>& a) {
    int rows = static_cast<int>(a.size()), cols = static_cast<int>(a[0].size());
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j) {
            if (i > 0 && a[i][j] < a[i - 1][j]) return false;
            if (j > 0 && a[i][j] < a[i][j - 1]) return false;
        }
    return true;
}

void solve(const vector<vector<int>>& a) {
    int target;
    if (!(cin >> target) || !rowsColsSorted(a)) {
        cout << "Invalid input\n"; return;
    }
    int row = 0, col = static_cast<int>(a[0].size()) - 1;
    while (row < static_cast<int>(a.size()) && col >= 0) {
        if (a[row][col] == target) {
            cout << row << ' ' << col << '\n'; return;
        }
        if (a[row][col] > target) --col;
        else ++row;
    }
    cout << "-1 -1\n";
}

int main() {
    vector<vector<int>> a;
    if (!readMatrix(a)) {
        cout << "Invalid input\n";
        return 0;
    }
    solve(a);
    return 0;
}
```

**Complexity:** Search O(r+c), O(1) auxiliary space; input and validation O(r*c). All examples store O(r*c) input elements.

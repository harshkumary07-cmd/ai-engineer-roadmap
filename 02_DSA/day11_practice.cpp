// Day 11: read program ID, dimensions, matrix, and target for 123–125.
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

// Program 120: Row and column sums
namespace program120 {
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
}

// Program 121: Transpose a rectangular matrix
namespace program121 {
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
}

// Program 122: Diagonal sum without double counting
namespace program122 {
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
}

// Program 123: Linear search in an arbitrary matrix
namespace program123 {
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
}

// Program 124: Binary search in a globally sorted matrix
namespace program124 {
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
}

// Program 125: Staircase search in a row-and-column sorted matrix
namespace program125 {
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
}

int main() {
    int id;
    if (!(cin >> id)) return 0;
    if (id < 120 || id > 125) {
        cout << "Invalid program ID\n"; return 0;
    }
    vector<vector<int>> a;
    if (!readMatrix(a)) { cout << "Invalid input\n"; return 0; }
    switch (id) {
        case 120: program120::solve(a); break;
        case 121: program121::solve(a); break;
        case 122: program122::solve(a); break;
        case 123: program123::solve(a); break;
        case 124: program124::solve(a); break;
        case 125: program125::solve(a); break;
    }
    return 0;
}

# Day 11 — 2D Arrays and Matrix Search

## 1. Definition and prerequisites

A two-dimensional array stores elements in rows and columns. A matrix with r rows and c columns contains r*c elements. In C++, indexing starts at zero: valid row indices 0..r-1 and column indices 0..c-1.

Prerequisites: arrays, nested loops, vectors, pass by reference, and binary search. Before this lesson, write a one-dimensional array search independently.

```text
          col 0  col 1  col 2
row 0       1      2      3
row 1       4      5      6
```

Here a[1][2] = 6, not a[2][1]. Shape is 2 x 3.

## 2. C++ memory and declaration

```cpp
int a[2][3] = {{1, 2, 3}, {4, 5, 6}};
```

A built-in 2D array of this form stores its rows contiguously in row-major order. Standard C++ requires constant-expression dimensions for such a local array. For runtime sizes, use vectors:

```cpp
#include <vector>
using namespace std;
int rows = 2, cols = 3;
vector<vector<int>> a(rows, vector<int>(cols, 0));
```

Each inner vector stores a contiguous row, but distinct rows need not occupy adjacent memory. The example constructs a rectangle; a vector of vectors can also contain rows of unequal lengths. Today's programs require rectangular, nonempty matrices.

## 3. Input and traversal (index-based)

```cpp
for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
        cin >> a[i][j];
    }
}
```

The outer loop chooses one row. The inner loop visits every column of that row. For each of r rows we perform c visits: O(r*c). Swapping loops traverses by columns. Built-in row-major arrays generally have better locality with row-first traversal.

### Common mistakes

- Swapping rows and columns in the loop boundaries.
- Using <= rows instead of < rows.
- Accessing a[0] when the outer vector is empty.
- Assuming every matrix is square.
- Using int for a sum that might exceed 32 bits.
- Copying the matrix into a function instead of using const reference when only reading.

## 4. Row sums and column sums

For matrix [[1,2,3],[4,5,6]], row sums are [6,15], column sums [5,7,9].

To sum a row, reset sum at the start of each outer iteration and keep row fixed. For columns, keep column fixed. Program 120 prints both. Its search-independent work is O(r*c) and it uses O(1) auxiliary memory besides input and printed output.

## 5. Transpose

The transpose exchanges rows and columns. If B = transpose(A), B[j][i] = A[i][j].

```text
A (2x3)          transpose(A) (3x2)
1 2 3            1 4
4 5 6            2 5
                 3 6
```

For a rectangular matrix, create a c x r output if you need to store it. For printing only, traverse columns first (program 121). An in-place swap across the diagonal is appropriate for a square matrix, not a straightforward general rectangular implementation.

## 6. Diagonal sum

In an n x n matrix, primary diagonal indices satisfy i == j; secondary diagonal indices satisfy i+j == n-1.

```text
1 . 3
. 5 .
7 . 9
```

The total is 1+5+9+3+7 = 25. Odd dimensions share a center and require avoiding duplicate counting. Even dimensions do not. Program 122 visits n diagonal pairs in O(n) time after reading the input.

## 7. Choose search based on the guarantee

| Matrix guarantee | Search | Time after input | Auxiliary space |
|---|---|---|---|
| No ordering | Nested loop | O(r*c) | O(1) |
| Globally sorted in row-major order | Binary search on virtual index | O(log(r*c)) | O(1) |
| Rows and columns both nondecreasing | Staircase from top-right | O(r+c) | O(1) |
| Only each row sorted | Binary search each row | O(r*log(c+1)) | O(1) |

Do NOT apply flattened binary search merely because each row is sorted. Do NOT apply staircase when columns are not sorted. Programs 124–125 validate the relevant ordering, adding O(r*c) work; in interview problems with a guaranteed ordering, skip that validation.

## 8. Virtual flattening (globally sorted)

```text
1  3  5  7       index 0 1 2 3
10 11 16 20            4 5 6 7
23 30 34 60            8 9 10 11
```

Mapping: row = k / cols; col = k % cols. Reverse mapping: k = row*cols + col. No new vector needed.

Search target 16, total=12:

| low | high | mid | (row,col) | value | action |
|---:|---:|---:|---|---:|---|
| 0 | 11 | 5 | (1,1) | 11 | low=6 |
| 6 | 11 | 8 | (2,0) | 23 | high=7 |
| 6 | 7 | 6 | (1,2) | 16 | found |

Reason: if value < target, all earlier virtual elements are <= value, so they cannot match. If value > target, all later elements cannot match. Duplicates may exist; this algorithm returns any matching index, not necessarily the first.

## 9. Staircase search

Consider the following row-and-column sorted matrix. Flattening gives [1,4,7,2,5,8,3,6,9], which is not sorted.

```text
1 4 7 <- start
2 5 8
3 6 9
```

Target 6:
- (0,2)=7: greater than target. Eliminate column 2 among remaining rows.
- (0,1)=4: smaller. Eliminate row 0 among remaining columns.
- (1,1)=5: smaller. Eliminate row 1.
- (2,1)=6: found.

At top-right of the remaining rectangle, if current > target then every value below it in this column is at least current; move left. If current < target then every value to its left in this row is at most current; move down. At most r+c-1 inspections for a nonempty rectangle. This is not binary search.

```mermaid
flowchart TD
    A[Start top-right] --> B{Inside bounds?}
    B -- No --> C[Not found]
    B -- Yes --> D{Compare with target}
    D -- Equal --> E[Return position]
    D -- Greater --> F[Move left]
    D -- Smaller --> G[Move down]
    F --> B
    G --> B
```

## 10. Practical and revision

1. Write programs 120–123 independently.
2. Dry-run 124–125 before attempting them; give a proof of elimination.
3. Test a 1x1, 1xN, Nx1, duplicates, negatives, target absent, and invalid dimensions.
4. Re-solve lower bound on a one-dimensional array and explain global ordering.
5. If daily scheduled LeetCode pair is unavailable, use #1572 Matrix Diagonal Sum and #74 Search a 2D Matrix. #240 is an optional later extension, not a third daily requirement.

**Interview recall:** Is input ordered? If yes, how? Determine which region can be safely eliminated. Complexity follows from number of cells inspected.

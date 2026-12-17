# Day 03 — Time and Space Complexity
**AI Engineer Journey | Harsh Kumar | C++17 / Striver A2Z foundations**

> Study order: understand the examples, predict the loop counts, then solve the independent exercises without looking at the answers. These are prepared notes, not evidence of completed learning.

## 1. Learning objectives

- Understand efficiency in terms of input size rather than seconds.
- Calculate time and auxiliary space for actual C++ code.
- Distinguish best, average and worst cases and Big O, Omega and Theta.
- Compare brute-force, better and optimal approaches using constraints.

## 2. Algorithm and efficiency

An algorithm is a finite, well-defined sequence of steps used to solve a problem. A program is an implementation of an algorithm in a programming language.

An efficient algorithm accomplishes the required task correctly while using reasonable time and memory. Correctness comes first; an incorrect fast algorithm is useless.

```mermaid
flowchart LR
 A[Problem and constraints] --> B[Manual examples]
 B --> C[Design algorithm]
 C --> D[Implement]
 D --> E[Test correctness]
 E --> F[Analyze time and space]
 F --> G[Improve if needed]
```

## 3. Time complexity

**Definition:** Time complexity describes how the amount of computational work grows as input size grows.

Input size is usually denoted by n. For an array, n is the number of elements; for a matrix, use rows r and columns c; for an integer, digit algorithms depend on its number of digits d.

We count important operations, not exact elapsed seconds. Different processors, compilers and data distributions affect runtime, but growth analysis lets us compare algorithms.

### Example — Sum of an array

```cpp
long long sum = 0;
for(int i = 0; i < n; i++){
    sum += arr[i];
}
```

The addition executes n times. Initialization runs once, condition is checked n+1 times, and index updates n times. These operations together grow linearly, so time is Theta(n).

| n | Additions |
|---:|---:|
| 5 | 5 |
| 100 | 100 |
| 1000 | 1000 |

## 4. Best, average and worst cases

These describe different possible inputs of equal size.

Consider linear search:

```cpp
int linearSearch(const int arr[], int n, int target){
    for(int i = 0; i < n; i++){
        if(arr[i] == target){
            return i;
        }
    }
    return -1;
}
```

| Case | Example | Comparisons | Tight growth |
|---|---|---:|---|
| Best | Target first | 1 | Theta(1) |
| Average | Uniformly random successful position | (n+1)/2 | Theta(n) |
| Worst | Target last or absent | n | Theta(n) |

Average-case analysis requires a probability model. Without one, do not claim an exact average.

## 5. Asymptotic notation

| Notation | Meaning | Informal interpretation |
|---|---|---|
| O(g(n)) — Big O | Asymptotic upper bound | Growth is at most a constant multiple of g(n) eventually |
| Omega(g(n)) | Asymptotic lower bound | Growth is at least a constant multiple of g(n) eventually |
| Theta(g(n)) | Tight asymptotic bound | Both upper and lower bounds hold |

For f(n) = 3n + 7, f(n) is O(n), Omega(n) and Theta(n). It is also O(n²), but that upper bound is less informative. In interviews give the tightest useful bound.

**Important:** Big O does not mean worst case by definition. You can describe a best-case upper bound, a worst-case upper bound or an average-case upper bound. When interviewers ask for time complexity, usually discuss the worst case unless specified otherwise.

### Simplification rules

1. Drop constant multipliers: O(5n) becomes O(n).
2. Drop lower-order terms: O(n² + 4n + 10) becomes O(n²).
3. Add consecutive work: O(n + m).
4. Multiply nested independent work: O(n × m).
5. Keep different input variables unless the problem relates them.

## 6. Common growth rates

| Complexity | Pattern | Example |
|---|---|---|
| O(1) | Fixed work | Array index access |
| O(log n) | Repeatedly halve/double | Binary search |
| O(n) | Visit each item once | Array traversal |
| O(n log n) | Logarithmic levels, linear work per level | Merge sort |
| O(n²) | All ordered pairs | Two full nested loops |
| O(n³) | Three full nested loops | Basic three-dimensional combinations |
| O(2^n) | Two branches per level | Visit every state in a binary subset decision tree, ignoring output construction |
| O(n!) | Factorial growth | Number of possible permutations (printing each of length n takes O(n × n!)) |

Approximate relative work (not milliseconds):

| n | log2 n | n | n log2 n | n² | 2^n |
|---:|---:|---:|---:|---:|---:|
| 10 | 3.32 | 10 | 33 | 100 | 1024 |
| 20 | 4.32 | 20 | 86 | 400 | 1,048,576 |
| 100 | 6.64 | 100 | 664 | 10,000 | about 1.27 × 10^30 |

## 7. Calculate complexity from code

### 7.1 Constant work

```cpp
int first = arr[0]; // n must be positive
int result = first + 5;
```

Time O(1), auxiliary space O(1).

### 7.2 Single loop with constant increment

```cpp
for(int i = 0; i < n; i += 2){
    cout << arr[i] << " ";
}
```

About n/2 iterations, therefore O(n). Output cost is usually counted per printed fixed-size integer for introductory analysis.

### 7.3 Consecutive loops

```cpp
for(int i = 0; i < n; i++){
    cout << a[i] << " ";
}
for(int j = 0; j < m; j++){
    cout << b[j] << " ";
}
```

O(n + m), not O(n × m).

### 7.4 Independent nested loops

```cpp
for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
        cout << i << "," << j << "\n";
    }
}
```

The body runs n × m times. O(nm), or O(n²) if m = n.

### 7.5 Dependent nested loops

```cpp
for(int i = 0; i < n; i++){
    for(int j = 0; j <= i; j++){
        cout << "*";
    }
}
```

Total = 1 + 2 + ... + n = n(n+1)/2. Time Theta(n²). This is the exact reason triangle patterns are quadratic.

### 7.6 Logarithmic loop

```cpp
while(n > 1){
    n = n / 2;
}
```

For n = 16: 16 → 8 → 4 → 2 → 1. Four iterations. Each iteration halves the problem; time Theta(log n) for n > 1.

### 7.7 Linear-logarithmic work

```cpp
for(int i = 0; i < n; i++){
    int x = n;
    while(x > 1){
        x /= 2;
    }
}
```

Outer n iterations, inner about log2 n for each. O(n log n).

### 7.8 Multiple pointers and nested loops

```cpp
int left = 0;
int right = n - 1;
while(left < right){
    swap(arr[left], arr[right]);
    left++;
    right--;
}
```

At most n/2 swaps. O(n) time; O(1) auxiliary space. Even two indices do not automatically mean quadratic complexity.

A genuine nested-loop example with a shared monotonic index:

```cpp
int j = 0;
for (int i = 0; i < n; i++) {
    while (j < n && j <= i) {
        j++;
    }
}
```

The outer loop runs n times, but j never resets. The inner body runs only n times
across the entire program, so total work is Theta(n), not Theta(n²).

### 7.9 Digit operations

```cpp
int count = 0;
do{
    n /= 10;
    count++;
}while(n != 0);
```

d iterations for d decimal digits (one for zero); O(d). For positive n, d = floor(log10 n) + 1. With a fixed-width machine integer, the number of digits is bounded; we use the digit-count model to express algorithmic growth.

### 7.10 Prime testing (review)

The condition i <= n/i safely expresses i² <= n for positive integers. At most about sqrt(n) candidates are tested: O(sqrt(n)) worst time.

## 8. Space complexity

**Definition:** Space complexity describes how memory required by an algorithm grows with input size. **Auxiliary space** counts extra working storage, usually excluding input storage and, when clearly stated, required output storage.

| Scenario | Input storage | Auxiliary space |
|---|---|---|
| Sum array using one accumulator | O(n) | O(1) |
| Reverse array in-place | O(n) | O(1) |
| Create temporary array of n elements | O(n) | O(n) |
| Copy a vector passed by value | O(n) | O(n) |
| Read vector through const reference | O(n) | O(1) for passing |
| Recursive factorial with n frames | O(1) scalar input | O(n) stack |
| Iterative factorial | O(1) | O(1) |

A fixed-capacity int arr[100] occupies a fixed number of bytes. When discussing the scalable general algorithm, distinguish capacity from logical input size. Do not double-count required output, and state whether it is excluded.

## 9. Brute force, better and optimal

These are relative descriptions, not guaranteed categories for every problem.

Example: remove duplicates from sorted array [1,1,2,2,3].

- Extra vector: append each new distinct value. O(n) time; O(n) additional storage (if used as a temporary).
- Two-pointer write technique: maintain the distinct prefix in original storage. O(n) time and O(1) auxiliary space.
- Both read the input; the second meets an in-place requirement.

For finding a missing number among distinct values 0..n:
- Search every candidate using linear search: O(n²).
- Mark seen values: O(n) time, O(n) extra space.
- Arithmetic sum difference: O(n) time, O(1) space with safe integer range.

## 10. Input constraints and approach choice

The following is a rough intuition for ordinary coding assessments, not a universal operations-per-second guarantee.

| Input size | Usually worth considering |
|---|---|
| n around 10 | Permutations may be feasible depending on work |
| n around 20 | Subsets may be feasible |
| n around 1,000 | Quadratic may be acceptable |
| n around 100,000 | Prefer O(n log n) or O(n) |
| n around 1,000,000 | Often prefer O(n) or faster |

Check actual time limits, memory limits and per-operation cost. A mathematically optimal algorithm is one with a proven bound appropriate to the problem and assumptions; otherwise say "best approach studied".

## 11. Common mistakes

- Treating actual seconds as Big O.
- Calling every nested loop O(n²).
- Forgetting recursive call stack or vector copies.
- Saying O(2n) is different from O(n).
- Ignoring the cost of sorting before an algorithm.
- Mistaking O(1) for exactly one operation.
- Forgetting output storage or mutation constraints.

## 12. Independent practice

Predict the tight worst-case growth without running code.
1. for i = 0 to n-1, perform fixed work.
2. for i = 1; i < n; i *= 2 (assume no overflow).
3. Two consecutive loops of lengths n and m.
4. Nested loops with j from 0 to i, i from 0 to n-1.
5. A function receives vector<int> v by value and scans it.
6. A loop that divides a positive integer by 10 until zero.
7. Sort n elements then perform one linear scan.
8. A while loop whose two pointers each move inward once per iteration.

<details>
<summary>Answer key — open only after attempting</summary>

1. Theta(n), 2. Theta(log n), 3. Theta(n+m), 4. Theta(n²), 5. Theta(n) time and Theta(n) extra copy, 6. Theta(d), 7. O(n log n) time for std::sort plus scan, 8. O(n) assuming pointers traverse at most n positions.

</details>

## 13. Interview rapid revision

| Question | Answer |
|---|---|
| Why Big O? | Compare asymptotic growth independent of machine constants |
| Is Big O always worst case? | No; specify the case separately |
| Why O(log n)? | Each step reduces problem size by a constant factor |
| Why in-place? | Limit extra working memory by reusing input storage |
| Does a vector copy cost O(1)? | No, copying n integers takes O(n) time and space |
| Can output affect complexity? | Yes; producing k answers takes at least O(k) work |

Revision: Day 04 ___ | Day 07 ___ | Day 14 ___ | Day 30 ___

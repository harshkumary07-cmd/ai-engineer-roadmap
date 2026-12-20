# Day 06 — Pattern Selection and Interview Practice

## 1. Do not start with code

1. Restate the problem and identify input/output.
2. Write a small example including an edge case.
3. Give a correct brute-force approach.
4. Locate repeated work or a discard rule.
5. State the invariant of the optimized approach.
6. Implement and test.
7. Explain time and auxiliary space, including output space separately when necessary.

## 2. Pattern map

| Problem | First idea | Better idea and condition |
|---|---|---|
| Reverse array | New array | Swap endpoints |
| Pair sum | Check every pair | Sorted endpoints or hashing for unsorted |
| Remove duplicates | Temporary collection | Read/write if sorted |
| Range of exact length k | Recalculate all sums | Fixed window |
| Longest valid contiguous range | Try all subarrays | Shrink invalid range if monotonic validity |
| Shortest positive-sum range | Try all subarrays | Shrink valid range |
| Count arbitrary subarrays summing to k | Enumerate ranges | Prefix sums with frequency map; not general sliding window |

## 3. Mandatory independent problems

- 90: reverse an array with no extra vector.
- 91: sorted pair sum, including duplicates and no answer.
- 92: sorted unique prefix; return or print the count as appropriate.
- 93: move zeros while preserving order.
- 96: maximum sum of a length-k window including all-negative values.
- 98: longest ones with a budget of zero flips.

Programs 94, 95, 97, 99–101 are additional practice, not a mandatory quota. Solve two scheduled LeetCode problems only, rather than copying every reference solution.

LeetCode-aligned options if not already attempted: 283 Move Zeroes, then 643 Maximum Average Subarray I. Keep these as the next two suitable practice problems only if the current schedule has not assigned alternatives.

## 4. Dry-run worksheet

Use the following table for each exercise.

| Iteration | left/read | right/write | state (sum/frequency) | decision | answer |
|---|---|---|---|---|---|
| 0 | | | | | |
| 1 | | | | | |
| 2 | | | | | |

## 5. Prior weak-topic revision

- Fibonacci: write first n terms without copying. Consider n=0 and n=1.
- Factorial: explain base case 0! = 1 and numeric overflow.
- Palindrome: implement with ordinary indexed loops.
- Pattern printing: draw a 4-row triangle, count spaces/stars with row-dependent loops.
- Pass by value vs reference: reverse a vector and explain why the caller sees changes (or not).
- Time complexity: analyze nested triangular loop and monotonic shrinking loop.
- Pointers/STL: explain vector indexing, size, pass by reference, and difference between index and memory address.

## 6. Assessment prompts (attempt before checking the reference)

1. Why is a monotonic two-pointer loop O(n)?
2. Dry-run [0,4,0,2,0] for move zeros.
3. State the invariant for sorted pair sum and show no-answer behavior.
4. For a=[-5,-2,-8,-1], k=2, list fixed-window sums.
5. For binary a=[1,0,0,1,1], k=1, trace each shrink.
6. Give a counterexample to sliding window for minimum sum with negatives.
7. Explain why a set of all characters ever seen is not enough for longest unique substring.
8. Explain center and empty-array edge cases for reversal.

## 7. Compile and practice

The reference runner is a single C++17 translation unit. Compile in Windows CMD from your repository root, if g++ is installed:

```cmd
g++ -std=c++17 -Wall -Wextra 02_DSA/day06_practice.cpp -o day06_practice.exe
day06_practice.exe
```

Enter the program number on a separate line, then its sample input from [All Programs](Day06_All_Programs.md). Example:

```text
96
6
2 1 5 1 3 2
3
```

Output: 9. Do not commit the generated executable. Each program in the Markdown file is independently compilable. Use a separate scratch file for your own attempts.

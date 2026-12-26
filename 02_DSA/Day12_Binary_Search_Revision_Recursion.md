# Day 12 — Binary Search Revision and Recursion Foundations

## 1. Entry gate (do before progressing)

Without notes: implement exact binary search; find first and last occurrence; explain ceiling division for minimum feasible divisor; explain pass by value vs reference and trace a function call. If you cannot, use the recursion block for remediation. The solutions are reference material, not evidence of mastery.

## 2. Search pattern recap

| Question pattern | Condition | Search |
|---|---|---|
| Find exact target | Sorted array | Binary search |
| First value >= target | Sorted array | Lower bound |
| First value > target | Sorted array | Upper bound |
| Minimize feasible answer | False → true | First true |
| Maximize feasible answer | True → false | Last true |
| Globally sorted matrix | Virtual sorted index | Binary search |
| Row and column sorted matrix | Eliminate row or column | Staircase |

For array [1,2,2,2,4,7,9] and target 2, lower index = 1, upper index = 4; first=1, last=3. If boundaries coincide, the target is absent. Both can equal n. Never access a[n].

For [1,2,5,9] and threshold 6, divisor 4 produces 1+1+2+3=7 (false); divisor 5 produces 1+1+1+2=5 (true). The smallest valid divisor is 5.

## 3. What is recursion?

Recursion is a technique where a function solves a problem using calls to itself on smaller subproblems until it reaches a base case.

Two compulsory parts:
- Base case: returns without another recursive call.
- Recursive case: reduces the problem toward the base case and combines the result.

```cpp
int sumTo(int n) {
    if (n == 0) return 0;
    return n + sumTo(n - 1);
}
```

This example assumes a nonnegative small n. If n is negative it never reaches zero by subtracting one. Guard input.

```mermaid
flowchart TD
    A[Call function with n] --> B{Base case?}
    B -- Yes --> C[Return base result]
    B -- No --> D[Call function with smaller input]
    D --> E[Combine returned value]
    E --> F[Return result]
```

## 4. Call stack and unwinding

A call frame holds the information needed for a function call, such as parameters, locals and return location. Each active recursive call needs stack resources in the usual implementation. C++ does not guarantee tail call optimization.

Trace sumTo(4):

```text
sumTo(4) waits for 4 + sumTo(3)
  sumTo(3) waits for 3 + sumTo(2)
    sumTo(2) waits for 2 + sumTo(1)
      sumTo(1) waits for 1 + sumTo(0)
        sumTo(0) returns 0
      returns 1
    returns 3
  returns 6
returns 10
```

During descent the problem shrinks; during unwinding the partial results combine. There are n+1 calls, O(n+1) time and stack. The direct sum formula n*(n+1)/2 is better for this problem if computed safely.

## 5. Factorial

n! = n*(n-1)*...*1, 0!=1.

```text
5! = 5*4! = 5*4*3! = 5*4*3*2*1! = 120
```

Pass zero and one as base cases. Negative factorial is outside this integer definition. 20! = 2432902008176640000 fits signed 64-bit; 21! exceeds it. Iteration uses O(1) additional space and is often preferable.

## 6. Recursive palindrome

For a string s, compare s[left] with s[right]. If unequal, return false. If equal, move left forward and right backward. Base case left>=right returns true (empty or single-character remaining substring). For "racecar":

| left | right | comparison |
|---:|---:|---|
| 0 | 6 | r=r |
| 1 | 5 | a=a |
| 2 | 4 | c=c |
| 3 | 3 | base case |

Use const string& to avoid copying. This exact-character version differs from normalized palindrome problems that ignore punctuation and case.

## 7. Fibonacci and repeated calls (optional extension)

F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2).

```text
                 F(5)
            F(4)     F(3)
         F(3) F(2)  F(2) F(1)
       F(2) F(1) ...
```

Naive recursion repeats subproblems and takes exponential time (Theta(phi^n), phi approximately 1.618), with O(n) maximum stack depth. For n=5, trace F(3) twice. Memoization caches each result; then every distinct n is computed at most once, O(n+1) time/space. Iterative Fibonacci uses constant extra memory and is simpler here.

Don't memorize memoization as a trick: explain which repeated subproblem is removed first. 92 is the largest Fibonacci index fitting signed 64-bit (92nd value 7540113804746346429).

## 8. Recursion versus iteration

| Property | Iteration | Recursion |
|---|---|---|
| Control | loop | repeated calls |
| Termination | loop condition | base case and shrinking problem |
| Extra memory | often constant | usually call stack |
| Typical strengths | linear scans, simple counting | trees, divide-and-conquer, backtracking |

Not all recursive algorithms are inefficient; binary search can be recursive in logarithmic stack space. Avoid recursion on very deep inputs without a justified stack strategy.

## 9. Practice sequence

1. Independently re-solve programs 126–127. State search invariant and boundary cases.
2. Trace sumTo(3) and factorial(4) by hand; predict call stack depth.
3. Implement 128–130 using base case and smaller input.
4. Optional 131 only after explaining a naive Fibonacci tree. Revisit iterative Fibonacci from Day 02.
5. Test n=0, n=1, invalid negative input, empty string, repeated letters and overflow boundaries.
6. Two scheduled LeetCode problems remain the daily limit; if no scheduled pair, choose #34 (revision) and #509 (Fibonacci).

**Interview rule:** identify input contract, prove termination, compute time and stack complexity, and choose the simpler correct technique.

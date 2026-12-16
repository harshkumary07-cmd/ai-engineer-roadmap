# Day 02 — Control flow and loops

## Control flow
Order in which statements execute: sequence, selection, iteration and jumps.

| Construct | Purpose | Syntax |
|---|---|---|
| if | Conditional execution | `if (condition) { ... }` |
| if-else | Two alternatives | `if (condition) { ... } else { ... }` |
| else-if | First matching branch | `if (a) {...} else if (b) {...} else {...}` |
| switch | Integral or enum selection | `switch(x) { case 1: ...; break; default: ...; }` |
| ternary | Conditional expression | `condition ? value1 : value2` |

Independent if statements may all execute; an else-if chain selects only the first true branch. Switch case labels must be unique constant expressions; missing break can cause fall-through. Avoid assignment instead of comparison, stray semicolons and chained comparisons.

## Loops
A loop repeatedly executes a block while its controlling condition permits it. An iteration is one execution of the body.

```cpp
for(int i=0; i<n; i++) { /* body */ }
while(n!=0) { n/=10; }
do { n/=10; } while(n!=0);
```
For and while are entry-controlled; do-while is exit-controlled and executes at least once. Initialization, condition, body and update are the key components. `break` exits the nearest loop or switch; `continue` skips to the next iteration; `return` exits the function.

Range-based loop: `for(int x : arr)` copies each element; `for(int &x : arr)` can modify it; `for(const int &x : arr)` reads without copying the element. For built-in arrays this visits the entire physical array.

## Core numerical logic
| Task | Logic | Complexity |
|---|---|---|
| Sum | `sum += i` starting at zero | O(n) |
| Factorial | `fact *= i` starting at one | O(n) |
| Count digits | `n /= 10`, increment counter; zero has one digit | O(d) |
| Sum digits | `sum += n % 10; n /= 10;` | O(d) |
| Reverse | `rev = rev*10 + n%10; n/=10;` | O(d) |
| Palindrome | Compare original nonnegative integer with reverse | O(d) |
| Prime | Test divisors 2 through square root; reject n<=1 | O(sqrt(n)) |
| Fibonacci | `next=a+b; a=b; b=next;` starting 0,1 | O(n) |

All above use O(1) auxiliary space. Factorial is limited to 0–20; Fibonacci reference to 1–92 terms for signed 64-bit arithmetic. `i<=n/i` avoids multiplication overflow in prime testing.

## Patterns
Outer loop controls rows; inner loop controls columns. Print newline after inner loop. For one-based row i: rectangle has c stars, increasing triangle i stars, decreasing triangle n-i+1 stars. Triangle total n(n+1)/2; O(n²) time and O(1) auxiliary space.

## Revision questions
Why does factorial start at one? Why save the original number for palindrome? Why calculate Fibonacci next before updating a and b? Why does do-while handle zero digit count? Why must insertion-style shifting avoid overwriting values?

See `Day02_All_Programs.md`, programs 01–24, for practical reference.

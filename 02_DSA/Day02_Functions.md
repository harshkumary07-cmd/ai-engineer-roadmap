# Day 02 — Functions

A function is a named reusable block of code performing a specific task. Benefits: modularity, reusability, readability, testing and maintenance. Library functions include sqrt (cmath), max/min (algorithm), swap (utility); user-defined functions are written by the programmer.

```cpp
int add(int, int); // declaration
int add(int a,int b) { return a+b; } // definition
// inside main: int result=add(10,20); // call
```
Parameters receive inputs; arguments are expressions supplied at a call. A separate declaration is unnecessary when a definition is visible before the call. Return transfers control to caller and optionally returns a value; cout only displays output.

| Category | Example signature |
|---|---|
| No parameters, no return value | `void greet()` |
| Parameters, no return value | `void print(int n)` |
| No parameters, return value | `int getNumber()` |
| Parameters and return value | `int add(int a,int b)` |

## Pass by value vs reference (priority revision)
```cpp
void byValue(int x) { x=50; }
void byReference(int &x) { x=50; }
// inside main:
// int a=10; byValue(a);       // a remains 10
// byReference(a);             // a becomes 50
```
Value parameters are separate objects; reference parameters are aliases for the original object. The call syntax is identical. `const int &x` prevents modification through the reference. For large objects, const reference can avoid expensive copying. Swap by value changes only copies; swap by reference changes originals. See Program 32.

## Scope and overloads
Local names are visible within their scope. Global names are declared outside functions; `::x` can select a global name shadowed by a local name. Calls typically create stack frames; optimization may change this implementation.
Default arguments supply omitted trailing arguments, e.g. `int add(int a,int b=10)`. Overloading uses the same name with distinct parameter lists; return type alone cannot distinguish overloads. Recursion means a function calls itself directly or indirectly; study base and recursive cases separately later.

## Viva and practice
Explain parameter vs argument, declaration vs definition, return vs cout, value vs reference, and why overloads cannot differ only in return type. Predict output before running Program 32. Rewrite factorial, palindrome, Fibonacci and patterns as functions independently.

See programs 25–35 in `Day02_All_Programs.md`.

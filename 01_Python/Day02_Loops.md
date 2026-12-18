# Day 02 — Python Loops and Logic Building

**AI Engineer Journey | Harsh Kumar | Python 3**

## 1. What is a loop?

A loop repeats a block of statements. Use for to iterate through an iterable (such as range, list or string). Use while when repetition depends on a condition.

## 2. range()

range generates a lazy, immutable sequence of integers; it does not build a list.

| Syntax | Values |
| --- | --- |
| range(5) | 0,1,2,3,4 |
| range(1,6) | 1,2,3,4,5 |
| range(2,10,2) | 2,4,6,8 |
| range(5,0,-1) | 5,4,3,2,1 |
| range(0) | Empty |

Start is included, stop is excluded, and step may be positive or negative but not zero.

## 3. for loop

```python
for i in range(1, 6):
    print(i)
```

The loop variable i receives one value on each iteration; no i++ is needed. Python does not have an increment operator like C++'s i++.

### Iterating by value or by index

```python
nums = [10, 20, 30]

for num in nums:
    print(num)

for index in range(len(nums)):
    print(index, nums[index])

for index, num in enumerate(nums):
    print(index, num)
```

num is the current element, nums is the full list. enumerate supplies an index and element together. Start with the indexed loop when building array logic.

## 4. while loop

```python
i = 1
while i <= 5:
    print(i)
    i += 1
```

```mermaid
flowchart TD
    A[Initialize i to 1] --> B{i is at most 5?}
    B -->|True| C[Print i]
    C --> D[Increase i]
    D --> B
    B -->|False| E[Stop]
```

If you forget the update, the loop may never terminate. Conditions are checked before executing each iteration.

## 5. Running accumulators

### Sum of natural numbers

```python
n = int(input("Enter n: "))
total = 0

for i in range(1, n + 1):
    total += i

print(total)
```

For n=4:

| i | total before | total after |
| ---: | ---: | ---: |
| 1 | 0 | 1 |
| 2 | 1 | 3 |
| 3 | 3 | 6 |
| 4 | 6 | 10 |

Time O(n), O(1) auxiliary integer variables in the usual introductory analysis.

### Factorial

n! = 1 × 2 × ... × n, with 0!=1. Factorial is defined here only for nonnegative integers.

```python
n = int(input("Enter n: "))

if n < 0:
    print("Invalid")
else:
    factorial = 1

    for i in range(1, n + 1):
        factorial *= i

    print(factorial)
```

Initialize product to 1, not 0. Python integers can represent arbitrarily large values subject to memory; their arithmetic becomes more expensive as values grow. O(n) multiplications, not a guarantee of O(n) bit operations.

## 6. Digit extraction

To process a nonnegative integer digit by digit, n % 10 gives the last digit; n // 10 removes the last digit.

```python
n = abs(int(input("Enter an integer: ")))
count = 0

if n == 0:
    count = 1
else:
    while n > 0:
        n //= 10
        count += 1

print(count)
```

| n before | n after | count |
| ---: | ---: | ---: |
| 123 | 12 | 1 |
| 12 | 1 | 2 |
| 1 | 0 | 3 |

Use abs for negative numbers; Python // floors rather than truncating toward zero. Zero has one decimal digit.

## 7. Fibonacci sequence

Start at 0 and 1. Every next term is the sum of the previous two.

```python
n = int(input("Number of terms: "))
a = 0
b = 1

for i in range(n):
    print(a, end=" ")
    next_term = a + b
    a = b
    b = next_term
```

| Iteration | Printed | a after | b after |
| ---: | ---: | ---: | ---: |
| 1 | 0 | 1 | 1 |
| 2 | 1 | 1 | 2 |
| 3 | 1 | 2 | 3 |
| 4 | 2 | 3 | 5 |
| 5 | 3 | 5 | 8 |

Python also supports a, b = b, a + b. All right-hand expressions are evaluated before assignments. Learn the explicit temporary variable version first. Time O(n) additions, O(1) variables (large numbers require increasing bit storage).

## 8. Nested loops and patterns

```python
n = 4

for row in range(1, n + 1):
    for col in range(row):
        print("*", end="")
    print()
```

Output:
```text
*
**
***
****
```

The outer loop controls rows; the inner loop controls columns. Total stars = n(n+1)/2, time O(n²). print() moves the cursor to the next line.

## 9. break, continue and pass

| Statement | Meaning |
| --- | --- |
| break | Exit the nearest enclosing loop |
| continue | Skip remaining body, proceed to next iteration |
| pass | Do nothing; syntactic placeholder |

```python
for i in range(1, 6):
    if i == 3:
        continue
    if i == 5:
        break
    print(i)
```

Output: 1, 2, 4 (each on its own line).

A loop may also have an else block. The else runs when the loop finishes normally without break (even if zero iterations). This is useful for search, but ordinary flags are fine for beginners.

```python
for value in [2, 4, 6]:
    if value == 5:
        print("Found")
        break
else:
    print("Not found")
```

## 10. Practice questions and weak areas

Programs 5–8: multiplication table, factorial, digit count, Fibonacci. Independently write reverse digits, number palindrome and two triangle patterns too.
Start with a manual trace and identify the variable that must change each iteration. Test n=0, n=1, negatives where supported.

| Loop pattern | Complexity (ordinary bounded-value model) |
| --- | --- |
| range(n) | O(n) |
| Two consecutive loops | O(n+m) |
| Nested full traversal | O(nm) |
| Halve n until 1 | O(log n) |
| Repeatedly remove a decimal digit | O(d), d digits |

Revision: Explain factorial initialization, Fibonacci update ordering, digit count of zero and range's exclusive stop.

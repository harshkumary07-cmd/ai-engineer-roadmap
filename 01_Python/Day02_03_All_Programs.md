# Days 02–03 — Python All Practice Programs (1–15)

**AI Engineer Journey | Harsh Kumar | Python 3**

Try each program without AI for at least 10–15 minutes. The solutions are references, not proof of independent learning. Each code block is a complete standalone Python program. Run it in a separate .py file. The combined practice runner lets you select a program by number.

Inputs use valid numeric tokens unless a specific invalid numeric range is tested. Malformed numeric text may raise ValueError in these introductory examples. Integer arithmetic costs increase for very large values.

## Practice index

| No. | Program |
| ---: | --- |
| 1 | Check Even or Odd |
| 2 | Find Largest of Three Numbers |
| 3 | Check Leap Year |
| 4 | Grade a Student |
| 5 | Multiplication Table |
| 6 | Calculate Factorial |
| 7 | Count Digits of an Integer |
| 8 | Print First N Fibonacci Terms |
| 9 | Check a String Palindrome |
| 10 | Calculate List Sum, Minimum and Maximum |
| 11 | Find Second Largest Distinct Element |
| 12 | Count Frequencies Using a Dictionary |
| 13 | Remove Duplicates Preserving Order |
| 14 | Function-Based Calculator |
| 15 | Student Marks Summary — Mini Project |

## Standalone programs

---

## Program 01 — Check Even or Odd

**Logic:** Read an integer; its remainder after division by 2 determines parity.

**Sample input**

```text
8
```

**Sample output**

```text
Even
```

**Complete working code**

```python
number = int(input())

if number % 2 == 0:
    print("Even")
else:
    print("Odd")
```

**Complexity:** O(1) bounded-integer operations; constant working variables.

**Revision point:** Zero is even; negative integers follow the same divisibility rule.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `0` | `Even` |
| `-7` | `Odd` |

---

## Program 02 — Find Largest of Three Numbers

**Logic:** Compare using >= so ties are handled; output the largest value, not an arbitrary label.

**Sample input**

```text
7 9 3
```

**Sample output**

```text
9
```

**Complete working code**

```python
a, b, c = map(int, input().split())

if a >= b and a >= c:
    largest = a
elif b >= a and b >= c:
    largest = b
else:
    largest = c

print(largest)
```

**Complexity:** O(1) operations; constant working variables.

**Revision point:** Strict > on all branches can mishandle ties.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `8 8 2` | `8` |
| `-5 -3 -9` | `-3` |

---

## Program 03 — Check Leap Year

**Logic:** A year is leap when divisible by 400 OR divisible by 4 but not 100.

**Sample input**

```text
2024
```

**Sample output**

```text
Leap year
```

**Complete working code**

```python
year = int(input())

if year <= 0:
    print("Invalid year")
elif (year % 400 == 0) or (year % 4 == 0 and year % 100 != 0):
    print("Leap year")
else:
    print("Not a leap year")
```

**Complexity:** O(1) bounded-integer operations; constant working variables.

**Revision point:** The rule is for the Gregorian calendar; this exercise accepts positive year numbers.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `1900` | `Not a leap year` |
| `2000` | `Leap year` |
| `2025` | `Not a leap year` |
| `0` | `Invalid year` |

---

## Program 04 — Grade a Student

**Logic:** Validate marks, then check thresholds from highest to lowest.

**Sample input**

```text
75
```

**Sample output**

```text
B
```

**Complete working code**

```python
marks = int(input())

if marks < 0 or marks > 100:
    print("Invalid marks")
elif marks >= 90:
    print("A")
elif marks >= 75:
    print("B")
elif marks >= 60:
    print("C")
elif marks >= 40:
    print("D")
else:
    print("Fail")
```

**Complexity:** O(1) operations; constant working variables.

**Revision point:** Validate before grading. Threshold categories are illustrative, not university grading policy.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `90` | `A` |
| `60` | `C` |
| `40` | `D` |
| `39` | `Fail` |
| `101` | `Invalid marks` |

---

## Program 05 — Multiplication Table

**Logic:** Loop i from 1 through 10 inclusive; display n × i.

**Sample input**

```text
5
```

**Sample output**

```text
5 * 1 = 5
5 * 2 = 10
5 * 3 = 15
5 * 4 = 20
5 * 5 = 25
5 * 6 = 30
5 * 7 = 35
5 * 8 = 40
5 * 9 = 45
5 * 10 = 50
```

**Complete working code**

```python
n = int(input())

for i in range(1, 11):
    print(f"{n} * {i} = {n * i}")
```

**Complexity:** O(1) in this fixed 10-row task; O(k) if k rows are requested.

**Revision point:** range(1, 11) excludes 11. f-strings embed expressions in output.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `0` | `0 * 1 = 0 / 0 * 2 = 0 / 0 * 3 = 0 / 0 * 4 = 0 / 0 * 5 = 0 / 0 * 6 = 0 / 0 * 7 = 0 / 0 * 8 = 0 / 0 * 9 = 0 / 0 * 10 = 0` |
| `-2` | `-2 * 1 = -2 / -2 * 2 = -4 / -2 * 3 = -6 / -2 * 4 = -8 / -2 * 5 = -10 / -2 * 6 = -12 / -2 * 7 = -14 / -2 * 8 = -16 / -2 * 9 = -18 / -2 * 10 = -20` |

---

## Program 06 — Calculate Factorial

**Logic:** Start product at 1 and multiply from 1 through n; reject negative n.

**Sample input**

```text
5
```

**Sample output**

```text
120
```

**Complete working code**

```python
n = int(input())

if n < 0:
    print("Invalid input")
else:
    factorial = 1

    for i in range(1, n + 1):
        factorial *= i

    print(factorial)
```

**Complexity:** O(n) multiplications; constant number of variables. Big-integer storage and arithmetic grow with n.

**Revision point:** 0! is 1. Initial product must be 1, not 0. Use modest input sizes for this beginner exercise.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `0` | `1` |
| `1` | `1` |
| `-3` | `Invalid input` |
| `20` | `2432902008176640000` |

---

## Program 07 — Count Digits of an Integer

**Logic:** Take absolute value, remove one decimal digit per iteration; handle zero separately.

**Sample input**

```text
1234
```

**Sample output**

```text
4
```

**Complete working code**

```python
n = abs(int(input()))
count = 0

if n == 0:
    count = 1
else:
    while n > 0:
        n //= 10
        count += 1

print(count)
```

**Complexity:** O(d) divisions for d decimal digits; constant number of working variables.

**Revision point:** Do not use n / 10 (floating-point division). The sign is not a digit.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `0` | `1` |
| `-123` | `3` |
| `9` | `1` |

---

## Program 08 — Print First N Fibonacci Terms

**Logic:** Store previous and current numbers; print current a and calculate the next value before updates.

**Sample input**

```text
7
```

**Sample output**

```text
0 1 1 2 3 5 8
```

**Complete working code**

```python
n = int(input())

if n < 0:
    print("Invalid input")
else:
    a = 0
    b = 1

    for i in range(n):
        if i > 0:
            print(" ", end="")
        print(a, end="")

        next_term = a + b
        a = b
        b = next_term

    print()
```

**Complexity:** O(n) additions; constant number of working variables. Integer sizes and printed digits grow.

**Revision point:** Update ordering matters; do not overwrite a before calculating a+b. Sequence starts at 0.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `0` | (no visible text) |
| `1` | `0` |
| `2` | `0 1` |
| `-1` | `Invalid input` |

---

## Program 09 — Check a String Palindrome

**Logic:** Compare opposite ends, moving inward; stop at first mismatch.

**Sample input**

```text
level
```

**Sample output**

```text
Palindrome
```

**Complete working code**

```python
text = input()
left = 0
right = len(text) - 1
is_palindrome = True

while left < right:
    if text[left] != text[right]:
        is_palindrome = False
        break

    left += 1
    right -= 1

if is_palindrome:
    print("Palindrome")
else:
    print("Not palindrome")
```

**Complexity:** O(n) time; O(1) auxiliary space.

**Revision point:** Comparison is case-sensitive and includes spaces. Empty strings satisfy the palindrome definition.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `hello` | `Not palindrome` |
| (empty line) | `Palindrome` |
| `Aba` | `Not palindrome` |
| `x` | `Palindrome` |

---

## Program 10 — Calculate List Sum, Minimum and Maximum

**Logic:** Check empty input; initialize both extrema using first element and sum using zero. Scan once.

**Sample input**

```text
5 -2 9 3
```

**Sample output**

```text
Sum: 15
Minimum: -2
Maximum: 9
```

**Complete working code**

```python
nums = list(map(int, input().split()))

if not nums:
    print("Empty list")
else:
    total = 0
    smallest = nums[0]
    largest = nums[0]

    for num in nums:
        total += num

        if num < smallest:
            smallest = num

        if num > largest:
            largest = num

    print("Sum:", total)
    print("Minimum:", smallest)
    print("Maximum:", largest)
```

**Complexity:** O(n) bounded-value operations, O(1) extra working variables excluding input.

**Revision point:** Initializing maximum with zero fails for all-negative input. Input is one space-separated line.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| (empty line) | `Empty list` |
| `-9 -2 -5` | `Sum: -16 / Minimum: -9 / Maximum: -2` |
| `7` | `Sum: 7 / Minimum: 7 / Maximum: 7` |

---

## Program 11 — Find Second Largest Distinct Element

**Logic:** Track two candidates; update the second only for distinct values. None marks that no candidate exists.

**Sample input**

```text
4 4 3 1
```

**Sample output**

```text
3
```

**Complete working code**

```python
nums = list(map(int, input().split()))

if not nums:
    print("No second largest")
else:
    largest = nums[0]
    second_largest = None

    for i in range(1, len(nums)):
        num = nums[i]
        if num > largest:
            second_largest = largest
            largest = num
        elif num < largest:
            if second_largest is None or num > second_largest:
                second_largest = num

    if second_largest is None:
        print("No second largest")
    else:
        print(second_largest)
```

**Complexity:** O(n) time; O(1) auxiliary working variables (no slice copy).

**Revision point:** None is a sentinel; do not compare an integer directly with None. Duplicates of the maximum do not count.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `7 7` | `No second largest` |
| `-5 -2 -9` | `-5` |
| (empty line) | `No second largest` |
| `1` | `No second largest` |
| `1 3 2 4` | `3` |

---

## Program 12 — Count Frequencies Using a Dictionary

**Logic:** For each number, initialize its count to zero if absent, then increment. Print keys in encounter order.

**Sample input**

```text
2 1 2 3 1
```

**Sample output**

```text
2 2
1 2
3 1
```

**Complete working code**

```python
nums = list(map(int, input().split()))
frequency = {}

for num in nums:
    frequency[num] = frequency.get(num, 0) + 1

for num, count in frequency.items():
    print(num, count)
```

**Complexity:** Expected O(n) time, worst O(n²) under adverse hashing; O(k) memory for k distinct keys.

**Revision point:** The dictionary maps a unique value to its number of occurrences. Python 3.7+ preserves insertion order.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| (empty line) | (no visible text) |
| `0 -1 0` | `0 2 / -1 1` |

---

## Program 13 — Remove Duplicates Preserving Order

**Logic:** Keep a set of seen values and a list of first occurrences; append only unseen numbers.

**Sample input**

```text
3 1 3 2 1
```

**Sample output**

```text
3 1 2
```

**Complete working code**

```python
nums = list(map(int, input().split()))
seen = set()
unique = []

for num in nums:
    if num not in seen:
        seen.add(num)
        unique.append(num)

print(*unique)
```

**Complexity:** Expected O(n) time; O(k) auxiliary set plus O(k) output list, k distinct values.

**Revision point:** Converting directly to set does not promise encounter order. print(*unique) passes each element as an argument.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| (empty line) | (no visible text) |
| `-1 -1 0` | `-1 0` |

---

## Program 14 — Function-Based Calculator

**Logic:** Define one calculation function; handle the supported operators and division by zero.

**Sample input**

```text
10 3
+
```

**Sample output**

```text
13.0
```

**Complete working code**

```python
def calculate(a, b, operator):
    if operator == "+":
        return a + b
    elif operator == "-":
        return a - b
    elif operator == "*":
        return a * b
    elif operator == "/":
        if b == 0:
            return "Cannot divide by zero"
        return a / b
    else:
        return "Invalid operator"


a, b = map(float, input().split())
operator = input().strip()

result = calculate(a, b, operator)
print(result)
```

**Complexity:** O(1) bounded floating-point operations; O(1) working space.

**Revision point:** Returning a string for a failed calculation is a simple exercise convention. Real APIs may use explicit errors instead. Inputs are ordinary finite numbers.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `7 2 / /` | `3.5` |
| `4 0 / /` | `Cannot divide by zero` |
| `5 2 / %` | `Invalid operator` |
| `1 3 / -` | `-2.0` |
| `2 3 / *` | `6.0` |

---

## Program 15 — Student Marks Summary — Mini Project

**Logic:** Read five integer marks, validate the range, compute total and percentage in a function, then determine grade in another function.

**Sample input**

```text
Harsh
80 90 70 85 75
```

**Sample output**

```text
Student: Harsh
Total: 400
Percentage: 80.00%
Grade: B
```

**Complete working code**

```python
def calculate_summary(marks):
    total = 0

    for mark in marks:
        total += mark

    percentage = total / len(marks)
    return total, percentage


def calculate_grade(percentage):
    if percentage >= 90:
        return "A"
    elif percentage >= 75:
        return "B"
    elif percentage >= 60:
        return "C"
    elif percentage >= 40:
        return "D"
    return "Fail"


name = input().strip()
marks = list(map(int, input().split()))

if not name or len(marks) != 5 or any(mark < 0 or mark > 100 for mark in marks):
    print("Invalid student data")
else:
    total, percentage = calculate_summary(marks)
    grade = calculate_grade(percentage)

    print("Student:", name)
    print("Total:", total)
    print(f"Percentage: {percentage:.2f}%")
    print("Grade:", grade)
```

**Complexity:** O(n) time for n marks, O(1) auxiliary variables; fixed five-mark exercise.

**Revision point:** Each subject is out of 100 and equally weighted. any() detects an invalid mark; it short-circuits. Only a nonempty five-mark list reaches summary computation.

**Additional tests:**

| Input (lines separated by /) | Expected result |
| --- | --- |
| `Asha / 100 100 100 100 100` | `Student: Asha / Total: 500 / Percentage: 100.00% / Grade: A` |
| `Harsh / 20 30 40 10 0` | `Student: Harsh / Total: 100 / Percentage: 20.00% / Grade: Fail` |
| `Harsh / 90 80` | `Invalid student data` |
| `Harsh / 99 101 90 70 80` | `Invalid student data` |
| ` / 90 80 70 60 50` | `Invalid student data` |

---

## Assessment — independent attempts

- Rewrite programs 03, 06, 08, 11, 12 and 15 without opening reference code.
- Dry-run one difficult input per program.
- Record whether each attempt was independent, guided or reference-based.
- Do not count the study-material commit as completion of Python training.

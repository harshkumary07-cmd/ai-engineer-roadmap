# Day 02 — Python Control Flow

**AI Engineer Journey | Harsh Kumar | Python 3 foundations**

Prerequisite: variables, input/output, type conversion, arithmetic, comparison and logical operators (Day01_Foundations.md).

> Study material, not a claim of completed learning. Predict every output before executing.

## 1. What is control flow?

Control flow is the order in which a program's statements execute. Ordinarily, statements execute in sequence. Conditions select a path, and loops repeat work.

```mermaid
flowchart TD
    A[Control flow] --> B[Sequence]
    A --> C[Selection]
    A --> D[Iteration]
    C --> E[if / elif / else]
    D --> F[for / while]
```

## 2. Conditions and Boolean expressions

A condition is an expression evaluated for truth. Comparison operators produce Boolean values.

| Expression | Result | Meaning |
| --- | --- | --- |
| 10 > 5 | True | Greater than |
| 10 == 5 | False | Equality |
| 10 != 5 | True | Not equal |
| 18 <= 18 | True | Less than or equal |
| 0 <= 75 <= 100 | True | Chained comparison |
| 5 > 2 and 5 < 10 | True | Both conditions true |
| 5 < 2 or 5 > 3 | True | At least one condition true |
| not True | False | Logical negation |

In Python, use **and**, **or**, **not** instead of C++'s &&, || and !.
The expressions and/or short-circuit; Python may not evaluate the second operand when the first determines the result.

### Truthiness

| Falsy examples | Truthy examples |
| --- | --- |
| False, None | True |
| 0, 0.0 | 7, -2 |
| "", [], (), {}, set() | "0", "False", [0] |

A nonempty string "False" is truthy. Convert text according to the intended type rather than assuming bool(input()) interprets "False" as false.

## 3. Indentation

Python uses indentation to group statements into a block. A colon introduces a block. Use four spaces consistently.

```python
age = 20

if age >= 18:
    print("Adult")
    print("Eligible by age")

print("Program finished")
```

The two indented statements run only if the condition is true. The final print runs regardless.

## 4. if statement

Syntax:

```python
if condition:
    statement
```

Example:

```python
number = int(input("Enter a number: "))

if number > 0:
    print("Positive")
```

When the condition is false, the block is skipped.

## 5. if-else

```mermaid
flowchart TD
    A[Read number] --> B{Remainder when divided by 2 is zero?}
    B -->|Yes| C[Print Even]
    B -->|No| D[Print Odd]
    C --> E[End]
    D --> E
```

Complete example:

```python
number = int(input("Enter a number: "))

if number % 2 == 0:
    print("Even")
else:
    print("Odd")
```

For number=7, 7 % 2 = 1, so the else block runs. Zero and negative even numbers also work.

## 6. if-elif-else

Use this when a decision has more than two mutually exclusive outcomes.

```python
number = int(input("Enter a number: "))

if number > 0:
    print("Positive")
elif number == 0:
    print("Zero")
else:
    print("Negative")
```

Python checks conditions in order. After the first true condition it skips remaining branches.

### Independent if vs an elif chain

```python
x = 15
if x > 10:
    print("Greater than 10")
if x > 5:
    print("Greater than 5")
```

Both statements print. Replacing the second if with elif makes only the first matching branch print.

### Boundary conditions — marks

```python
marks = int(input("Enter marks: "))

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

For 75, the first two checks are false, the third is true; grade B. Descending thresholds are necessary here because conditions overlap.

## 7. Nested conditions

```python
age = 20
has_id = True

if age >= 18:
    if has_id:
        print("Entry allowed")
    else:
        print("ID required")
else:
    print("Underage")
```

A nested if runs only when the outer branch is entered. Combine conditions with and when both simply need to be true.

## 8. Conditional expression

```python
n = 9
result = "Even" if n % 2 == 0 else "Odd"
print(result)
```

This expression produces a value; it is not a substitute for readable multi-branch logic. Use ordinary if-else initially.

## 9. Leap year logic

A year is leap if divisible by 400, or divisible by 4 but not by 100.

```python
year = int(input("Enter year: "))

if (year % 400 == 0) or (year % 4 == 0 and year % 100 != 0):
    print("Leap year")
else:
    print("Not a leap year")
```

| Year | Divisible by 400? | Divisible by 4 but not 100? | Result |
| --- | --- | --- | --- |
| 1900 | No | No | Not leap |
| 2000 | Yes | No | Leap |
| 2024 | No | Yes | Leap |
| 2025 | No | No | Not leap |

## 10. Python vs C++

| Feature | C++ | Python |
| --- | --- | --- |
| Branch | if (x > 0) { ... } | if x > 0: followed by indented block |
| Alternative | else if | elif |
| Boolean literals | true, false | True, False |
| Logical operators | &&, logical OR, ! | and, or, not |
| Integer conversion | cin >> n | int(input()) |
| Terminator | Usually semicolon | Newline in ordinary statements |

## 11. Common mistakes

- Using = rather than == to compare.
- Forgetting the colon or inconsistent indentation.
- Writing && or || in Python instead of and/or.
- Comparing input text directly with integers.
- Using separate if statements where only one result is desired.
- Failing to test threshold values and ties.

## 12. Practice and revision

Programs 1–4 in Day02_03_All_Programs.md:
- Even/odd; largest of three including ties; leap year; marks grading.
- Additional independent tasks: positive/negative/zero; valid triangle using positive sides and triangle inequalities.

Explain the order of condition checks, predict the output for boundary values and attempt independently before inspecting the references.

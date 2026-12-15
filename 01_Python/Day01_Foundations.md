# Day 01 — Python Foundations
**AI Engineer Journey | Harsh Kumar**

> Reference material. Detailed teaching and independent practice remain pending.

## 1. Introduction
Python is a high-level, general-purpose programming language created by Guido van Rossum and first released in 1991. It is used for automation, backend services, data analysis and AI. Libraries such as NumPy, Pandas and scikit-learn reduce the amount of code needed for numerical and ML work.

## 2. How Python executes
CPython (the common implementation) compiles source into bytecode and executes it using its virtual machine. Calling Python simply a line-by-line interpreter is an oversimplification.

```mermaid
flowchart LR
 A[Python source] --> B[Bytecode] --> C[Virtual machine] --> D[Output]
```

```python
print("Hello World")
```
`print()` displays values. Comments begin with `#`. Indentation defines blocks of code.

## 3. Variables
A variable in Python is a name bound to an object. Assignment creates or changes that binding. Python is dynamically typed: objects have types, and a name may refer to different types over time.

```python
age = 21
age = "twenty-one"
```
Use meaningful snake_case names, no spaces, no leading digits or reserved keywords. Names are case-sensitive.

## 4. Data types
| Type | Meaning | Example |
|---|---|---|
| int | Whole number | 21 |
| float | Floating-point number | 8.1 |
| str | Text | "Harsh" |
| bool | Boolean | True |
| NoneType | Absence of a value | None |

```python
age = 21
print(type(age))  # <class 'int'>
```
Lists, tuples, sets and dictionaries will be covered separately.

## 5. Input and conversion
`input()` returns a string. Convert it when arithmetic is required.

```python
age = int(input("Enter age: "))
print(age + 5)
```
Input 21 gives output 26. Invalid numeric text raises `ValueError`.

| Function | Example | Result |
|---|---|---|
| int() | int("21") | 21 |
| float() | float("8.1") | 8.1 |
| str() | str(21) | "21" |
| bool() | bool(0) | False |

`bool("False")` is True because a nonempty string is truthy. `int(3.9)` truncates to 3.

## 6. Operators
Operators perform operations on operands. In `10 + 3`, the numbers are operands and `+` is the operator.

### 6.1 Arithmetic
| Operator | Meaning | Example | Result |
|---|---|---|---|
| + | Addition | 10 + 3 | 13 |
| - | Subtraction | 10 - 3 | 7 |
| * | Multiplication | 10 * 3 | 30 |
| / | True division | 10 / 4 | 2.5 |
| // | Floor division | 10 // 3 | 3 |
| % | Modulo | 10 % 3 | 1 |
| ** | Exponentiation | 2 ** 3 | 8 |

Floor division rounds down: `-10 // 3` is -4, unlike C++ integer division. Division by zero raises `ZeroDivisionError`.

### 6.2 Comparison
`==`, `!=`, `<`, `>`, `<=`, `>=` compare values. Example: `10 > 3` is True. `=` assigns a value; `==` compares.

### 6.3 Assignment
`x = 10; x += 3` changes x to 13. Other compound operators include `-=`, `*=`, `/=`, `//=`, `%=`, `**=`. Python has no increment operator `++` like C++: use `x += 1`.

### 6.4 Logical
`and` requires both conditions to be truthy, `or` requires at least one, `not` negates truthiness. `and` and `or` short-circuit and can return operands rather than boolean values.

```python
age = 21
has_id = True
print(age >= 18 and has_id)  # True
```

### 6.5 Bitwise, membership and identity (preview)
| Category | Operators | Example |
|---|---|---|
| Bitwise | &, OR (`\|`), ^, ~, <<, >> | 4 << 2 gives 16 |
| Membership | in, not in | 2 in [1, 2] gives True |
| Identity | is, is not | x is None |

`==` compares values; `is` compares object identity. Use `is None` for absence checks. Parentheses make precedence clear.

## 7. Worked programs
### Program 1 — Swap
```python
a, b = 10, 20
temp = a
a = b
b = temp
print(a, b)  # 20 10
```
Python also supports `a, b = b, a`.

### Program 2 — Temperature
```python
celsius = float(input("Celsius: "))
fahrenheit = celsius * 9 / 5 + 32
print(fahrenheit)
```
Input 0 gives 32.0. Input 100 gives 212.0.

### Program 3 — Marks
```python
m1, m2, m3, m4, m5 = 80, 90, 70, 85, 75
total = m1 + m2 + m3 + m4 + m5
percentage = total / 500 * 100
print(total, percentage)  # 400 80.0
```
Assumes five marks out of 100. Validation will follow the conditional statements lesson.

Existing practice: [Introduction](day01_intro.py), [Variables](day02_variables.py), [Operators](day03_operator.py). These are earlier topic-numbered files, not proof of current academy days completed.

## 8. Common mistakes
- `"10" + 5` raises TypeError: convert the string first.
- `print(harsh)` requires a defined name; use quotes for literal text.
- `2name` is an invalid identifier.
- `/` and `//` have different meanings.

## 9. Viva and quick revision
<details><summary>Why is Python dynamically typed?</summary>Names may be rebound to objects of different types; the objects themselves have types.</details>
<details><summary>Why convert input?</summary>input() returns text even when digits are entered.</details>
<details><summary>What is the difference between / and //?</summary>True division vs floor division.</details>

## 10. Independent practice (pending)
- [ ] Predict output of existing scripts, then run them.
- [ ] Write swap, temperature, marks and simple interest programs independently.
- [ ] Explain each operator category and test negative division.

Revision: Day 7 ___ | Day 14 ___ | Day 30 ___

References: [Python tutorial](https://docs.python.org/3/tutorial/) · [W3Schools Python](https://www.w3schools.com/python/)

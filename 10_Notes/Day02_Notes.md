# ==========================================
# Day 02 - Variables and Data Types
# AI Engineer Roadmap
# Author: Harsh Kumar
# ==========================================

# Learning Objectives

By the end of this lesson, you will be able to:

• Understand Variables
• Understand Data Types
• Use type() function
• Take user input
• Perform Type Casting
• Avoid common beginner mistakes

==================================================

# Variables

## Definition

A variable is a name that stores a value in memory so it can be used and modified later.

## Syntax

```python
variable_name = value
```

## Example

```python
name = "Harsh"
age = 21
cgpa = 8.1
is_student = True
```

## Naming Rules

✅ Can contain letters, numbers and underscore (_)

✅ Cannot start with a number

✅ Cannot contain spaces

✅ Cannot use Python keywords

✅ Use meaningful names

✅ Follow snake_case naming convention

### Good

```python
student_name
total_marks
cgpa
```

### Bad

```python
1name
student name
class
a
```

## Important Points

• Python is dynamically typed.

• Python is case-sensitive.

• Variables can be modified anytime.

Example

```python
age = 21
age = 22
```

==================================================

# Data Types

## Definition

A Data Type specifies the type of value stored in a variable.

## Common Data Types

| Type | Description | Example |
|------|-------------|---------|
| int | Whole Numbers | 21 |
| float | Decimal Numbers | 8.1 |
| str | Text | "Harsh" |
| bool | True / False | True |

Example

```python
age = 21
cgpa = 8.1
name = "Harsh"
is_student = True
```

==================================================

# type() Function

## Definition

Used to check the data type of a variable.

## Syntax

```python
type(variable)
```

## Example

```python
age = 21

print(type(age))
```

Output

```python
<class 'int'>
```

==================================================

# input() Function

## Definition

Used to take input from the user.

## Syntax

```python
input("Message")
```

## Example

```python
name = input("Enter Name : ")
```

⭐ Important

`input()` always returns a **string (str)** by default.

==================================================

# Type Casting

## Definition

Type Casting is the process of converting one data type into another.

## Functions

| Function | Converts To |
|----------|-------------|
| int() | Integer |
| float() | Float |
| str() | String |
| bool() | Boolean |

## Example

```python
age = int(input("Enter Age : "))
cgpa = float(input("Enter CGPA : "))
```

Why?

Because `input()` returns a string.

==================================================

# Memory Representation

```
name        ───► "Harsh"

age         ───► 21

cgpa        ───► 8.1

is_student  ───► True
```

==================================================

# Common Mistakes ❌

### 1.

```python
1name = "Harsh"
```

### 2.

```python
student name = "Harsh"
```

### 3.

```python
class = "CSE"
```

### 4.

```python
name = Harsh
```

### 5.

```python
age = input()

print(age + 10)
```

Reason:

`input()` returns a string.

==================================================

# Interview Points 💼

Q. What is a Variable?

A variable is a name that stores a value in memory.

----------------------------

Q. What is a Data Type?

It defines the type of value stored in a variable.

----------------------------

Q. Why is Python dynamically typed?

Python automatically determines the data type of a variable.

----------------------------

Q. Why does input() return a string?

Python cannot assume whether the entered value should be an integer, float, or text, so it always returns a string.

----------------------------

Q. Difference between '=' and '=='?

=  → Assignment Operator

== → Comparison Operator

==================================================

# Real World Usage 🌍

Variables are used to store:

• User Information

• Bank Balance

• API Responses

• Database Records

• Machine Learning Features

• Model Predictions

==================================================

# Engineer's Notes 💡

Whenever you see an operation, ask yourself:

1. What is the data type?

2. Is this operation valid for that data type?

Examples

```python
5 + 10
```

Integer + Integer

✔ Addition

----------------------------

```python
"Hello" + " World"
```

String + String

✔ Concatenation

----------------------------

```python
"10" + 20
```

String + Integer

❌ TypeError

This habit alone will prevent many beginner mistakes.

==================================================

# Quick Revision 🚀

✔ Variable → Stores a value

✔ Data Type → Defines the type of value

✔ int → Whole Numbers

✔ float → Decimal Numbers

✔ str → Text

✔ bool → True / False

✔ type() → Checks data type

✔ input() → Takes user input

✔ input() always returns string

✔ int(), float(), str(), bool() → Type Conversion

✔ Python is dynamically typed

✔ Python is case-sensitive

✔ Follow snake_case naming convention

==================================================

# My Doubts

•

•

•

==================================================

# Revision Tracker

First Revision : _______

Second Revision : _______

Third Revision : _______

==================================================
# Day 05 — Python OOP Foundations

**AI Engineer Journey | Harsh Kumar | Python 3**

Prerequisites: variables, conditions, loops, lists, dictionaries, functions and exceptions. Finish the prior Python sessions before studying OOP.

## 1. Object-oriented programming

Object-oriented programming (OOP) organizes code around objects that combine data (state) and operations (behavior). A class is a blueprint defining behavior and properties for its instances. An object is an instance of a class.

Example: a student record combines name, scores, and methods to calculate an average.

```mermaid
flowchart LR
    A[Class: Student] --> B[Object: Student A]
    A --> C[Object: Student B]
    B --> D[Own name and scores]
    C --> E[Own name and scores]
```

Not every program requires classes. Use them when grouping state and behavior makes the program clearer.

## 2. Create a class and instantiate it

```python
class Student:
    def __init__(self, name):
        self.name = name

    def greet(self):
        return f"Hello, {self.name}"


student = Student("Harsh")
print(student.greet())
```

Output: Hello, Harsh.

| Part | Meaning |
| --- | --- |
| class Student | Defines the class |
| __init__ | Initializes a new instance after creation |
| self | Conventional name of the current instance parameter |
| self.name | Instance attribute |
| greet | Instance method |
| Student("Harsh") | Creates a new instance |

Technically __new__ creates an instance; __init__ initializes it. Calling student.greet() supplies student as self automatically.

## 3. Instance vs class attributes

```python
class Student:
    institution = "Placement Academy"

    def __init__(self, name):
        self.name = name
        self.scores = []

a = Student("A")
b = Student("B")
a.scores.append(90)

print(a.scores)  # [90]
print(b.scores)  # []
```

Class attributes are shared through the class unless shadowed. Instance attributes belong to each instance. Never use a mutable class-level list for per-instance scores unless sharing is truly intended.

## 4. Methods, validation and return values

```python
class Student:
    def __init__(self, name):
        self.name = name
        self.scores = []

    def add_score(self, score):
        if not 0 <= score <= 100:
            raise ValueError("Invalid score")
        self.scores.append(score)

    def average(self):
        if not self.scores:
            raise ValueError("No scores")
        return sum(self.scores) / len(self.scores)
```

Use methods to implement validation and keep state consistent. Return computed values rather than printing inside the calculation when later code needs the result.

## 5. Four commonly discussed OOP principles

| Principle | Meaning | Python example |
| --- | --- | --- |
| Encapsulation | Bundle state and behavior; control how state is changed | Methods validate scores |
| Abstraction | Expose a useful interface, hide irrelevant implementation details | average() hides summation logic |
| Inheritance | Extend or specialize behavior from a base class | Child class of a general record |
| Polymorphism | Different objects can support the same operation/interface | Objects with a common describe() method |

Python attributes with a leading underscore conventionally signal nonpublic implementation details. Double leading underscores trigger name mangling, not airtight privacy or security. Use design conventions rather than assuming C++ private access control.

### Inheritance preview

```python
class Record:
    def describe(self):
        return "Generic record"

class StudentRecord(Record):
    def describe(self):
        return "Student record"

print(StudentRecord().describe())
```

Method overriding provides specialized behavior. Deep inheritance trees are not automatically good design. Prefer composition when an object naturally contains other objects rather than being a specialized type of one.

## 6. Composition

```python
class Course:
    def __init__(self, title):
        self.title = title
        self.students = []

    def add_student(self, student):
        self.students.append(student)
```

A Course contains Student objects. This models a has-a relationship and allows responsibilities to stay separate.

## 7. Special method __repr__

```python
class Sensor:
    def __init__(self, name):
        self.name = name

    def __repr__(self):
        return f"Sensor(name={self.name!r})"
```

__repr__ provides a developer-oriented representation. Many special methods integrate objects with built-in operations; learn them only as needed.

## 8. Practical lab: Student and Course

Run from repository root:
```cmd
python 01_Python/day05_practice.py
```

The fictional example creates two independent Student objects, validates integer scores and computes averages, adds them to a Course, then lists each average and course-wide mean. The course mean uses all recorded scores equally; empty states are reported rather than divided by zero.

This uses only standard Python. It demonstrates class design, validation, methods and composition, not a production application.

Independent tasks:
1. Implement Student from scratch, including constructor and score validation.
2. Verify two students do not share score lists.
3. Handle empty average and out-of-range values.
4. Add a method returning the highest score.
5. Explain why inheritance is not required for this course/student relationship.

Revision: distinguish class/object, self, instance/class attributes, return vs print, and composition vs inheritance.

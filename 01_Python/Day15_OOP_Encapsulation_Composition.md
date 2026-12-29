# Day 15 — Python OOP Revision: Encapsulation and Composition

## 1. Why revise OOP now?

A class groups related data and behavior. A class is a definition; an object is an instance. Organizing data and functions into reusable components is useful when building ML services, APIs, and applications. Do not use classes unnecessarily for simple operations.

## 2. Class, object, constructor and self

```python
class Attempt:
    def __init__(self, subject, score):
        self.subject = subject
        self.score = score

a = Attempt("DSA", 80)
print(a.subject)
```

__init__ initializes a new instance after it is created. self refers to the current instance. Instance attributes belong to each object; class attributes are defined on the class and may be shared. Avoid accidentally sharing mutable lists across instances.

## 3. Encapsulation and validation

Encapsulation combines state and related behavior and exposes a controlled interface. Python uses conventions (leading underscore for non-public attributes); it does not make these attributes inaccessible.

```python
class Attempt:
    def __init__(self, subject, score):
        if not isinstance(subject, str) or not subject.strip():
            raise ValueError("Subject required")
        self._subject = subject.strip().upper()
        self.score = score

    @property
    def subject(self):
        return self._subject

    @property
    def score(self):
        return self._score

    @score.setter
    def score(self, value):
        if value is not None and (type(value) is not int or not 0 <= value <= 100):
            raise ValueError("Integer 0..100 or None required")
        self._score = value
```

The property getter exposes subject; no public setter is provided. The score setter validates updates. None represents an ungraded attempt, not zero. bool is a subclass of int in Python; exact type checking here deliberately rejects True/False as scores.

## 4. Composition

Composition means building a larger object from smaller objects (has-a relationship). A report has attempts; it is not a type of attempt. Inheritance models an is-a relationship. Prefer composition when behavior is assembled from components rather than naturally specialized by inheritance.

```mermaid
flowchart TD
    A[SubjectReport] --> B[Attempt object]
    A --> C[Attempt object]
    A --> D[Attempt object]
    B --> E[Validated score]
```

Today's SubjectReport accepts Attempt objects matching its subject and calculates attempts, graded, passes, average and pass percent. An empty/ungraded report has undefined average and pass percent (None).

| Concept | Purpose |
|---|---|
| Encapsulation | Guard valid state and expose an interface |
| Abstraction | Hide internal implementation details behind useful operations |
| Inheritance | Specialize an existing type |
| Polymorphism | Use a shared interface with different implementations |
| Composition | Combine smaller components |

## 5. Example and expected output

DSA attempts: [80, None, 50]. Threshold=60.

- attempts=3; graded=2; passes=1
- average=65; pass_pct=50

A pending score is not graded. Updating None to 90 changes the report to three graded attempts, two passes and mean 220/3. The report stores object references deliberately; changes to an Attempt score are reflected in the summary.

## 6. Testing and maintainability

Run from repository root:

```cmd
python 01_Python/day15_practice.py
```

No external dependency required. Tests cover valid and invalid scores, incorrect subjects, independent report instances, zero versus missing and post-add updates. The lab uses synthetic data and in-memory objects only.

## 7. Independent assignment

Build the Attempt class from memory, then implement a report with add() and summary(). Add a failed count and validate it with zero and missing grades. Explain why a list initialized as a class attribute would be shared. If Python functions and lists are still weak, practice those first.

**Interview recall:** class vs instance, self, encapsulation, properties, inheritance vs composition, exceptions and mutable state.

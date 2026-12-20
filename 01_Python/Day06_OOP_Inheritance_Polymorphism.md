# Day 06 — Python OOP: Inheritance, Polymorphism, Encapsulation and Abstraction

**Prerequisites:** Python functions, classes, objects, attributes, self, __init__, instance methods, collections and exceptions (Days 01–05). Run these examples individually before the lab.

## 1. Four pillars of OOP

Object-oriented programming organizes software around objects combining state (attributes) and behavior (methods).

| Pillar | Definition | Example |
|---|---|---|
| Encapsulation | Bundle data and operations and manage access through a defined interface | Account validates amounts in deposit() |
| Inheritance | Derive a class from another to reuse or specialize behavior | Student extends Person |
| Polymorphism | Use the same operation with different object-specific implementations | Each classifier implements predict() |
| Abstraction | Expose essential behavior while hiding implementation details | Model interface defines predict() without requiring callers to know algorithm |

## 2. Inheritance

Inheritance expresses an **is-a** relationship. Every TeachingAssistant is a Person, but not every Person is a TeachingAssistant.

```text
Person (base / parent class)
   |
   +-- Student (derived / child class)
   |
   +-- Teacher (derived / child class)
```

```python
class Person:
    def __init__(self, name):
        self.name = name

    def introduce(self):
        return f"I am {self.name}"

class Student(Person):
    def __init__(self, name, roll_no):
        super().__init__(name)
        self.roll_no = roll_no

    def introduce(self):
        return f"{super().introduce()}, roll no. {self.roll_no}"

student = Student("Harsh", 101)
print(student.introduce())
```

Output: I am Harsh, roll no. 101

- Student(Person): specifies its base class.
- super().__init__(name): invokes the next appropriate initializer in the method resolution order, allowing shared attributes to be initialized.
- self: refers to the current object, not the class.
- Overriding: a child defines its own implementation of an inherited method.
- If a subclass supplies its own __init__, it must explicitly initialize needed base state.
- isinstance(student, Person) is True.

### Types of inheritance

| Type | Structure |
|---|---|
| Single | One parent, one child |
| Multilevel | Person -> Student -> ResearchStudent |
| Hierarchical | Person -> Student, Teacher |
| Multiple | Child inherits from multiple parents |
| Hybrid | Combination |

Python supports multiple inheritance and resolves methods according to the class's method resolution order (MRO). Avoid complicated multiple inheritance until simple designs are comfortable. Prefer composition when an is-a relationship is inappropriate.

## 3. Polymorphism

A common interface can produce different behavior for different object types.

```python
class Circle:
    def area(self):
        return 3.14159 * 2 ** 2

class Rectangle:
    def area(self):
        return 3 * 4

def print_area(shape):
    print(round(shape.area(), 2))

print_area(Circle())     # 12.57
print_area(Rectangle())  # 12
```

Python also supports duck typing: a compatible method matters even if the object does not inherit from a specific base class. Do not mistake defining two methods of the same name with different argument lists for C++-style overloading; a later definition replaces the earlier class binding. Use optional arguments or alternative method names when appropriate.

## 4. Encapsulation

Python conventions differ from C++ access modifiers.

| Form | Meaning |
|---|---|
| self.name | Public attribute |
| self._balance | Non-public by convention; technically accessible |
| self.__balance | Name-mangled attribute; not truly private/security-protected |
| @property | Managed attribute access; getter/setter can validate |

```python
class Score:
    def __init__(self, value):
        self.value = value

    @property
    def value(self):
        return self._value

    @value.setter
    def value(self, new_value):
        if not 0 <= new_value <= 100:
            raise ValueError("Score must be between 0 and 100")
        self._value = new_value

score = Score(82)
score.value = 95
print(score.value)  # 95
```

Encapsulation is about maintaining a valid state, not merely prefixing names with underscores. Use validated methods/properties instead of asking every caller to remember the rules.

## 5. Abstraction (ABC)

An abstract base class can define a required operation. Concrete subclasses implement it.

```python
from abc import ABC, abstractmethod

class Predictor(ABC):
    @abstractmethod
    def predict(self, values):
        """Return a prediction."""

class MeanPredictor(Predictor):
    def predict(self, values):
        if not values:
            raise ValueError("No values supplied")
        return sum(values) / len(values)

model = MeanPredictor()
print(model.predict([10, 20, 30]))  # 20.0
```

Predictor cannot be instantiated while it has unimplemented abstract methods. MeanPredictor is a teaching example, not a trained ML model.

## 6. Composition versus inheritance

Composition creates a **has-a** relationship. A course has students; it is not a student. A pipeline has preprocessing and prediction steps; it is not necessarily a subclass of either.

```python
class Engine:
    def start(self):
        return "Engine started"

class Car:
    def __init__(self):
        self.engine = Engine()

    def start(self):
        return self.engine.start()

print(Car().start())
```

Composition allows independent components to be replaced. Prefer simple relationships; do not use inheritance merely to avoid typing a few lines.

## 7. Instance, class and static methods (interview basics)

```python
class Student:
    school = "Example College"

    def __init__(self, name):
        self.name = name

    def describe(self):
        return self.name

    @classmethod
    def from_text(cls, text):
        return cls(text.strip())

    @staticmethod
    def valid_name(name):
        return bool(name.strip())

print(Student.from_text(" Harsh ").describe())  # Harsh
print(Student.valid_name(" "))                    # False
```

| Method | Automatically receives | Use |
|---|---|---|
| Instance | self | Operate on an object |
| Class | cls | Alternative constructors or class-wide state |
| Static | Neither | Related utility needing neither object nor class |

Avoid mutable shared class attributes for per-object data. Define such lists in __init__.

## 8. Practical lab: mini placement assessment system

Use [day06_practice.py](day06_practice.py). It implements:

- Abstract Assessment with a common score() interface.
- CodingAssessment that scores test results.
- QuizAssessment that scores incorrect/correct responses from counts.
- Candidate that owns a list of assessments (composition).
- A report that calculates and displays scores without needing to know each assessment type.

This is a small learning project, not an actual hiring decision system. No personal data is needed.

### Independent exercises

1. Define Employee and Developer. Override describe() and call super().
2. Add a validated score property (0..100) to an Assessment-like object.
3. Add a PortfolioAssessment subclass to the lab implementing score().
4. Create two Candidate instances. Verify giving one an assessment does not mutate the other.
5. Explain why calling an abstract method on an unimplemented abstract class fails.

## 9. Revision

- Is-a -> inheritance; has-a -> composition.
- Overriding -> derived class replaces inherited behavior.
- super() -> next implementation according to MRO.
- Polymorphism -> same interface, different behavior.
- Abstraction and encapsulation solve different design problems.
- Constructors must establish valid state.
- Test the normal path, invalid values, and independent instances.

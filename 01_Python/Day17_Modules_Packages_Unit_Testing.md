# Day 17 — Python Modules, Packages and Unit Testing

## 1. Why structure code?

A module is a Python file containing definitions and executable statements. A package organizes related modules in an importable namespace. Reusable functions belong outside the command-line script so tests and other applications can import them without running the demo.

```text
01_Python/
  day17_utils.py        -> reusable logic
  day17_practice.py     -> application / demo, imports utilities
  test_day17_utils.py   -> automated tests for both
```

A regular package typically has an __init__.py file; namespace packages can exist without it. The repository's 01_Python directory is a learning folder whose name begins with digits, not a conventional importable package name. Use the provided commands rather than trying to import 01_Python as an identifier.

## 2. Import syntax

```python
import math
from math import sqrt
import numpy as np

print(math.sqrt(25))
print(sqrt(25))
```

- import module: use module.member.
- from module import member: import a named definition into the current namespace.
- as: give an alias for readability or convention.
- Avoid wildcard imports: harder to trace names and conflicts.

Python looks for modules along the import search path. Running a script directly adds its script directory to that path. Avoid naming your file math.py, random.py, unittest.py or numpy.py, which may shadow a library.

## 3. The __name__ guard

```python
def main():
    print("Program started")

if __name__ == "__main__":
    main()
```

When run as a script, __name__ equals "__main__". When imported, it is the module's name. The guard prevents the demo from running automatically when tests import the file. Other top-level statements still execute when a module first imports.

## 4. Packages example (conceptual)

```text
my_project/
  analytics/
    __init__.py
    summary.py
  app.py
  tests/
    test_summary.py
```

From the project root, app.py can use:

```python
from analytics.summary import mean
```

Within a package, explicit relative imports are possible, such as from .summary import mean. Direct execution of a package module is different from running it with python -m package.module. Keep import direction simple; avoid circular dependencies.

## 5. Public contracts and reusable functions

Today's helper accepts a non-empty list or tuple of finite real numbers (not bool). Invalid types raise TypeError; empty, non-finite or unrepresentable values raise ValueError. Annotation alone would not enforce these rules.

The practice app builds a report containing count, arithmetic mean and number of values strictly above the mean. Separate data validation and report generation from printing to make testing easier.

Example input [10, 20, 30] -> count 3, average 20.0, above_average 1.

## 6. Unit testing

A unit test verifies one behavior against an expected result. Think arrange, act, assert.

```python
import unittest
from day17_utils import mean

class TestMean(unittest.TestCase):
    def test_normal_input(self):
        values = [10, 20, 30]
        result = mean(values)
        self.assertAlmostEqual(result, 20)

    def test_empty_input(self):
        with self.assertRaises(ValueError):
            mean([])
```

| Assertion | Purpose |
|---|---|
| assertEqual(a, b) | Exact value comparison |
| assertAlmostEqual(a, b) | Approximate floating-point comparison |
| assertTrue(condition) | Verify a boolean condition |
| assertRaises(ErrorType) | Verify expected exception |
| subTest(...) | Distinguish multiple cases within a test |

Include normal, boundary and invalid values. Passing tests only establish tested behaviors; they do not prove all inputs are correct.

## 7. Execute the practical

From the repository root:

```cmd
python 01_Python/day17_practice.py
python -m unittest discover -s 01_Python -p "test_day17*.py" -v
```

No external dependency needed for the Python practice. The separate ML lab needs NumPy/scikit-learn.

## 8. Independent assignment

1. Create a reusable function for median of a non-empty numeric list without mutating the input.
2. Import it into an application and test odd/even lengths, repeated values and empty input.
3. Add a new report field for number of values below the mean. Test the case where all values equal the mean.
4. Explain why importing the practice module does not execute main.
5. Identify one independently testable function in SentinelAI or Multi-Tenant AI Platform; do not modify production code until the contract and tests are clear.

## 9. Revision questions

- Module vs package?
- Why use the main guard?
- Why is exact equality risky for some floating-point calculations?
- What is the difference between unit and integration testing?
- How do clear input contracts reduce debugging?

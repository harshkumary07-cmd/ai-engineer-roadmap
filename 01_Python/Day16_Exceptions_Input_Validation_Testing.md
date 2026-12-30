# Day 16 — Python Exceptions, Input Validation and Testing

## Learning sequence

Review functions, classes and return values. Then learn how failures are represented, validate inputs, and write automated tests. Finally implement the exercise without looking at the reference.

## 1. Errors and exceptions

An exception is an object representing an error or another exceptional condition that interrupts normal control flow.

| Error | Example |
|---|---|
| SyntaxError | Missing colon after if |
| NameError | Undeclared name |
| TypeError | Adding a string to an int |
| ValueError | int("abc") |
| ZeroDivisionError | 12 / 0 |
| IndexError | Accessing index 9 in a two-element list |
| KeyError | Looking up a missing dictionary key |
| FileNotFoundError | Opening a missing file for reading |

Syntax errors generally prevent parsing; runtime exceptions arise while code is executing. Logic errors can produce incorrect results without raising anything. Tests help catch these.

## 2. try, except, else, finally

```python
try:
    value = int("42")
except ValueError as error:
    print("Invalid integer:", error)
else:
    print("Converted:", value)
finally:
    print("Finished")
```

```text
try -> success -> else -> finally
    -> matching exception -> except -> finally
    -> unhandled exception -> finally -> propagate
```

The else block runs if try completes without an exception; finally executes during ordinary control flow and exception unwinding. Catch specific exceptions. Do not use bare except or silently discard failures.

## 3. Input contracts

An input contract states valid types, ranges and other required properties. A function accepting exam marks should reject invalid data rather than calculate a misleading average.

| Input | Result |
|---|---|
| "85" | 85 |
| " 0 " | 0 |
| "100" | 100 |
| "-1", "101", "3.5", "abc" | InvalidMarkError |
| None, True, numeric objects | TypeError |

Our practice assumes raw input is a string; Python int accepts its usual integer string syntax (including optional signs and underscores). This is not a strict digits-only validator.

```python
class InvalidMarkError(ValueError):
    pass

def parse_mark(raw: str) -> int:
    if not isinstance(raw, str):
        raise TypeError("Expected a string")
    try:
        value = int(raw.strip())
    except ValueError as exc:
        raise InvalidMarkError("Expected a whole number") from exc
    if not 0 <= value <= 100:
        raise InvalidMarkError("Mark outside range")
    return value
```

Type hints communicate expected types but do not enforce them at runtime. raise signals a failure; raise ... from exc preserves the original exception as its cause.

## 4. Why tests matter

A unit test checks a small unit of behavior against an expected outcome. Good tests exercise normal inputs, boundaries and failure paths. Test the contract rather than implementation details.

```python
import unittest

class TestMarks(unittest.TestCase):
    def test_valid(self):
        self.assertEqual(parse_mark("85"), 85)

    def test_invalid(self):
        with self.assertRaises(InvalidMarkError):
            parse_mark("101")
```

The full lab includes seven test methods with subcases. Run them from the repository root:

```bash
python 01_Python/day16_practice.py
python 01_Python/day16_practice.py --test
```

## 5. Engineering connection

A data ingestion service should distinguish a missing file, malformed content and invalid business data. Reject the bad input with a useful error, log sufficient diagnostic information without sensitive values, and avoid returning a fake success. Validate each layer and test boundaries.

## 6. Independent implementation

1. Write a function accepting a string for age, returning an integer in 0..120.
2. Reject invalid inputs using a custom exception subclass.
3. Test both boundaries, an empty string, a negative number and an out-of-range value.
4. Extend the average-marks function with a minimum required number of marks.
5. Explain what happens if a function raises inside a try block.

### Revision

Write four lines in your notebook: exception vs logic error; catch vs raise; input contract; one passing and one failing test case.

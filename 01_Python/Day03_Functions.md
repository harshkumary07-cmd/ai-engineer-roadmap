# Day 03 — Python Functions, Scope and Arguments

**AI Engineer Journey | Harsh Kumar | Python 3**

## 1. What is a function?

A function is a reusable block of code that performs a particular task. It can accept inputs (arguments) and return a result. Functions break larger programs into independently testable parts.

```mermaid
flowchart LR
    A[Arguments] --> B[Function logic]
    B --> C[Return value]
    C --> D[Caller uses result]
```

## 2. Syntax and terminology

```python
def add(a, b):
    result = a + b
    return result

answer = add(10, 20)
print(answer)  # 30
```

| Term | Meaning |
| --- | --- |
| def | Defines a function |
| add | Function name |
| a, b | Parameters in definition |
| 10, 20 | Arguments in call |
| return | Stops function execution and sends value to caller |
| answer | Receives return value |

Function body executes when called, not when the definition is encountered.

## 3. print vs return

```python
def show_sum(a, b):
    print(a + b)

def calculate_sum(a, b):
    return a + b

show_sum(2, 3)
answer = calculate_sum(2, 3)
print(answer * 2)
```

Output is 5 then 10. show_sum prints a value but implicitly returns None. calculate_sum provides a value reusable in another calculation.

## 4. Types of arguments

```python
def greet(name, message="Hello"):
    return f"{message}, {name}"

print(greet("Harsh"))
print(greet("Harsh", "Welcome"))
print(greet(message="Hi", name="Harsh"))
```

| Kind | Example |
| --- | --- |
| Positional | greet("Harsh", "Hello") |
| Default | greet("Harsh") |
| Keyword | greet(name="Harsh", message="Hi") |

A default value is used when the caller omits the argument. Avoid mutable defaults because they are evaluated once at function definition, not on every call.

```python
def append_item(item, items=None):
    if items is None:
        items = []
    items.append(item)
    return items
```

Variable-length arguments are useful later: *args collects extra positional arguments into a tuple; **kwargs collects extra keyword arguments into a dictionary.

## 5. Scope

```python
x = 10

def demo():
    x = 20
    print(x)

demo()
print(x)
```

Output: 20 then 10. The inner x is local, independent of global x. Names are resolved using the relevant local, enclosing, global and built-in scopes (LEGB). Prefer returning values instead of changing globals.

## 6. Python argument passing (important: compare to C++)

Python binds parameter names to the argument objects. This is often called **call by sharing**. Do not describe Python as simply having C++ pass by reference.

```python
def change_number(number):
    number = 100

def change_list(values):
    values[0] = 100

n = 10
nums = [10, 20, 30]

change_number(n)
change_list(nums)

print(n)     # 10
print(nums)  # [100, 20, 30]
```

Rebinding a parameter does not rebind the caller's name. Mutating a shared list changes the object visible to both caller and function.

```text
caller nums ---------+
                      +----> [100, 20, 30]
function values -----+
```

To avoid mutation, copy when necessary or read without modifying:

```python
def changed_copy(values):
    result = values.copy()
    result[0] = 100
    return result
```

This last example requires a nonempty list. A shallow copy costs O(n); it does not recursively copy nested values.

## 7. Returning multiple values

```python
def min_max(a, b):
    if a < b:
        return a, b
    return b, a

smallest, largest = min_max(7, 3)
print(smallest, largest)
```

Python returns a tuple here, which can be unpacked into two names.

## 8. Type hints and docstrings

```python
def celsius_to_fahrenheit(celsius: float) -> float:
    """Convert degrees Celsius to degrees Fahrenheit."""
    return celsius * 9 / 5 + 32
```

Type hints communicate intended types; Python does not automatically enforce them at runtime. Docstrings document behaviour. This style becomes valuable for reusable AI/ML project code.

## 9. Complete mini-example: reusable grade calculation

```python
def calculate_grade(marks):
    if marks >= 90:
        return "A"
    if marks >= 75:
        return "B"
    if marks >= 60:
        return "C"
    if marks >= 40:
        return "D"
    return "Fail"

marks = int(input("Marks: "))

if 0 <= marks <= 100:
    print(calculate_grade(marks))
else:
    print("Invalid marks")
```

Separating computation from input/output lets you test calculate_grade(75) without reading input.

## 10. Entry point

```python
def main():
    print("Run the program")

if __name__ == "__main__":
    main()
```

When the file runs directly, __name__ is "__main__"; when imported, it is the module name. Guard input/printing logic in reusable modules so importing them does not start an interactive program unexpectedly.

## 11. Common mistakes

- Calling a function before it has been defined/executed.
- Forgetting required arguments, parentheses, colons, indentation or return.
- Confusing print with return.
- Rebinding a parameter and expecting the caller's variable to change.
- Mutating a shared list unintentionally.
- Using mutable defaults such as def f(items=[]).
- Shadowing built-ins such as list, sum, max or str.

## 12. Practical assessment

Programs 14–15 use functions for a calculator and student marks summary. Implement independently, test each computation and its edge cases.
Explain how these same habits support later AI/ML workflows: loading data, cleaning, feature construction, training, evaluation and prediction will be separated into small functions.

For now no NumPy, Pandas or ML algorithms are needed. Master the language fundamentals first.

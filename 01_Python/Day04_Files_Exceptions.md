# Day 04 — Python Files, Exceptions and CSV Data

**AI Engineer Journey | Harsh Kumar | Python 3**

Prerequisite: independently implement loops, lists, dictionaries and functions from Days 02–03. If these are weak, spend this block on the earlier tasks before using files.

## 1. Errors and exceptions

A syntax error violates the language grammar. An exception is raised when an operation cannot complete normally during execution. Handle expected exceptions near the operation that may fail; do not suppress all errors.

| Exception | Example |
| --- | --- |
| ValueError | int("abc") |
| ZeroDivisionError | 10 / 0 |
| IndexError | [1,2][5] |
| KeyError | {}["name"] |
| FileNotFoundError | Open a nonexistent file |
| PermissionError | Access to a path is denied |
| TypeError | 1 + "2" |

### try / except / else / finally

```python
try:
    age = int(input("Age: "))
except ValueError:
    print("Enter a whole number.")
else:
    print("Valid number:", age)
finally:
    print("Input attempt finished.")
```

| Block | When it executes |
| --- | --- |
| try | Executes the operation that might fail |
| except | Runs if a matching exception is raised |
| else | Runs if try completed normally |
| finally | Runs when leaving the try statement (including most exception paths) |

Avoid bare except and silently ignoring failures. Avoid treating all failures as the same error.

```python
def safe_divide(a, b):
    if b == 0:
        raise ValueError("Denominator cannot be zero")
    return a / b
```

raise deliberately reports an invalid operation. A caller can catch the specific error and decide how to proceed.

## 2. File handling

A file persists data beyond the program's execution. A text file contains encoded text; a binary file contains bytes.

```mermaid
flowchart LR
    A[Path] --> B[Open with mode]
    B --> C[Read or write]
    C --> D[Close resource]
```

| Mode | Meaning |
| --- | --- |
| r | Read existing text file |
| w | Write text; creates or truncates |
| a | Append text; creates if missing |
| x | Create exclusively; fails if already exists |
| rb | Read bytes |
| wb | Write bytes; creates or truncates |

Always remember w can overwrite existing content. Use a safe temporary directory or a new filename for practice.

### Context manager

```python
from pathlib import Path
from tempfile import TemporaryDirectory

with TemporaryDirectory() as folder:
    file_path = Path(folder) / "practice.txt"

    with file_path.open("w", encoding="utf-8") as file:
        file.write("Python\nML\n")

    with file_path.open("r", encoding="utf-8") as file:
        content = file.read()

    print(content, end="")
```

Output:
```text
Python
ML
```

with ensures the file is closed when leaving its block, even if an exception occurs. TemporaryDirectory cleans the temporary practice files when leaving its block. No files are written to your project folder in this example.

## 3. Reading a file line by line

```python
with open("scores.txt", "r", encoding="utf-8") as file:
    for line in file:
        text = line.strip()
        if text:
            print(text)
```

This is a snippet requiring an existing scores.txt file. Iteration avoids reading the entire file at once. read() returns all remaining text, readline() reads one line, readlines() collects remaining lines into a list.

Use pathlib.Path to construct paths in a platform-friendly manner. Relative paths are resolved from the process's current working directory, not automatically the script location.

## 4. CSV — structured data fundamentals

CSV (comma-separated values) represents tabular records. Headers identify columns, rows hold records. CSV fields may be quoted and contain commas; use the csv module rather than splitting each line manually.

```text
student,score
Harsh,80
Asha,90
Ravi,70
```

```python
import csv
from io import StringIO

data = StringIO("student,score\nHarsh,80\nAsha,90\nRavi,70\n")

reader = csv.DictReader(data)

for row in reader:
    name = row["student"]
    score = int(row["score"])
    print(name, score)
```

DictReader interprets the first row as headers and returns dictionaries. CSV values are text; convert numerical fields before calculation. For real CSV files, open with newline="" and an explicit encoding, e.g. UTF-8.

## 5. Validate before computing

Data preparation must catch missing values, malformed values and out-of-range values. Never silently treat malformed scores as zero.

```python
def parse_score(text):
    try:
        score = int(text)
    except (ValueError, TypeError):
        raise ValueError("Score must be a whole number")

    if not 0 <= score <= 100:
        raise ValueError("Score must be between 0 and 100")

    return score
```

A row might be missing a field, so validate column names and field presence as well. Document assumptions: these exercise marks are whole numbers from 0 through 100.

## 6. Complete mini-project: CSV score report

The accompanying day04_practice.py uses a synthetic CSV in a temporary directory. It:
1. creates sample records (no personal student data);
2. reads and validates all rows;
3. computes count, mean, minimum and maximum;
4. writes a new report file inside the temporary directory;
5. reads back and prints the report.

This connects to ML work: reading rows, recognizing numerical columns, checking data quality, avoiding data corruption and separating reusable logic from I/O.

## 7. Independent exercises

- Rewrite a function that validates one score; test 0, 100, "abc", -1 and 101.
- Write/read temporary text containing three lines; count nonempty lines.
- Read the synthetic marks CSV, calculate mean manually using a loop.
- Add a row with missing or invalid marks; ensure validation reports an error.
- Explain why file I/O, validation and computation should be separate functions.

The script is reference material. Re-implement these operations before marking the block complete.

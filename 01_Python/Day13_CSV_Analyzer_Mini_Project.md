# Day 13 — CSV Report Analyzer CLI (Mini-project)

## 1. Objective

Turn the Day 12 reusable CSV functions into a command-line application. A small, working tool with correct input validation and reproducible tests is more valuable than another unfinished project.

**Dependency:** this application imports analyze(), as_csv() and CSV from 01_Python/day12_practice.py. That file is already part of the Day 12 pack; merge today's files into the existing repository. Python and pandas are required.

```mermaid
flowchart TD
    A[Command line arguments] --> B{Select input}
    B -- Demo --> C[Embedded synthetic CSV]
    B -- File --> D[User CSV path]
    C --> E[Day 12 validation and aggregation]
    D --> E
    E --> F[Print CSV to terminal]
    E --> G[Optional exclusive-create report]
```

## 2. Requirements and input contract

- Accept an input CSV path or embedded demo (exactly one mode).
- Required columns: attempt_id, subject, score.
- IDs are unique, nonempty strings; subject labels are normalized; scores are integer values 0..100 or empty.
- Missing grades count as pending, never failures.
- Report one row per subject: attempts, graded, passes, mean_score and pass_pct.
- Output is CSV to stdout by default; optional output file must not already exist.
- Invalid input prints a concise error to stderr and returns a nonzero exit code.
- No default file writes or external services.

## 3. Run the project from repository root

```cmd
python -m pip install pandas
python 01_Python/day13_practice.py --help
python 01_Python/day13_practice.py --demo
python 01_Python/day13_practice.py --self-test
```

Create a small input file named attempts.csv (your own test, not included in this ZIP):

```csv
attempt_id,subject,score
1,DSA,70
2,SQL,85
3,DSA,90
4,ML,
5,SQL,50
6,DSA,60
```

Then run:

```cmd
python 01_Python/day13_practice.py --input attempts.csv
python 01_Python/day13_practice.py --input attempts.csv --output report.csv
```

Use a fresh destination. Repeating the last command should fail without overwriting the existing report.

Expected demo report (rounded here only for readability):

| subject | attempts | graded | passes | mean_score | pass_pct |
|---|---:|---:|---:|---:|---:|
| DSA | 3 | 3 | 3 | 73.33 | 100 |
| ML | 1 | 0 | 0 | missing | missing |
| SQL | 2 | 2 | 1 | 67.5 | 50 |

## 4. CLI concepts

argparse builds an argument parser and generates usage/help. A mutually exclusive group with required=True ensures at least one and at most one argument from that group. Path from pathlib represents file paths independently of the OS.

```python
import argparse
parser = argparse.ArgumentParser()
group = parser.add_mutually_exclusive_group(required=True)
group.add_argument("--demo", action="store_true")
group.add_argument("--input")
args = parser.parse_args()
```

Return 0 for success; use 1 for expected data/file errors and 2 for parser usage errors. sys.exit(main()) passes the returned code to the shell. Explicit file mode "x" creates a new file and raises FileExistsError if the path already exists.

## 5. Reuse and separation

| Function | Role |
|---|---|
| Day 12 analyze(source) | Load, validate, summarize |
| Day 12 as_csv(summary) | Format report in memory |
| Day 13 write_report(text, output) | Output to stdout or new file |
| Day 13 run_self_tests() | Verify behavior using temporary files |
| Day 13 main(argv) | Parse arguments, choose input, handle errors |

Tests exercise functions rather than depending exclusively on visual output. They run with isolated temporary directories, so they don't touch your repository data.

## 6. Self-test scenarios

- Demo produces the correct subject counts and pass rates.
- Pending score stays missing in the output.
- Malformed/duplicate IDs and invalid scores are rejected.
- A valid empty dataset returns an empty report with headers.
- A report file may be created exactly once.
- An existing report is preserved on a second write attempt.

## 7. Your independent extension

After implementing the CLI yourself, add a "failed" column to the summary (graded-passes). Add a test where score is 0 and one score is missing; zero is a grade, missing isn't. Document what assumptions the report makes. Do not change previous-day reference files without reviewing the diff.

## 8. Interview questions

1. Why use functions instead of one huge main?
2. Why validate before aggregation?
3. Why return a nonzero status on invalid input?
4. Why avoid silently overwriting files?
5. How would you support larger datasets, logging and automated testing?

**Scope:** this is a foundation-level mini-project for demonstrating data I/O, modularity and validation. It is not a production portfolio flagship; you must reproduce and explain the implementation independently before claiming it as your own work.

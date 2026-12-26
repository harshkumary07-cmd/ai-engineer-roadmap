# Day 12 — Reusable CSV Data Analysis

## 1. Why functions matter

A script that works once is useful; a function with a clear input/output contract can be reused, tested and maintained. Today we turn the Day 10–11 pandas concepts into a small reporting pipeline.

```mermaid
flowchart TD
    A[CSV source] --> B[Load + validate schema]
    B --> C[Normalize and validate values]
    C --> D[Aggregate by subject]
    D --> E[Return DataFrame report]
    E --> F[Print or export CSV]
```

Separate input/output from business logic. A data transformation should not silently overwrite a file, and a function should not rely on hidden global input.

## 2. CSV basics

CSV is a text table with a header row and comma-separated fields. Quoted fields may include commas; use a CSV parser rather than splitting blindly on commas. In pandas:

```python
import pandas as pd
df = pd.read_csv("attempts.csv")
```

Pass a file path to read_csv, or a text stream such as io.StringIO when testing without files. A missing input file raises FileNotFoundError, while a completely empty CSV can raise pandas.errors.EmptyDataError.

## 3. Function design (job-oriented)

| Function | Responsibility | Result |
|---|---|---|
| load_attempts(source) | Read CSV and check required columns | Raw DataFrame |
| validate_attempts(raw) | Copy, normalize and validate measurements | Clean DataFrame |
| make_summary(clean) | Produce subject-level report | Summary DataFrame |
| analyze(source) | Orchestrate the three steps | Summary DataFrame |
| main() | Demonstrate with sample input, run checks | Displayed output |

A contract defines valid input, expected output and errors. Use a docstring. Avoid printing from functions that should return data, so the caller decides how to display or store results.

## 4. Dataset and grain

One row per attempt ID; integer score between 0 and 100 or missing (pending).

| attempt_id | subject | score |
|---:|---|---:|
| 1 | DSA | 70 |
| 2 | SQL | 85 |
| 3 | DSA | 90 |
| 4 | ML | missing |
| 5 | SQL | 50 |
| 6 | DSA | 60 |

Training report: exact labels, valid IDs, missing score preserved. This lab rejects duplicate attempt IDs and malformed measurements instead of making a silent repair. Different applications may require a separate quarantine/repair workflow.

## 5. Defensive validation

```python
required = {"attempt_id", "subject", "score"}
missing = required - set(df.columns)
if missing:
    raise ValueError(f"Missing columns: {sorted(missing)}")
```

Read IDs as strings to preserve leading zeros. A missing or duplicate ID is not allowed. Normalize subject with strip and upper; reject empty labels. Convert scores using pd.to_numeric(errors="coerce"), then distinguish genuine missing fields from invalid numeric strings. Range-check scores and reject noninteger values under this exercise's policy.

The validation function makes a copy: callers do not see unexpected mutations.

## 6. Report design

Count attempts including pending; count graded rows using count() (skips NaN); count passes only for score >= 60. Pass rate = passes / graded * 100. If no graded values, return a missing value (NaN or pandas NA), not zero.

```python
df = clean.assign(passed=clean["score"].ge(60).fillna(False))
summary = df.groupby("subject").agg(
    attempts=("attempt_id", "size"),
    graded=("score", "count"),
    passes=("passed", "sum"),
    mean_score=("score", "mean"),
).reset_index()
summary["pass_pct"] = (
    100 * summary["passes"] / summary["graded"].replace(0, float("nan"))
)
```

| subject | attempts | graded | passes | mean_score | pass_pct |
|---|---:|---:|---:|---:|---:|
| DSA | 3 | 3 | 3 | 73.333 | 100 |
| ML | 1 | 0 | 0 | NaN | NaN |
| SQL | 2 | 2 | 1 | 67.5 | 50 |

## 7. Export and test

```python
from io import StringIO
buffer = StringIO()
summary.to_csv(buffer, index=False, na_rep="")
print(buffer.getvalue())
```

For an actual new CSV file, use summary.to_csv("report.csv", index=False) only after deciding which destination is safe. It overwrites an existing destination by default. The reference lab uses in-memory streams, so no user files are overwritten.

Test:
- expected columns and record count,
- valid grouped summary,
- missing grades,
- duplicate IDs,
- invalid text and out-of-range scores,
- a valid header with zero rows,
- a malformed schema.

## 8. Independent mini assignment

Write the loader and report function yourself. Test with a second dataset containing one subject with all pending scores, and explain why an undefined pass rate is not a failure rate. Add a new "failed" column = graded-passes; then export an in-memory CSV and read it back.

**Interview rule:** small functions, explicit contracts, predictable errors, independent tests and no implicit side effects. Tomorrow this becomes a CLI mini-project.

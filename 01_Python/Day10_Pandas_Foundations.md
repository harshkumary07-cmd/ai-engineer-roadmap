# Day 10 — Pandas Foundations

## 1. Definition and purpose

Pandas is a Python library for loading, organizing, exploring, cleaning and analyzing labeled tabular data. It is a common bridge between raw data and ML-ready numerical features.

NumPy gives fast numerical arrays; pandas adds labels, mixed column types, and tabular operations.

```text
CSV / database → DataFrame → inspect → select/filter → summarize → prepare features
```

Install inside your project's active virtual environment:

```bash
python -m pip install pandas
```

## 2. Series and DataFrame

- **Series:** one-dimensional labeled array, often one column.
- **DataFrame:** two-dimensional table of rows and named columns; different columns can have different data types.
- **Index:** labels used to identify rows, not necessarily their integer positions.

```python
import pandas as pd

scores = pd.Series([70, 85, 92], index=["A", "B", "C"], name="score")
print(scores.loc["B"])  # 85
print(scores.iloc[1])   # 85

df = pd.DataFrame({
    "student": ["A", "B", "C"],
    "hours": [2, 4, 6],
    "score": [70, 85, 92]
})
print(df)
```

| index | student | hours | score |
|---:|---|---:|---:|
| 0 | A | 2 | 70 |
| 1 | B | 4 | 85 |
| 2 | C | 6 | 92 |

## 3. Create, load and inspect data

```python
from io import StringIO
import pandas as pd

csv = """student,hours,score
A,2,70
B,4,85
C,6,92
"""
df = pd.read_csv(StringIO(csv))
print(df.head())
print(df.shape)       # (3, 3)
print(df.columns)
print(df.dtypes)
df.info()
print(df.describe())
```

For a real file: `df = pd.read_csv("students.csv")`. Verify that the path exists and inspect the parsed columns. CSV is a text format, not an ML model.

| Operation | Purpose |
|---|---|
| head(n), tail(n) | First/last rows |
| shape | Tuple of row and column count |
| columns, index | Labels |
| dtypes | Data types per column |
| info() | Summary including non-null counts |
| describe() | Descriptive statistics (numeric default) |
| isna().sum() | Missing count per column |
| duplicated().sum() | Number of duplicate rows beyond the first |

## 4. Selecting rows and columns

```python
print(df["score"])                 # Series
print(df[["hours", "score"]])      # DataFrame
print(df.loc[0:1, ["hours", "score"]])  # Label-based, end included here
print(df.iloc[0:2, 1:3])           # Position-based, end excluded
```

Remember: loc is label-based; iloc is integer-position based. The default index happens to be 0,1,2, but index labels can differ.

```python
indexed = df.set_index("student")
print(indexed.loc["B", "score"])   # 85
print(indexed.iloc[1, 1])          # 85
```

## 5. Boolean filters

```python
qualified = df.loc[(df["hours"] >= 4) & (df["score"] >= 80)]
print(qualified)
```

Use & (and), | (or), and ~ (not) with parentheses around comparisons. Python and/or normally expects scalar truth values, not a Series of Booleans.

## 6. Create columns and sort

```python
df = df.assign(passed=df["score"] >= 80)
df["score_fraction"] = df["score"] / 100
print(df.sort_values("score", ascending=False))
print(df["score"].mean())  # 82.333...
```

To update selected cells, do it in one indexed assignment:

```python
df.loc[df["student"] == "A", "hours"] = 3
```

Avoid chained indexing such as df[mask]["hours"] = 3. To create an independent subset for editing, explicitly call .copy().

## 7. Missing values and types

Missing entries can appear as NaN, None, or pandas NA depending on dtype. Detect using isna()/notna(), not equality with NaN. Do not blindly fill missing data before a train/test split. Tomorrow we will practice cleaning and training-only imputation.

```python
print(df.isna().sum())
```

A string column containing numbers may need explicit conversion using pd.to_numeric; check unexpected data rather than silently ignoring every error.

## 8. ML feature/target connection

```python
X = df[["hours"]]  # DataFrame, shape (3,1)
y = df["score"]    # Series, shape (3,)
```

Features = model inputs. Target = expected output. Never include the target or future information as an input feature.

## 9. Practical assignment

Use day10_practice.py after attempting these tasks yourself:

1. Load the embedded synthetic CSV and predict shape and columns.
2. Select the hours column as both Series and DataFrame; explain shape.
3. Filter score >= 80 and hours >= 4.
4. Add a Boolean passed column; count True values.
5. Sort scores descending; determine mean.
6. Split feature and target columns, preserving shape.
7. Identify missing values in a separate tiny example; do not fill them yet.

## 10. Mini revision

- What does a DataFrame contain that a NumPy array does not?
- Difference between df["hours"] and df[["hours"]]?
- When does a loc slice include the final label?
- Why do Boolean filters require parentheses?
- What is a target leakage example?
- What does .copy() achieve?

**Memory rule:** Load → inspect → select → filter → transform → validate.

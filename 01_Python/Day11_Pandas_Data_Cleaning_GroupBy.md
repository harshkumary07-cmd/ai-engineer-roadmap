# Day 11 — Pandas Data Cleaning and GroupBy

## 1. What is data cleaning?

Data cleaning identifies and handles incomplete, inconsistent, invalid or duplicate entries so data is suitable for analysis. A missing number is not automatically zero. A repeated customer ID is not automatically a duplicate transaction. Decide the meaning and grain of each row before modifying data.

```text
Load → inspect schema → normalize labels/types → validate ranges
     → identify duplicates → handle missing data → summarize → verify
```

For ML, split into train/validation/test before fitting imputers or other learned transformations. Fixed domain rules may be applied consistently, but never learn statistics from held-out data.

## 2. Inspect and diagnose

```python
import pandas as pd
df = pd.read_csv("data.csv")
print(df.shape)
print(df.dtypes)
print(df.isna().sum())
print(df.duplicated().sum())
print(df.describe(include="all"))
```

| Issue | Detection | Possible treatment |
|---|---|---|
| Missing field | isna(), notna() | Keep, exclude, impute using justified rule |
| Duplicate rows | duplicated(), subset= | Drop only if same logical record |
| Invalid string numeric field | pd.to_numeric(..., errors="coerce") | Review conversions; flag and fix |
| Inconsistent labels | value_counts(dropna=False) | Strip whitespace, normalize casing |
| Out-of-range value | Boolean mask | Investigate, correct or flag |

## 3. Worked example: assessment attempts

Each attempt_id identifies one attempt in a synthetic table. Row 2 appears twice (an exact duplicate); row 3 is a legitimate separate attempt, even if its subject matches another student's attempt.

| attempt_id | student | subject | hours | score |
|---:|---|---|---|---|
| 1 | Asha | DSA | 2 | 70 |
| 2 | Ravi | SQL | 4 | 85 |
| 2 | Ravi | SQL | 4 | 85 |
| 3 | Asha | " dsa " | missing | 90 |
| 4 | Neha | ML | bad | missing |
| 5 | Ravi | SQL | 5 | 110 |
| 6 | Neha | DSA | 3 | 60 |

Normalize subject with .str.strip().str.upper(). Convert hours and score to numeric with coercion, recording newly invalid values. Scores belong in [0,100]; hours must be nonnegative. Set invalid measurements to missing for review rather than pretending they are correct. Drop exact repeated rows, then check whether duplicate attempt IDs conflict. A duplicate ID alone does not tell you which record to keep.

```python
df["subject"] = df["subject"].str.strip().str.upper()
df["hours"] = pd.to_numeric(df["hours"], errors="coerce")
df["score"] = pd.to_numeric(df["score"], errors="coerce")
df.loc[~df["score"].between(0, 100) & df["score"].notna(), "score"] = float("nan")
df = df.drop_duplicates()
```

The lab reports issues and applies strict conflict detection after dropping exact raw duplicates.

## 4. Missing data

Common options:

- Leave missing if the downstream operation handles it.
- dropna(subset=[...]) when observations cannot be used and the loss of data is justified.
- fillna(value) when the value has a valid meaning.
- Mean/median/mode imputation when appropriate, fitted on training data only.

```python
train_median = X_train["hours"].median()
X_train = X_train.assign(hours=X_train["hours"].fillna(train_median))
X_test = X_test.assign(hours=X_test["hours"].fillna(train_median))
```

Why median? More robust against extreme observations than mean. It is not always best. If the training column is entirely missing, the median is NaN: stop and define a fallback policy. A missing target usually cannot be treated as an ordinary training label. Never fill targets using test information.

## 5. GroupBy — split, apply, combine

GroupBy divides rows into groups by a key, computes a function in each group and combines the results.

```python
summary = (
    df.groupby("subject", dropna=False)
      .agg(
          attempts=("attempt_id", "size"),
          graded=("score", "count"),
          mean_score=("score", "mean"),
          total_hours=("hours", lambda s: s.sum(min_count=1))
      )
      .reset_index()
)
```

size counts all rows; count skips missing values. mean skips NaN by default. sum(min_count=1) returns NaN if there is no valid value, unlike a default sum that may return zero.

Expected after cleaning:

| subject | attempts | graded | mean_score | total_hours |
|---|---:|---:|---:|---:|
| DSA | 3 | 3 | 73.333... | 5 |
| ML | 1 | 0 | NaN | NaN |
| SQL | 2 | 1 | 85 | 9 |

### Filtering versus grouping

Selecting rows changes which observations enter an aggregation. Example:

```python
strong = df.loc[df["score"] >= 80]
print(strong.groupby("subject").size())
```

This counts strong graded attempts by subject. It will omit groups without strong scores. If a report must include every subject, aggregate a Boolean flag instead.

## 6. Practical assignment

Before opening the reference code, reproduce the dataset with a DataFrame. Then:

1. Identify the exact duplicate and malformed fields.
2. Normalize labels and convert numerics, keeping track of conversion failures.
3. Verify that the raw frame has seven rows and the cleaned frame six.
4. Produce the grouped report and compare with the table.
5. Compute the total number of graded attempts and explain why not all six are graded.
6. Fit median imputation on training values [2, missing, 6], then transform test [missing, 100]. Explain why the missing test value becomes 4, not a statistic involving 100.
7. Add conflicting attempt IDs and verify that the cleaner rejects them.

## 7. Interview recall

- Difference between count and size?
- What happens to missing group keys by default? (They are dropped; dropna=False retains them.)
- Why avoid dropping all rows with any missing value?
- Why not fill missing targets arbitrarily?
- How can duplicate detection depend on row grain?
- Why learn imputation values on training data only?

**Memory rule:** diagnose → define row grain → clean → verify → summarize. Never silently discard ambiguity.

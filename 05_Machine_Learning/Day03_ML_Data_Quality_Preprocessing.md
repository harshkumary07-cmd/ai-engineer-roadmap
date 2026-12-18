# Day 03 — Machine Learning: Data Quality and Preprocessing

**AI Engineer Journey | Harsh Kumar | Python 3**

Prerequisite: Day 01 ML introduction, Day 02 features/targets, basic Python dictionaries, loops and functions.

## 1. Why preprocessing is necessary

Raw data can contain malformed values, missing fields, inconsistent units, duplicates and other issues. Data preprocessing prepares records for model use while preserving the intended task and avoiding data leakage.

Processing is not a blind recipe. Choose rules from the problem's domain, document assumptions, and measure how many records are affected.

```mermaid
flowchart TD
    A[Raw records] --> B[Check schema and data types]
    B --> C[Check missing or invalid values]
    C --> D[Review duplicates and related records]
    D --> E[Split without leakage]
    E --> F[Fit learned preprocessing on training only]
    F --> G[Transform train and held-out records]
    G --> H[Fit model and evaluate]
```

Deterministic row-level validity checks may happen before splitting if defined independently of evaluation. Any rule learned from the population (imputation, scaling, feature selection) must be fitted using training data only. Group or time splits require domain-aware handling.

## 2. Common data problems

| Issue | Example | Possible response |
| --- | --- | --- |
| Missing value | Blank study hours | Flag; impute using a train-only statistic if justified, or reject |
| Type mismatch | "abc" for hours | Parse carefully; reject and log |
| Out-of-range value | 30 hours in one day | Validate documented domain |
| Duplicate record | Same row ID and same values | Deduplicate only if truly redundant |
| Conflicting record | Same ID, different labels | Review rather than selecting arbitrarily |
| Inconsistent units | Hours mixed with minutes | Convert explicitly |
| Invalid label | "maybe" for required binary label | Reject or request correction |
| Outlier | Very high but plausible value | Investigate; do not automatically delete |

An outlier is an unusually extreme observation, not necessarily an error. A missing value is not automatically zero.

## 3. Missing data

Common policies:
- Reject a record when required fields are absent and rejection is acceptable.
- Impute using a training-set median/mean for numerical values if justified.
- Use an explicit missing-category indicator for certain categorical fields.
- Some models can handle missing values directly.

Deleting records can bias results when missingness relates to the target. Imputation does not recreate unknown ground truth; it introduces an approximation.

### Train-only imputation example

```python
from statistics import median

training_values = [2.0, 4.0, 6.0]
held_out_values = [None, 100.0]

replacement = median(training_values)
clean_test = [
    replacement if value is None else value
    for value in held_out_values
]

print(replacement)  # 4.0
print(clean_test)   # [4.0, 100.0]
```

Do not use held-out records to determine replacement. Do not replace a missing test label merely to calculate performance.

## 4. Scaling numerical features (conceptual)

Different numerical features can have different units and scales.

### Min-max scaling

For training minimum a and maximum b:

`scaled = (x - a) / (b - a)`

If b=a the feature is constant; handle explicitly to avoid division by zero. Held-out values can transform outside [0,1] if beyond the training range.

Example: training values 10,20,30 produce scaled values 0,0.5,1.

### Standardization

`z = (x - mean) / standard_deviation`

Mean and standard deviation must be fitted on the training split. Constant features require a zero-variance policy. Not all models require scaling; distance-based and many gradient-based methods often benefit.

Do not fit scaling using all rows and then split. That leaks information from the held-out distribution.

## 5. Categorical data

Nominal categories have no intrinsic numerical order: for example city or department. Assigning arbitrary numbers as if they were distances may mislead some models.

One-hot encoding creates a binary column for each category learned during training; define how unknown categories at prediction time are handled.

```text
department     CSE  ECE  ME
CSE             1    0   0
ECE             0    1   0
ME              0    0   1
```

Ordinal categories may have a meaningful order, e.g. low/medium/high. Encoding needs a documented mapping.

## 6. Duplicates and data leakage

Rows with matching feature values are not necessarily duplicates. They can represent different people or devices. If a repeated observation is truly duplicated, deduplicate carefully. If multiple valid observations belong to the same person/device, group them when splitting where appropriate. For time-dependent tasks, respect chronological ordering.

Data leakage means training or model selection gains information prohibited by the intended prediction/evaluation setting. Examples include future values, target-derived features, and preprocessing fitted using test data.

## 7. Practical lab — validate fictional study records

Dataset schema:

| Column | Rule |
| --- | --- |
| id | Positive integer, unique within this exercise |
| hours | Finite number between 0 and 24 for one day |
| questions | Nonnegative integer |
| passed | Binary target 0 or 1, already observed historically |

Raw source values are strings, like CSV fields. The script checks domain rules, reports invalid rows, skips identical duplicate IDs, and refuses conflicting duplicate IDs rather than silently choosing one. This is an explicit teaching policy, not a general rule for real educational data.

Run:
```cmd
python 05_Machine_Learning/day03_ml_practice.py
```

Example input summary:
```text
8 raw records
3 accepted
1 identical duplicate
4 rejected (missing, out of range, negative count, malformed label)
```

The code creates a new cleaned list, leaving source rows unchanged. It separates clean X and y but does not train a model, impute values or claim improved accuracy.

## 8. Independent practice

1. Trace one record through validation: which conversion happens first?
2. Add a row with a missing label and ensure it is rejected.
3. Add a duplicate ID with conflicting values and explain why the lab refuses it.
4. Implement a simple missing-value detector and a train-only median replacement.
5. Explain why scaling a full dataset before splitting is incorrect.
6. Identify which features are categorical and which are numerical in a different dataset.

## 9. Revision

Validation checks input assumptions; preprocessing transforms data for the model. Keep reusable checks separate from learned transformations. Record dropped/rejected rows, avoid changing source data silently, and fit learned preprocessing only on training data.

Next: Day 04 train/validation/test, baseline and evaluation.

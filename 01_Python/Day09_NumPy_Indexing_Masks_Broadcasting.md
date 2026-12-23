# Day 09 — NumPy Indexing, Masks and Broadcasting

## 1. Prerequisite

Recall ndarray, dtype, shape, ndim, axis, broadcasting and dot product. Install NumPy in your active project environment once with `python -m pip install numpy`.

## 2. Slicing and selection

```python
import numpy as np
X = np.array([[2, 10, 85], [4, 15, 90], [6, 20, 95]])
print(X[1, 2])    # 90
print(X[:, 1])    # [10 15 20]
print(X[:2, :2])  # first two rows and columns
print(X[-1])      # last row
```

A basic slice usually shares memory; assigning through it can change the original. Fancy indexing and Boolean masks create copies. Explicit `.copy()` is useful when modifying a subset independently.

## 3. Boolean masks

A mask is an array of Boolean values identifying elements or rows that meet a condition.

```python
mask = (X[:, 0] >= 4) & (X[:, 2] >= 90)
print(X[mask])
```

Output: rows [4,15,90] and [6,20,95]. Use & for elementwise AND and | for OR, with parentheses around comparisons. Python and/or do not perform array elementwise logic.

## 4. Broadcasting

Shapes align from the right. Dimensions must be equal or one must be 1 (missing dimensions behave as 1). Shapes (3,3) and (3,) broadcast across rows; to add a different scalar to each row, reshape the row offsets to (3,1).

```text
X:       (3, 3)  rows × features
offset:     (3,) per-feature offset
X+offset: (3, 3)

row offset: (3, 1)
X+offset:   (3, 3)
```

Shape (3,3) and (2,) fails. Never assume matrix multiplication and broadcasting are interchangeable.

## 5. Missing values and aggregation

In a float array, np.isnan checks for NaN. np.nanmean ignores NaNs, but all-missing columns need deliberate handling. Do not silently treat every missing value as zero.

Preprocessing in the lab uses only training rows to learn column means; test rows are transformed using those training means. Reject all-missing training columns rather than inventing a value. Treat other non-finite values explicitly.

## 6. Practice

1. Select the last two rows and first column.
2. Filter rows with two conditions.
3. Add a vector of feature offsets.
4. Add one offset per row using reshape.
5. Predict the difference between modifying a slice and a copy.
6. Impute missing values using training-only means, without changing original data.
7. Explain why fitting means on the entire dataset leaks information.

Run `python day09_practice.py` after attempting. Synthetic data only.

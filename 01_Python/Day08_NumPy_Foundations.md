# Day 08 — NumPy Foundations for AI/ML

## 1. Why NumPy?

NumPy is a Python library for efficient numerical computation on multidimensional arrays. It is widely used in scientific computing and data processing. Its main object, ndarray, has a shape and dtype; unlike a general Python list, elements share a dtype.

Install in the active project environment: `python -m pip install numpy`. Import with `import numpy as np`. Do not install on every run.

## 2. Array creation and inspection

```python
import numpy as np
a = np.array([10, 20, 30], dtype=np.float64)
m = np.array([[1, 2, 3], [4, 5, 6]])
print(a.shape)  # (3,)
print(m.shape)  # (2, 3)
print(m.ndim)   # 2
print(m.size)   # 6
print(m.dtype)  # integer dtype (platform-dependent width)
```

| Operation | Purpose |
|---|---|
| np.array(data) | Create from sequence |
| np.zeros((2,3)) | 2×3 zeros |
| np.ones((2,3)) | 2×3 ones |
| np.arange(0,10,2) | [0,2,4,6,8] |
| np.linspace(0,1,5) | 5 equally spaced values including endpoints |
| .reshape(r,c) | Change shape while preserving element count |

## 3. Indexing and slicing

`m[0,1]` gives 2; `m[:,1]` gives the second column; `m[1,:]` gives the second row. Basic slicing usually returns a view; `copy()` creates an independent copy. Boolean masks produce a new array.

```python
x = np.array([5, 8, 3, 10])
print(x[x >= 8])  # [8 10]
```

## 4. Vectorized arithmetic

```python
x = np.array([1, 2, 3])
y = np.array([10, 20, 30])
print(x + y)   # [11 22 33]
print(x * y)   # [10 40 90] elementwise
print(x @ y)   # 140 dot product
print(x * 2)   # [2 4 6] scalar broadcasting
```

Broadcasting compares dimensions from the right: each pair must match or one must be 1 (or a dimension is absent). Do not assume incompatible shapes magically align.

## 5. Axes and aggregation

For m of shape (2,3), axis=0 collapses rows and yields one result per column; axis=1 collapses columns and yields one result per row.

| Expression | Result for [[1,2,3],[4,5,6]] |
|---|---|
| m.sum() | 21 |
| m.sum(axis=0) | [5,7,9] |
| m.sum(axis=1) | [6,15] |
| m.mean(axis=0) | [2.5,3.5,4.5] |

`np.std` defaults to population standard deviation (ddof=0). Use ddof=1 for sample variance/standard deviation when appropriate and at least two observations.

## 6. Practical data example

Synthetic student features: study hours, practice count, attendance. Rows = observations; columns = features. Compute means, filter by attendance, and standardize using training-only mean/std. For zero-variance columns, use scale 1 to prevent division by zero; distinguish this convention from learning statistics from test data.

## 7. Independent tasks

1. Create a 3×3 array of nine numbers; report shape and diagonals.
2. Calculate per-row totals and per-column means.
3. Filter values above a threshold without a Python loop.
4. Predict the output of view assignment vs copy assignment.
5. Explain elementwise multiplication vs dot product.
6. Implement train-only standardization on one constant column and one varying column.

Run the reference lab only after attempting the first four tasks: `python day08_practice.py`.

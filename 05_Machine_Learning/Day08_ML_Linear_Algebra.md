# Day 08 — Linear Algebra Foundations for Machine Learning

## 1. Why it matters

ML models frequently organize observations into matrices of numbers and combine features using weights. Learn the shapes and calculation first; do not memorize library calls without understanding their output.

| Term | Definition | Example |
|---|---|---|
| Scalar | One numerical value | 3 |
| Vector | Ordered collection of numbers | [2, 4, 6] |
| Matrix | Rectangular array | [[1,2],[3,4]] |
| Tensor | Multi-dimensional array in this introductory computational context | Image batch with shape (N,H,W,C) |

## 2. Vectors

Addition combines corresponding components: [1,2]+[3,4]=[4,6]. Scalar multiplication: 3[1,2]=[3,6]. Vectors must have compatible dimensions for the intended operation.

Euclidean norm: ||x|| = sqrt(sum(x_i²)). For [3,4], norm=5.

### Dot product

x·w = sum(x_i w_i). For x=[2,3] and w=[4,5], result is 2×4 + 3×5 = 23. A dot product yields a scalar, not a vector.

## 3. Matrices and shape

Rows are samples and columns are features in the common tabular ML convention.

```text
        Hours  Practice
X = [     2        3    ]   (3 samples × 2 features)
    [     4        5    ]
    [     6        7    ]

w = [4,5]                   (2 weights)
b = 1                       (scalar bias)
prediction = Xw + b
           = [24,42,60]    (3 predictions)
```

For matrices A(m×n) and B(n×k), the product AB has shape m×k. The inner dimensions must agree. Transpose interchanges rows and columns. NumPy `A * B` is elementwise multiplication when shapes are compatible; `A @ B` is matrix multiplication.

## 4. Linear model intuition

y_hat = w1*x1 + w2*x2 + ... + b.

Weights express how features contribute to a prediction; bias shifts the output. In later sessions we will fit these parameters on training data by minimizing a suitable loss. The toy weights here are chosen, not trained, so this is not a fitted model and the predictions do not represent actual student scores.

Example above with true labels [25,40,62] gives residuals y−prediction = [1,−2,2]. Mean absolute error (MAE) = (1+2+2)/3 = 5/3. Mean squared error (MSE) = (1+4+4)/3 = 3. Neither is a reliable real-world performance estimate from three toy examples.

## 5. Prerequisite recall

- Explain separate training/validation/testing and why test data should not inform preprocessing.
- Calculate mean, variance, conditional probability and Bayes' rule with small numbers.
- Identify features, target and units before designing a model.

## 6. Independent tasks

1. Dot product of [3,5,2] and [2,1,4].
2. Euclidean norm of [5,12].
3. Find the output shape of (4,3) @ (3,2).
4. For X=[[1,2],[3,4]], w=[2,3], bias=1, compute prediction vector.
5. With true labels [10,20], compute residuals and MAE for your predictions.
6. Explain why learned weights require a training procedure, and why evaluation uses unseen data.

Run `python day08_ml_linear_algebra.py` after doing the calculations independently. This reference uses Python standard library so it can be compared directly with the NumPy lab.

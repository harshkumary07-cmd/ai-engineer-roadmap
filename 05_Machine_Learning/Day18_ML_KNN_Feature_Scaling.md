# Day 18 — K-Nearest Neighbors

## 1. Definition

KNN is a supervised, non-parametric, instance-based learning algorithm. For classification, it predicts a class using labels of the K closest training examples; for regression, it commonly averages their target values. It is called lazy learning because it stores training examples rather than fitting a parametric decision function; implementations may build search indexes.

## 2. Distance

For feature vectors A=(a1,a2) and B=(b1,b2):

- Euclidean distance: sqrt((a1-b1)^2 + (a2-b2)^2).
- Manhattan distance: |a1-b1| + |a2-b2|.
- Minkowski distance generalizes these with a positive exponent p >= 1.

For nearest-neighbor ordering, squared Euclidean distance gives the same ordering as Euclidean distance, so the square root can be skipped.

Worked example: A=(1,2), B=(4,6). Euclidean = sqrt(9+16)=5. Manhattan = 3+4=7.

## 3. Classification procedure

```text
training features + labels
             |
query -> calculate distances -> select K closest -> vote -> predicted class
```

Training points: (0,0): class 0; (1,0): class 0; (3,3): class 1; (4,4): class 1. Query=(0.8,0.1).

| Point | Squared distance | Label |
|---|---:|---:|
| (0,0) | 0.65 | 0 |
| (1,0) | 0.05 | 0 |
| (3,3) | 13.25 | 1 |
| (4,4) | 25.45 | 1 |

For K=3, nearest labels 0,0,1 -> class 0. A small K creates a more local decision rule; a large K creates a smoother decision rule.

Uniform voting weights each neighbor equally. Distance-weighted voting gives closer examples greater influence; zero-distance cases need deliberate handling. Our exercise uses uniform votes and smaller label for a class-vote tie, with training index breaking distance ties. Library neighbor selection can differ when distances tie at the K boundary.

## 4. Why scaling matters

A feature measured in thousands can dominate distances relative to a feature measured in single units. That is a numerical artifact when both features should influence similarity.

Standardization:
```text
z = (x - training_mean) / training_standard_deviation
```

StandardScaler fits statistics on training data only, then applies them to validation and test. Constant features receive a safe scale in the library. Scaling does not guarantee better performance: compare alternatives with validation.

## 5. Choosing K

| K | Typical behavior |
|---|---|
| 1 | Very local; sensitive to noise, lower bias and higher variance |
| Moderate | Can balance bias and variance |
| Very large | May underfit; decisions can approach majority class |

K must be an integer in [1, number of training examples]. Odd K reduces vote ties for unweighted binary classification, but does not remove distance ties or all multiclass ties.

Use validation accuracy or another preselected objective to choose K. Tune only on validation; report held-out test once. If classes are imbalanced, use appropriate metrics beyond accuracy.

## 6. Complexity

For n training examples of d features, computing brute-force query distances costs O(nd). Sorting all distances adds O(n log n); voting is O(K). The educational implementation uses full sort. Stored data uses O(nd) space, with O(n) additional distances/indices for each query. Tree indexes and partial selection can improve some workloads, but high-dimensional features often make neighbor search harder.

## 7. Lab

```cmd
python -m pip install numpy scikit-learn
python 05_Machine_Learning/day18_ml_knn.py
```

- Generate 600 synthetic points; second feature is scaled by 100 to simulate different units.
- Split training 360, validation 120, test 120.
- Compare scaled and unscaled validation performance for K=1,3,5,9,15.
- Select K from the scaled candidates by validation accuracy, tie-break smaller K.
- Evaluate the selected model and training-majority baseline on held-out test.
- Verify predictions against the manual Euclidean KNN on this dataset.

The reference does not tune using the test set. Its results are synthetic, not evidence of real performance.

## 8. Interview questions and independent tasks

1. Calculate Euclidean and Manhattan distance between (2,1) and (5,5).
2. Compute K=3 voting for a small set of points by hand.
3. Explain why K=1 may overfit and why scaling affects KNN more than a threshold tree split.
4. Write your own KNN without scikit-learn; include an invalid K test.
5. Compare logistic regression (learned coefficients, faster prediction in many cases) with KNN (instance-based, potentially costly prediction).
6. Explain why choosing K by test accuracy causes leakage into model selection.

Record the actual validation and test output, not an imagined accuracy percentage.

# Day 15 — Binary Classification and Logistic Regression Intuition

## 1. Regression versus classification

Supervised learning learns from labeled examples. Regression predicts a numerical target, while classification predicts a categorical target. Binary classification has two classes. Examples: spam/not spam, component fault/no fault, and approved/rejected labels when a valid responsible dataset and evaluation policy exist.

| Task | Target | Example model | Suitable metric |
|---|---|---|---|
| Regression | Continuous number | Linear regression | MAE/RMSE |
| Binary classification | 0 or 1 | Logistic regression | Precision/recall/F1 |
| Multiclass classification | More than two categories | Multiclass classifier | Per-class and aggregated metrics |

## 2. Logistic regression

Despite its name, logistic regression is a classification model. It learns a linear score z=w*x+b (or a dot product for multiple features) and maps it to a value between 0 and 1 through the sigmoid.

sigmoid(z) = 1/(1+exp(-z))

| z | Sigmoid (approximately) |
|---:|---:|
| -2 | 0.119 |
| 0 | 0.500 |
| 2 | 0.881 |

For a simple binary decision at threshold 0.5, larger modeled probability corresponds to class 1. Different thresholds trade off false positives and false negatives. A probability from a model is not automatically well calibrated; validate calibration if using it as a probability estimate.

Training typically minimizes log loss (cross-entropy), often with regularization. For one example with label y and modeled probability p, loss = -[y*log(p)+(1-y)*log(1-p)]. Confident wrong predictions receive large loss. Detailed optimization comes later.

## 3. Correct classification workflow

```mermaid
flowchart TD
    A[Define positive class and features] --> B[Split data by deployment scenario]
    B --> C[Fit scaler and classifier on training data]
    B --> D[Fit majority baseline on train]
    C --> E[Predict held-out labels and probabilities]
    D --> E
    E --> F[Confusion matrix and metrics]
    F --> G[Report limitations]
```

Stratification preserves approximate class proportions across independent random partitions. It is not a substitute for group-aware or chronological split when observations are dependent. Use validation data for threshold tuning; final test must remain separate.

## 4. Confusion matrix

Suppose 10 test observations, with class 1 as positive:

| Actual / predicted | Predicted 0 | Predicted 1 |
|---|---:|---:|
| Actual 0 | TN=4 | FP=1 |
| Actual 1 | FN=2 | TP=3 |

- Accuracy = (TP+TN)/(TP+TN+FP+FN) = 7/10 = 0.7
- Precision = TP/(TP+FP) = 3/4 = 0.75
- Recall = TP/(TP+FN) = 3/5 = 0.6
- F1 = 2*precision*recall/(precision+recall) = 2/3 ≈ 0.667

Precision: among predicted positives, how many are actually positive? Recall: among actual positives, how many did we detect? If no predicted positives, precision has a zero denominator; document reporting policy. The script uses zero_division=0 for reproducibility, not a claim that undefined precision is mathematically zero.

Accuracy alone is misleading in imbalanced data. Example: 95 normal and 5 faulty samples; predicting all normal yields 95% accuracy and zero recall for faults.

## 5. Lab

The script generates 40 fictional two-feature observations with deterministic labels and deliberately flips two labels to illustrate noise. It splits rows into 30 training and 10 test observations with stratification and fixed seed. It fits StandardScaler + LogisticRegression on training rows, fits a majority-class DummyClassifier on training labels, and evaluates both on identical test rows. StandardScaler uses training means and scales so held-out data do not influence preprocessing.

```cmd
python -m pip install numpy scikit-learn
python 05_Machine_Learning/day15_ml_classification.py
```

It verifies train/test row separation, scaling statistics, probability range and sum, confusion matrix totals and manual metric equations. The dataset is synthetic. A high result does not establish real-world usefulness.

## 6. Interview and implementation assignments

1. Calculate accuracy, precision, recall and F1 manually from the confusion matrix.
2. Explain why 95% majority-class accuracy can be useless.
3. Trace one sigmoid value at z=0.
4. Reproduce the pipeline independently and describe the baseline.
5. Explain why scaling must fit on train only.
6. Change a threshold on an independent validation exercise; do not optimize against the final test.
7. Connect this to DriveGuard or SentinelAI: define what a positive label would mean, which errors matter and why grouped or temporal validation may be needed. This is conceptual, not evidence that either project has a validated classifier.

**Memory rule:** class definition → split → train-only preprocessing → baseline → confusion matrix → interpret tradeoffs and limitations.

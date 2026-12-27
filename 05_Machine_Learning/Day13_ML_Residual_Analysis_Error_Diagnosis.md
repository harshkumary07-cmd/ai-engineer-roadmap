# Day 13 — Model Evaluation, Residual Analysis and Error Diagnosis

## 1. Why average metrics are not enough

A model may have a small overall MAE but fail badly in one subgroup or input range. Good engineering inspects the underlying errors, compares with a baseline and reports limitations.

A residual is actual minus predicted: e = y - p.

- Positive residual means the model underpredicted.
- Negative residual means the model overpredicted.
- Mean residual measures signed bias on the evaluated observations; opposite signs can cancel.
- MAE measures average absolute magnitude, not signed bias.
- RMSE weights large errors heavily.

## 2. Worked example

| Actual | Predicted | Residual | Absolute error |
|---:|---:|---:|---:|
| 10 | 12 | -2 | 2 |
| 20 | 18 | 2 | 2 |
| 30 | 26 | 4 | 4 |
| 40 | 34 | 6 | 6 |

Mean residual=(−2+2+4+6)/4=2.5; MAE=14/4=3.5; MSE=(4+4+16+36)/4=15; RMSE=sqrt(15)≈3.873. The overall positive mean indicates underprediction on these four observations, not proof of population bias.

If low group = first two rows and high group = last two rows, low MAE=2, high MAE=5. Report counts as well; a subgroup with two observations is not a reliable estimate.

## 3. Error diagnosis workflow

```mermaid
flowchart TD
    A[Define task and split] --> B[Fit model and baseline on train]
    B --> C[Evaluate held-out predictions]
    C --> D[Calculate residuals and metrics]
    D --> E[Compare fixed subgroups and worst errors]
    E --> F[Form hypotheses about model or data]
    F --> G[Validate changes on validation data]
    G --> H[Final untouched test]
```

The final test is not a tuning loop. If you inspect its errors and change the model, use a fresh untouched test set for final reporting or describe the prior test as exploratory.

## 4. Lab: a synthetic distribution change

Training x=1..8, y=3+2*x. The baseline predicts training mean=12. The fitted line learns intercept 3 and slope 2.

Hold out x=[2,4,6,8] as separate synthetic observations. Predicted values [7,11,15,19]. Actual values [7,11,19,25]: two high-range observations have additional effects deliberately omitted from the model.

| x | actual | predicted | residual |
|---:|---:|---:|---:|
| 2 | 7 | 7 | 0 |
| 4 | 11 | 11 | 0 |
| 6 | 19 | 15 | 4 |
| 8 | 25 | 19 | 6 |

Training and held-out observations are explicitly different rows even where feature values repeat. The held-out relationship intentionally changes in the upper input range to illustrate model misspecification or distribution shift.

| Model | MAE | MSE | RMSE |
|---|---:|---:|---:|
| Constant training mean | 6.5 | 61.0 | 7.810 |
| Fitted line | 2.5 | 13.0 | 3.606 |

For the baseline, residuals are [-5,-1,7,13]; their absolute sum is 26, squared sum 244, so MSE is 61.0 and RMSE is sqrt(61)=7.810. The verified baseline in the practical uses those exact values.

Low x<=4: model MAE=0. High x>4: model MAE=5. Overall line outperforms the constant baseline on this toy dataset, but misses the changed high-range relationship.

## 5. Diagnose possible causes

| Symptom | Candidate explanation | Next check |
|---|---|---|
| High error at large x | Nonlinear or omitted relationship; shift | Residual vs feature plot, inspect data |
| High train and validation error | Weak features, underfitting, noise | Compare simpler/alternative models |
| Low train, high validation error | Overfit, train/test mismatch, leakage | Review split and regularization |
| Large errors concentrated by group | Missing feature or uneven coverage | Group counts, data quality, validation |
| Near-perfect scores unexpectedly | Leakage, duplicates, easy synthetic target | Audit feature generation and split |

These are hypotheses, not conclusions. More complex models do not automatically solve problems. Collect representative data and test changes properly.

## 6. Practical tasks

1. Calculate residuals by hand.
2. Recreate the train-only regression and baseline with scikit-learn.
3. Compute MAE, MSE and mean residual; compare against the baseline.
4. Compute subgroup metrics and counts using a predeclared threshold x<=4.
5. Locate the largest absolute residual and explain it without inventing a cause.
6. Change the held-out data in an independent toy experiment and explain the metric differences.

**Interview rule:** never claim accuracy from training score; baseline comparison, correct data split, subgroup counts and honest limitations are essential.

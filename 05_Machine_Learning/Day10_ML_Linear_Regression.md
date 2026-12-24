# Day 10 — Linear Regression and Baselines

## 1. Definition and purpose

Linear regression is a supervised learning method that models a numerical target as a linear function of its features. It estimates coefficients from labeled training data. Examples: forecasting numerical demand, estimating cost, predicting a continuous measurement. It is not a classifier by default.

Prerequisites: feature/target, train/test split, vectors (Day 08), residual and loss (Day 09).

## 2. Simple linear regression

For one feature x, predicted value is y_hat = b0 + b1*x.

| Symbol | Meaning |
|---|---|
| x | Feature |
| y | Actual target |
| y_hat | Predicted target |
| b0 | Intercept (prediction when x=0) |
| b1 | Slope (predicted change in y per unit x) |
| residual | y - y_hat |

Example: predicted score = 1 + 2*hours. A one-unit increase in hours changes the predicted score by 2 units, not necessarily a causal effect. Intercept may have no practical meaning outside observed data.

```text
y
9 |             *
7 |         *
5 |     *
3 | *
  +------------------ x
    1   2   3   4
```

Multiple linear regression: y_hat = b0 + b1*x1 + ... + bp*xp. It is linear in its coefficients. Today's lab uses one feature to understand the mathematics.

## 3. What does training mean?

Training picks parameters that reduce a chosen loss on training data. For ordinary least squares (OLS), minimize the sum of squared residuals. Minimizing training MSE gives the same coefficients as minimizing the sum of squared residuals for a fixed nonempty training set.

For one feature with nonzero variance:

- mean_x = sum(x)/n
- mean_y = sum(y)/n
- b1 = sum((x - mean_x)*(y - mean_y)) / sum((x - mean_x)^2)
- b0 = mean_y - b1*mean_x

If all training x values are identical, the denominator is zero; a unique slope is not identified. Use a constant model or reject the fit explicitly. Our lab rejects it.

## 4. Manual calculation

Synthetic training data:

| x | y | x-2.5 | y-6 | Product | Squared x deviation |
|---:|---:|---:|---:|---:|---:|
| 1 | 3 | -1.5 | -3 | 4.5 | 2.25 |
| 2 | 5 | -0.5 | -1 | 0.5 | 0.25 |
| 3 | 7 | 0.5 | 1 | 0.5 | 0.25 |
| 4 | 9 | 1.5 | 3 | 4.5 | 2.25 |
| Sum | | | | 10 | 5 |

mean_x=2.5, mean_y=6, b1=10/5=2, b0=6-2*2.5=1.

Prediction for x=5 is 11. Training MSE is zero here because the synthetic points lie exactly on a line. That does not guarantee real-world accuracy.

## 5. Why compare with a baseline?

A baseline provides a simple benchmark before using complex models. The training target mean is the constant predictor minimizing training squared error. Use only training labels to compute it.

Held-out synthetic examples (deliberately outside training x range):

| x | actual y | mean baseline | fitted line | line error y-y_hat |
|---|---:|---:|---:|---:|
| 5 | 11 | 6 | 11 | 0 |
| 6 | 14 | 6 | 13 | 1 |

MAE = mean(abs(residual)); MSE = mean(residual^2); RMSE = sqrt(MSE).

| Model | Test MAE | Test MSE | Test RMSE |
|---|---:|---:|---:|
| Constant training mean | 6.5 | 44.5 | 6.671 |
| Fitted line | 0.5 | 0.5 | 0.707 |

This is a toy result of only two test points, NOT evidence of production performance. The test also involves extrapolation, which can be unreliable. A real project needs a representative split, baseline, validation strategy, sufficient samples and uncertainty awareness.

## 6. Correct ML workflow

```mermaid
flowchart TD
    A[Define numerical target] --> B[Split data]
    B --> C[Fit baseline on training labels]
    B --> D[Fit regression on training data]
    C --> E[Evaluate held-out predictions]
    D --> E
    E --> F[Compare errors and document limitations]
```

Do not compute training coefficients from test rows or repeatedly choose features based on test scores. In a larger project, use validation data or cross-validation for model selection; keep a test set for final evaluation.

## 7. Assumptions and limits (job-oriented)

- A linear relationship may be a poor approximation.
- Extreme residuals have strong influence on squared loss.
- Correlation/prediction does not establish causation.
- For inference (e.g., standard errors and tests), additional assumptions matter; estimation and prediction themselves do not require normal residuals.
- Extrapolation and distribution shift can invalidate results.
- Real datasets need appropriate preprocessing fitted on training data.

## 8. Practical assignment

Run the pure-Python OLS implementation in day10_ml_linear_regression.py after writing the formulas by hand.

1. Recalculate slope/intercept from the table.
2. Compute test predictions and MAE/MSE manually.
3. Replace training data with x=[1,2,3], y=[2,4,6] and predict x=5.
4. Test a constant feature and explain why it cannot identify a unique slope.
5. Compare the mean baseline with regression using held-out values. Describe one reason the line may lose.
6. Explain why the training target mean cannot use test labels.

Next: cleaning, metrics, representative split, and eventually library-based training. Do not jump to neural networks until you can explain this training pipeline.

## 9. Interview recap

Q: What is linear regression? Numerical prediction by a fitted linear function.
Q: What is a coefficient? A learned parameter; the slope describes predicted change for a unit increase in that feature with other features fixed.
Q: Why baseline? To measure whether modeling reduces error relative to a simple predictor.
Q: Why split before fitting? To prevent information leakage and estimate held-out performance.
Q: MAE vs MSE? MSE emphasizes large errors by squaring; MAE measures average absolute error.

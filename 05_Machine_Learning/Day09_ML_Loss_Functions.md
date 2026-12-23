# Day 09 — Linear Prediction, Residuals and Loss Functions

## 1. Why loss matters

A loss function measures the error of a prediction relative to a target. During training, we usually choose model parameters to minimize an average loss on training data. Evaluation uses appropriate unseen data to assess generalization.

For the linear model y_hat = w*x+b, weights and bias transform feature values into predictions. Day 08 studied vectors/matrices; today we compare predictions and targets.

## 2. Residual

Use the Day 08 convention residual = actual − predicted.

Example: actual [10,20,30], predicted [12,18,33].
Residuals = [-2,2,-3]. Averaging raw residuals can cancel positive and negative errors, so the mean residual alone is not a useful magnitude-of-error measure.

## 3. MAE, MSE and RMSE

For n > 0 paired samples:

- MAE = sum(|y_i − y_hat_i|) / n.
- MSE = sum((y_i − y_hat_i)^2) / n.
- RMSE = sqrt(MSE).

| Measure | Example above | Interpretation |
|---|---:|---|
| MAE | 7/3 ≈ 2.333 | Average absolute error in original target units |
| MSE | 17/3 ≈ 5.667 | Squared units, emphasizes large errors |
| RMSE | sqrt(17/3) ≈ 2.380 | Original target units, higher sensitivity to large errors |

MSE is smooth with respect to predictions, while MAE is not differentiable at zero residual. Both are useful, but choice depends on problem and evaluation goals. MSE weights larger errors more strongly because it squares them. MAE is less sensitive to outliers, not completely immune.

## 4. Compare candidate predictions

Targets [10,20,30,40], candidate A [12,22,32,42], candidate B [10,20,30,48].

A: MAE 2, MSE 4. B: MAE 2, MSE 16. Same MAE, very different MSE. Equal MAE does not mean equal distribution of errors.

## 5. Small loss landscape: linear weights

Synthetic training data x = [1,2,3], y = [2,4,6], bias = 0. Test candidate weights:
- w=1: predictions [1,2,3], MSE 14/3.
- w=2: predictions [2,4,6], MSE 0.
- w=3: predictions [3,6,9], MSE 14/3.

This is a tiny fixed-grid experiment on training data, not proof of generalization. Tomorrow we start actual linear regression ideas. Do not select parameters based on the test set.

## 6. Practical tasks

Calculate residuals/MAE/MSE/RMSE by hand for [5,10] vs [7,9]. Implement a loss function without NumPy; compare using a vectorized implementation as an extension. Reject length mismatch and empty input. Explain which candidate is preferred and why. Run the reference lab only after attempting.

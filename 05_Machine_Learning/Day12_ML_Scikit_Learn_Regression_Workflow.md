# Day 12 — Scikit-learn Linear Regression Workflow

## 1. From mathematics to a library

Day 10 explained ordinary least squares; Day 11 explained held-out evaluation. Today use a standard machine learning library to fit the same model. Scikit-learn exposes estimators with consistent fit/predict methods. It does not eliminate the need to understand data, assumptions or metrics.

Install in the active virtual environment:

```bash
python -m pip install numpy scikit-learn
```

## 2. Estimator, transformer, pipeline

- Estimator: learns parameters via fit(X, y).
- Transformer: learns a preprocessing rule (if needed) via fit, applies transform(X).
- Predictor: produces predictions with predict(X).
- Pipeline: sequences preprocessing and model steps; fit on training rows, then predict on held-out rows using the fitted transformations.

```mermaid
flowchart LR
    A[Training X/y] --> B[Fit median imputer]
    B --> C[Transform training X]
    C --> D[Fit regression]
    E[Test X] --> F[Transform with training median]
    B --> F
    F --> G[Predict]
    D --> G
    G --> H[Compare with held-out y]
```

## 3. Feature and target shape

For n samples and p features, X usually has shape (n,p); y for single-output regression has shape (n,). Even a single feature requires a 2D input.

```python
import numpy as np
X = np.array([1, 2, 3]).reshape(-1, 1)
y = np.array([3, 5, 7])
print(X.shape, y.shape)  # (3,1), (3,)
```

Use a split that matches deployment: random for independent exchangeable rows, chronological for future prediction, grouped for repeated subjects. Today's independent synthetic examples use a seeded random split.

## 4. Implement

```python
from sklearn.model_selection import train_test_split
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LinearRegression
from sklearn.pipeline import make_pipeline

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.25, random_state=42
)
model = make_pipeline(SimpleImputer(strategy="median"), LinearRegression())
model.fit(X_train, y_train)
pred = model.predict(X_test)
```

This illustrates the API; the real lab has 20 rows, not three. Fit median imputation only on X_train. A missing feature is replaced by the learned median. A missing target must not be treated as an ordinary labeled row.

## 5. Baseline

```python
from sklearn.dummy import DummyRegressor
baseline = DummyRegressor(strategy="mean")
baseline.fit(X_train, y_train)
baseline_pred = baseline.predict(X_test)
```

The baseline predicts the mean of training targets. Use the same test rows for comparisons. Do not fit it using test labels. Adding a baseline is an important habit in professional ML work.

## 6. Evaluation

```python
from sklearn.metrics import mean_absolute_error, mean_squared_error, r2_score
from math import sqrt
mae = mean_absolute_error(y_test, pred)
mse = mean_squared_error(y_test, pred)
rmse = sqrt(mse)
r2 = r2_score(y_test, pred)
```

R2 is not accuracy. Mathematically undefined when actual test values have zero variance; implementations may use finite conventions for constant targets. This lab uses r2_score(..., force_finite=False) on nonconstant held-out labels, and separately documents undefined cases.

## 7. Inspect the model

```python
imputer = model.named_steps["simpleimputer"]
regression = model.named_steps["linearregression"]
print(imputer.statistics_)
print(regression.coef_)
print(regression.intercept_)
```

A slope says how predicted y changes with a unit increase of a feature, holding others fixed. It does not prove causality.

## 8. Lab design and limitations

The lab generates 20 synthetic observations, y=3+2*x+small fixed noise, inserts two missing feature values, splits 15/5 by seeded random index, trains a median-imputation + OLS pipeline, and compares against the training mean baseline. It asserts the imputation statistic equals the training-only median, verifies train/test row disjointness by indices, checks a clean known-line fit, and cross-checks test metrics with direct NumPy calculations.

This is a teaching exercise, not evidence of deployment performance. Missing features degrade information; median imputation is a simple policy, not universally best. A real project may need data audits, validation folds, baseline comparisons, residual analysis and versioned data. We do not select hyperparameters using this test set.

## 9. Interview recall and exercises

1. Explain fit vs transform vs predict.
2. Why use a pipeline? Where should preprocessing fit?
3. Why does a single feature require reshape(-1,1)?
4. Reproduce a known line with x=[1,2,3], y=[3,5,7]; predict at x=4.
5. Manually verify MAE for one prediction vector.
6. Change the missingness pattern on a separate synthetic experiment and report the score honestly.
7. Explain the appropriate split for real driver-monitoring data with many frames per driver (group or time-aware according to evaluation purpose, not random frames across train/test).

**Memory rule:** define → split → fit pipeline on train → baseline → predict → evaluate → explain.

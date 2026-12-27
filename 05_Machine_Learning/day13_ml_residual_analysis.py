"""Day 13: synthetic residual and subgroup error analysis."""
from math import sqrt
import numpy as np
import pandas as pd
from sklearn.linear_model import LinearRegression
from sklearn.dummy import DummyRegressor


def error_metrics(actual, predicted):
    actual = np.asarray(actual, dtype=float)
    predicted = np.asarray(predicted, dtype=float)
    if actual.ndim != 1 or actual.shape != predicted.shape or actual.size == 0:
        raise ValueError("Expected matching nonempty 1D arrays")
    if not np.isfinite(actual).all() or not np.isfinite(predicted).all():
        raise ValueError("Nonfinite evaluation values")
    residual = actual - predicted
    mse = float(np.mean(residual**2))
    return {
        "count": len(actual),
        "mean_residual": float(np.mean(residual)),
        "MAE": float(np.mean(np.abs(residual))),
        "MSE": mse,
        "RMSE": sqrt(mse),
    }


def subgroup_report(frame):
    rows = []
    for name, group in frame.groupby("group", sort=True):
        rows.append({"group": name, **error_metrics(group["actual"], group["predicted"])})
    return pd.DataFrame(rows)


def main():
    # Different synthetic observations, with a deliberately changed upper-range relationship.
    x_train = np.arange(1.0, 9.0).reshape(-1, 1)
    y_train = 3 + 2*x_train.ravel()
    x_test = np.array([[2.0], [4.0], [6.0], [8.0]])
    y_test = np.array([7.0, 11.0, 19.0, 25.0])
    model = LinearRegression().fit(x_train, y_train)
    baseline = DummyRegressor(strategy="mean").fit(x_train, y_train)
    pred = model.predict(x_test)
    baseline_pred = baseline.predict(x_test)
    frame = pd.DataFrame({
        "x": x_test.ravel(),
        "actual": y_test,
        "predicted": pred,
        "group": np.where(x_test.ravel() <= 4, "low", "high"),
    })
    frame["residual"] = frame["actual"] - frame["predicted"]
    frame["abs_error"] = frame["residual"].abs()
    base_metrics = error_metrics(y_test, baseline_pred)
    model_metrics = error_metrics(y_test, pred)
    groups = subgroup_report(frame).set_index("group")
    worst = frame.loc[frame["abs_error"].idxmax()]
    np.testing.assert_allclose(model.coef_, [2])
    np.testing.assert_allclose(model.intercept_, 3)
    np.testing.assert_allclose(pred, [7, 11, 15, 19])
    np.testing.assert_allclose(baseline_pred, [12, 12, 12, 12])
    np.testing.assert_allclose([base_metrics["MAE"], base_metrics["MSE"]], [6.5, 61])
    np.testing.assert_allclose([model_metrics["MAE"], model_metrics["MSE"],
                               model_metrics["mean_residual"]], [2.5, 13, 2.5])
    np.testing.assert_allclose(groups.loc["low", "MAE"], 0, atol=1e-10)
    np.testing.assert_allclose(groups.loc["high", "MAE"], 5)
    assert groups["count"].to_dict() == {"high": 2, "low": 2}
    assert worst["x"] == 8
    print("Held-out predictions and residuals:\n", frame.to_string(index=False))
    print("Baseline:", base_metrics)
    print("Regression:", model_metrics)
    print("Subgroups:\n", groups.to_string())
    print("Largest absolute error at x =", worst["x"])
    print("Reference error-analysis checks passed. Synthetic data only.")


if __name__ == "__main__":
    main()

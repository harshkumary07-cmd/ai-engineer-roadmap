"""Day 12: scikit-learn pipeline, baseline and held-out evaluation."""
from math import sqrt
import numpy as np
from sklearn.dummy import DummyRegressor
from sklearn.impute import SimpleImputer
from sklearn.linear_model import LinearRegression
from sklearn.metrics import mean_absolute_error, mean_squared_error, r2_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import make_pipeline


def metrics(y, pred):
    mse = mean_squared_error(y, pred)
    return {
        "MAE": mean_absolute_error(y, pred),
        "MSE": mse,
        "RMSE": sqrt(mse),
        "R2": r2_score(y, pred, force_finite=False),
    }


def main():
    # Distinct synthetic observations; never mistake them for real data.
    x = np.arange(1.0, 21.0)
    noise = np.tile([0.0, 1.0, -1.0, 0.5, -0.5], 4)
    y = 3 + 2*x + noise
    X = x.reshape(-1, 1).copy()
    X[[3, 12], 0] = np.nan

    train, test = train_test_split(np.arange(len(y)), test_size=0.25, random_state=42)
    assert len(train) == 15 and len(test) == 5
    assert not set(train).intersection(test)
    assert sorted([*train, *test]) == list(range(len(y)))
    X_train, y_train = X[train], y[train]
    X_test, y_test = X[test], y[test]

    model = make_pipeline(SimpleImputer(strategy="median"), LinearRegression())
    model.fit(X_train, y_train)
    pred = model.predict(X_test)
    # DummyRegressor ignores features; use placeholder inputs without missing values.
    baseline = DummyRegressor(strategy="mean")
    baseline.fit(np.zeros_like(X_train), y_train)
    baseline_pred = baseline.predict(np.zeros_like(X_test))

    imputer = model.named_steps["simpleimputer"]
    regression = model.named_steps["linearregression"]
    np.testing.assert_allclose(imputer.statistics_, np.nanmedian(X_train, axis=0))
    np.testing.assert_allclose(baseline_pred, np.full(len(test), y_train.mean()))
    assert np.isfinite(pred).all()
    print("Train/test:", len(train), len(test))
    print("Training-only median:", imputer.statistics_)
    print("Slope:", regression.coef_, "Intercept:", regression.intercept_)
    print("Actual:", y_test)
    print("Predictions:", np.round(pred, 3))
    for label, prediction in (("Mean baseline", baseline_pred), ("Regression", pred)):
        report = metrics(y_test, prediction)
        residual = y_test - prediction
        np.testing.assert_allclose(report["MAE"], np.abs(residual).mean())
        np.testing.assert_allclose(report["MSE"], (residual**2).mean())
        np.testing.assert_allclose(report["RMSE"], sqrt((residual**2).mean()))
        sst = ((y_test - y_test.mean())**2).sum()
        np.testing.assert_allclose(report["R2"], 1 - (residual**2).sum()/sst)
        print(label, {k: round(v, 4) for k, v in report.items()})

    known = LinearRegression().fit(np.array([[1], [2], [3]]), [3, 5, 7])
    np.testing.assert_allclose(known.coef_, [2])
    np.testing.assert_allclose(known.intercept_, 1)
    np.testing.assert_allclose(known.predict([[4]]), [9])
    print("Reference scikit-learn checks passed. Synthetic experiment only.")


if __name__ == "__main__":
    main()

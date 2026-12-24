"""Day 10: simple OLS and mean baseline, from scratch using Python stdlib."""
from math import isfinite, sqrt
from statistics import mean


def fit_line(x, y):
    """Return (intercept, slope) from nonempty paired training sequences."""
    if len(x) != len(y) or len(x) < 2:
        raise ValueError("Need at least two paired observations")
    if not all(isfinite(v) for v in [*x, *y]):
        raise ValueError("Training observations must be finite")
    mx, my = mean(x), mean(y)
    denominator = sum((v - mx) ** 2 for v in x)
    if denominator == 0:
        raise ValueError("A constant feature cannot identify a unique slope")
    slope = sum((a - mx) * (b - my) for a, b in zip(x, y)) / denominator
    return my - slope * mx, slope


def predict(x, intercept, slope):
    return [intercept + slope * v for v in x]


def metrics(actual, predicted):
    if not actual or len(actual) != len(predicted):
        raise ValueError("Expected matching nonempty sequences")
    if not all(isfinite(v) for v in [*actual, *predicted]):
        raise ValueError("Values must be finite")
    residuals = [a - p for a, p in zip(actual, predicted)]
    mae = mean(abs(r) for r in residuals)
    mse = mean(r * r for r in residuals)
    return mae, mse, sqrt(mse)


def main():
    # Separate train and held-out data before fitting.
    x_train, y_train = [1, 2, 3, 4], [3, 5, 7, 9]
    x_test, y_test = [5, 6], [11, 14]
    intercept, slope = fit_line(x_train, y_train)
    baseline = [mean(y_train)] * len(x_test)
    predictions = predict(x_test, intercept, slope)
    print(f"Model: y = {intercept:.2f} + {slope:.2f}x")
    print("Actual:", y_test, "Predicted:", predictions)
    for name, values in (("Mean baseline", baseline), ("Regression", predictions)):
        mae, mse, rmse = metrics(y_test, values)
        print(f"{name}: MAE={mae:.3f}, MSE={mse:.3f}, RMSE={rmse:.3f}")
    assert (intercept, slope) == (1.0, 2.0)
    assert predictions == [11.0, 13.0]
    assert metrics(y_test, baseline)[:2] == (6.5, 44.5)
    assert metrics(y_test, predictions)[:2] == (0.5, 0.5)
    assert fit_line([1, 2, 3], [2, 4, 6]) == (0.0, 2.0)
    try:
        fit_line([2, 2], [4, 5])
    except ValueError:
        pass
    else:
        raise AssertionError("Expected constant-feature rejection")
    print("Reference regression checks passed. Toy data only.")


if __name__ == "__main__":
    main()

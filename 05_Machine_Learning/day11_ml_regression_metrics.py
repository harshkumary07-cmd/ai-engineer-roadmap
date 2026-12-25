"""Day 11: reproducible split, OLS fitting, and regression metrics."""
from math import isfinite, sqrt
from random import Random
from statistics import mean


def split_indices(n, test_size, seed=42):
    if not 1 <= test_size < n:
        raise ValueError("Train and test must both be nonempty")
    indices = list(range(n))
    Random(seed).shuffle(indices)
    return sorted(indices[test_size:]), sorted(indices[:test_size])


def fit_ols(x, y):
    if len(x) != len(y) or len(x) < 2:
        raise ValueError("Need at least two paired points")
    if not all(isfinite(v) for v in [*x, *y]):
        raise ValueError("Nonfinite training value")
    mx, my = mean(x), mean(y)
    dx = [a - mx for a in x]
    denominator = sum(v * v for v in dx)
    if denominator == 0:
        raise ValueError("Constant input: slope not identified")
    slope = sum(d * (b - my) for d, b in zip(dx, y)) / denominator
    return my - slope * mx, slope


def regression_metrics(actual, predicted):
    if not actual or len(actual) != len(predicted):
        raise ValueError("Expected matching nonempty sequences")
    if not all(isfinite(v) for v in [*actual, *predicted]):
        raise ValueError("Nonfinite evaluation value")
    residuals = [a - p for a, p in zip(actual, predicted)]
    sse = sum(e * e for e in residuals)
    mse = sse / len(actual)
    average = mean(actual)
    sst = sum((a - average) ** 2 for a in actual)
    return {
        "MAE": mean(abs(e) for e in residuals),
        "MSE": mse,
        "RMSE": sqrt(mse),
        "R2": None if sst == 0 else 1 - sse / sst,
    }


def main():
    x = list(range(1, 13))
    noise = [0, 1, -1, 0, 1, -1, 0, 1, -1, 0, 1, -1]
    y = [2 * a + 1 + e for a, e in zip(x, noise)]
    train, test = split_indices(len(x), test_size=3)
    assert (train, test) == split_indices(len(x), 3)
    assert set(train).isdisjoint(test)
    assert sorted(train + test) == list(range(len(x)))
    x_train, y_train = [x[i] for i in train], [y[i] for i in train]
    x_test, y_test = [x[i] for i in test], [y[i] for i in test]
    intercept, slope = fit_ols(x_train, y_train)
    baseline = [mean(y_train)] * len(y_test)
    predictions = [intercept + slope * a for a in x_test]
    print(f"Train rows: {len(train)}; test rows: {len(test)}")
    print("Test indices:", test)
    print(f"Fitted line: y = {intercept:.3f} + {slope:.3f}x")
    print("Held-out actual:", y_test)
    print("Held-out predictions:", [round(p, 3) for p in predictions])
    for name, values in (("Baseline", baseline), ("OLS", predictions)):
        stats = regression_metrics(y_test, values)
        print(name, {k: None if v is None else round(v, 4) for k, v in stats.items()})
    manual = regression_metrics([10, 12, 14], [9, 15, 14])
    assert abs(manual["MAE"] - 4 / 3) < 1e-9
    assert abs(manual["MSE"] - 10 / 3) < 1e-9
    assert abs(manual["RMSE"] - sqrt(10 / 3)) < 1e-9
    assert manual["R2"] == -0.25
    assert regression_metrics([4, 4], [4, 4])["R2"] is None
    assert regression_metrics([1, 3], [1, 3])["R2"] == 1
    assert fit_ols([1, 2, 3], [3, 5, 7]) == (1, 2)
    print("Reference evaluation checks passed. Synthetic data only.")


if __name__ == "__main__":
    main()

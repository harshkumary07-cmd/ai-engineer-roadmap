"""Day 09: synthetic residuals, regression losses and a tiny training-only grid."""
from math import isfinite, sqrt, isclose


def regression_losses(actual, predicted):
    if len(actual) != len(predicted) or not actual:
        raise ValueError("Expected equal nonempty sequences")
    if not all(isfinite(v) for v in [*actual, *predicted]):
        raise ValueError("Expected finite values")
    residuals = [y - estimate for y, estimate in zip(actual, predicted)]
    mae = sum(abs(r) for r in residuals) / len(residuals)
    mse = sum(r * r for r in residuals) / len(residuals)
    return residuals, mae, mse, sqrt(mse)


def predict(x, weight, bias=0):
    return [weight * value + bias for value in x]


def main():
    y = [10, 20, 30]
    result = regression_losses(y, [12, 18, 33])
    print("Residuals, MAE, MSE, RMSE:", result)
    assert result[0] == [-2, 2, -3]
    assert isclose(result[1], 7 / 3) and isclose(result[2], 17 / 3)
    assert isclose(result[3], sqrt(17 / 3))
    labels = [10, 20, 30, 40]
    a = regression_losses(labels, [12, 22, 32, 42])
    b = regression_losses(labels, [10, 20, 30, 48])
    assert a[1:3] == (2, 4) and b[1:3] == (2, 16)
    print("Candidate A:", a[1:3], "Candidate B:", b[1:3])
    x_train, y_train = [1, 2, 3], [2, 4, 6]
    candidates = [1, 2, 3]
    train_scores = {w: regression_losses(y_train, predict(x_train, w))[2] for w in candidates}
    best_w = min(train_scores, key=train_scores.get)
    assert best_w == 2 and train_scores[2] == 0
    print("Training MSE by weight:", train_scores, "Best weight:", best_w)
    # A separate synthetic holdout is evaluated after choosing the weight.
    holdout = regression_losses([8, 10], predict([4, 5], best_w))
    assert holdout[2] == 0
    print("Synthetic holdout MSE:", holdout[2])
    print("Reference lab checks passed")


if __name__ == "__main__":
    main()

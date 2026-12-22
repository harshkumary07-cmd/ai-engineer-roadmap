"""Day 08: linear algebra and a toy fixed-weight predictor, not a trained model."""
from math import isfinite, sqrt


def dot(x, w):
    if not x or len(x) != len(w):
        raise ValueError("Vectors must have equal nonzero length")
    if not all(isfinite(v) for v in list(x) + list(w)):
        raise ValueError("Vectors must contain finite numbers")
    return sum(a * b for a, b in zip(x, w))


def norm(x):
    return sqrt(dot(x, x))


def predict(rows, weights, bias):
    if not isfinite(bias):
        raise ValueError("Bias must be finite")
    return [dot(row, weights) + bias for row in rows]


def errors(y, predicted):
    if not y or len(y) != len(predicted):
        raise ValueError("Provide equal nonempty label/prediction sequences")
    if not all(isfinite(v) for v in list(y) + list(predicted)):
        raise ValueError("Values must be finite")
    residuals = [actual - estimate for actual, estimate in zip(y, predicted)]
    mae = sum(abs(r) for r in residuals) / len(residuals)
    mse = sum(r * r for r in residuals) / len(residuals)
    return residuals, mae, mse


def main():
    X = [[2, 3], [4, 5], [6, 7]]
    w = [4, 5]
    b = 1
    y = [25, 40, 62]
    result = predict(X, w, b)
    print("Dot product:", dot(X[0], w))
    print("Norm [3, 4]:", norm([3, 4]))
    print("Predictions:", result)
    residuals, mae, mse = errors(y, result)
    print("Residuals:", residuals)
    print("MAE:", mae)
    print("MSE:", mse)
    assert result == [24, 42, 60]
    assert residuals == [1, -2, 2]
    assert mae == 5 / 3 and mse == 3
    assert norm([3, 4]) == 5
    print("Reference lab checks passed")


if __name__ == "__main__":
    main()

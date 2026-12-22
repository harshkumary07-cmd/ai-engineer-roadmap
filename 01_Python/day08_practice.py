"""Day 08 NumPy reference lab: synthetic data only; independent attempts come first."""
import numpy as np


def standardize_train_test(train, test):
    """Fit scale statistics on training rows only. Return transformed arrays."""
    train = np.asarray(train, dtype=float)
    test = np.asarray(test, dtype=float)
    if train.ndim != 2 or test.ndim != 2 or train.shape[0] == 0:
        raise ValueError("Expected a nonempty training matrix and a 2D test matrix")
    if train.shape[1] == 0 or train.shape[1] != test.shape[1]:
        raise ValueError("Feature columns must match and must not be empty")
    if not np.isfinite(train).all() or not np.isfinite(test).all():
        raise ValueError("Handle missing or non-finite values first")
    mean = train.mean(axis=0)
    std = train.std(axis=0)
    scale = np.where(std == 0, 1.0, std)
    return (train - mean) / scale, (test - mean) / scale


def main():
    data = np.array([[2, 10, 85], [4, 15, 90], [6, 20, 95]], dtype=float)
    print("Shape:", data.shape)
    print("Feature means:", data.mean(axis=0))
    print("Practice counts:", data[:, 1])
    print("Attendance >= 90:", data[data[:, 2] >= 90])
    print("Row sums of toy array:", np.arange(1, 7).reshape(2, 3).sum(axis=1))
    x, y = np.array([1, 2, 3]), np.array([10, 20, 30])
    print("Elementwise:", x * y)
    print("Dot product:", x @ y)
    train, test = data[:2], data[2:]
    a, b = standardize_train_test(train, test)
    np.testing.assert_allclose(a.mean(axis=0), 0, atol=1e-12)
    np.testing.assert_allclose(b, [[3, 3, 3]])
    c, d = standardize_train_test([[1, 2], [1, 4]], [[1, 5]])
    np.testing.assert_allclose(c[:, 0], [0, 0])
    np.testing.assert_allclose(d, [[0, 2]])
    print("Standardized train:", a)
    print("Standardized test:", b)
    print("Reference lab checks passed")


if __name__ == "__main__":
    main()

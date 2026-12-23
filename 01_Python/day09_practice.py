"""Day 09 NumPy lab: indexing, masks, broadcasting and train-only imputation."""
import numpy as np


def impute_train_test(train, test):
    """Fill NaN with feature means computed from training rows only."""
    train = np.array(train, dtype=float, copy=True)
    test = np.array(test, dtype=float, copy=True)
    if train.ndim != 2 or test.ndim != 2 or train.shape[0] == 0:
        raise ValueError("Expected nonempty 2D training data and 2D test data")
    if train.shape[1] == 0 or train.shape[1] != test.shape[1]:
        raise ValueError("Expected matching nonempty feature columns")
    if np.isinf(train).any() or np.isinf(test).any():
        raise ValueError("Handle infinity explicitly")
    if np.isnan(train).all(axis=0).any():
        raise ValueError("Cannot estimate mean of an all-missing training column")
    means = np.nanmean(train, axis=0)
    return np.where(np.isnan(train), means, train), np.where(np.isnan(test), means, test), means


def main():
    X = np.array([[2, 10, 85], [4, 15, 90], [6, 20, 95]])
    mask = (X[:, 0] >= 4) & (X[:, 2] >= 90)
    selected = X[mask]
    print("Selected rows:", selected, sep="\n")
    np.testing.assert_array_equal(selected, [[4, 15, 90], [6, 20, 95]])
    offset = np.array([1, 2, 3])
    print("Per-feature offset:", X + offset, sep="\n")
    np.testing.assert_array_equal((X + offset)[0], [3, 12, 88])
    row_offsets = np.array([1, 2, 3]).reshape(-1, 1)
    print("Per-row offset:", X + row_offsets, sep="\n")
    np.testing.assert_array_equal((X + row_offsets)[2], [9, 23, 98])
    example = X.copy()
    view = example[:, 0]
    view[0] = 99
    assert example[0, 0] == 99 and X[0, 0] == 2
    copy = example[:, 0].copy()
    copy[0] = 1
    assert example[0, 0] == 99
    train = np.array([[2, np.nan], [4, 10], [6, 20]], dtype=float)
    test = np.array([[100, np.nan], [np.nan, 90]], dtype=float)
    filled_train, filled_test, means = impute_train_test(train, test)
    np.testing.assert_allclose(means, [4, 15])
    np.testing.assert_allclose(filled_train, [[2, 15], [4, 10], [6, 20]])
    np.testing.assert_allclose(filled_test, [[100, 15], [4, 90]])
    assert np.isnan(train[0, 1]) and np.isnan(test[1, 0])
    print("Training feature means:", means)
    print("Imputed test:", filled_test, sep="\n")
    print("Reference lab checks passed")


if __name__ == "__main__":
    main()

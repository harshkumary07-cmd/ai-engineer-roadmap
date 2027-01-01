"""Day 18 — K-nearest neighbors, scaling, validation and evaluation.

Dependencies: numpy, scikit-learn. Synthetic experiment, not production data.
"""
from collections import Counter
import numpy as np
from sklearn.metrics import accuracy_score, f1_score, confusion_matrix
from sklearn.model_selection import train_test_split
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler


def knn_predict(X_train, y_train, X_query, k):
    """Educational Euclidean, uniform-vote KNN for integer class labels."""
    X_train = np.asarray(X_train, dtype=float)
    X_query = np.asarray(X_query, dtype=float)
    y_train = np.asarray(y_train)
    if (X_train.ndim != 2 or X_query.ndim != 2 or y_train.ndim != 1
            or len(X_train) != len(y_train)
            or X_train.shape[1] != X_query.shape[1]
            or X_train.shape[1] == 0):
        raise ValueError("incompatible data shapes")
    if (not np.all(np.isfinite(X_train))
            or not np.all(np.isfinite(X_query))):
        raise ValueError("features must be finite")
    if not np.issubdtype(y_train.dtype, np.integer):
        raise ValueError("integer labels required")
    if type(k) is not int or not 1 <= k <= len(X_train):
        raise ValueError("k must be an integer in [1, n_train]")
    predictions = []
    for row in X_query:
        squared_distances = np.sum((X_train - row) ** 2, axis=1)
        if not np.all(np.isfinite(squared_distances)):
            raise ValueError("distances overflowed; scale inputs")
        # Stable sort resolves distance ties by original training index.
        closest = np.argsort(squared_distances, kind="stable")[:k]
        votes = Counter(y_train[closest].tolist())
        # Deterministic class vote ties: smaller label wins.
        label = min(votes, key=lambda c: (-votes[c], c))
        predictions.append(label)
    return np.asarray(predictions, dtype=y_train.dtype)


def main():
    # Exact small examples and a deterministic class-vote tie.
    tiny_X = [[0, 0], [1, 0], [4, 4], [5, 4]]
    tiny_y = [0, 0, 1, 1]
    assert knn_predict(tiny_X, tiny_y, [[0.8, 0.1], [4.6, 4]], 3).tolist() == [0, 1]
    assert knn_predict([[0], [2]], [1, 0], [[1]], 2).tolist() == [0]
    assert knn_predict([[0], [2]], [1, 0], [[1]], 1).tolist() == [1]
    try:
        knn_predict(tiny_X, tiny_y, [[0, 0]], 5)
    except ValueError:
        pass
    else:
        raise AssertionError("invalid k was accepted")

    rng = np.random.default_rng(18)
    latent = rng.normal(size=(600, 2))
    # Label depends on both latent features; second raw feature is in larger units.
    y = (1.4 * latent[:, 0] + latent[:, 1]
         + rng.normal(scale=0.45, size=600) > 0).astype(int)
    X = latent * np.array([1.0, 100.0])
    X_train, X_hold, y_train, y_hold = train_test_split(
        X, y, test_size=0.4, stratify=y, random_state=18
    )
    X_val, X_test, y_val, y_test = train_test_split(
        X_hold, y_hold, test_size=0.5, stratify=y_hold, random_state=18
    )

    candidates = []
    print(f"Train/validation/test: {len(y_train)}/{len(y_val)}/{len(y_test)}")
    print("Validation results (scaled vs unscaled):")
    for k in (1, 3, 5, 9, 15):
        scaled = make_pipeline(StandardScaler(), KNeighborsClassifier(n_neighbors=k))
        scaled.fit(X_train, y_train)
        scaled_acc = accuracy_score(y_val, scaled.predict(X_val))
        unscaled = KNeighborsClassifier(n_neighbors=k).fit(X_train, y_train)
        raw_acc = accuracy_score(y_val, unscaled.predict(X_val))
        print(f"k={k:2}: scaled={scaled_acc:.4f}; raw={raw_acc:.4f}")
        candidates.append((scaled_acc, k))
    # Tie-break: smaller k. The candidate family is scaled KNN.
    val_acc, best_k = max(candidates, key=lambda item: (item[0], -item[1]))
    final = make_pipeline(StandardScaler(), KNeighborsClassifier(n_neighbors=best_k))
    final.fit(X_train, y_train)
    pred = final.predict(X_test)
    scaler = final.named_steps["standardscaler"]
    custom = knn_predict(scaler.transform(X_train), y_train,
                         scaler.transform(X_test), best_k)
    # Continuous synthetic distances have no boundary ties in this run.
    assert np.array_equal(custom, pred)
    majority = int(np.bincount(y_train).argmax())
    print(f"Selected k={best_k} using validation only (accuracy={val_acc:.4f})")
    print(f"Held-out accuracy={accuracy_score(y_test, pred):.4f}; "
          f"F1={f1_score(y_test, pred, zero_division=0):.4f}")
    print(f"Training-majority baseline accuracy={np.mean(y_test == majority):.4f}")
    print("Confusion matrix (actual rows, predicted columns):")
    print(confusion_matrix(y_test, pred, labels=[0, 1]))
    print("Custom predictions match scikit-learn on this dataset.")


if __name__ == "__main__":
    main()

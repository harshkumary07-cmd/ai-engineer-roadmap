"""Day 15: binary classification with a majority baseline (synthetic data)."""
import numpy as np
from sklearn.dummy import DummyClassifier
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score, confusion_matrix, precision_score, recall_score, f1_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler


def evaluate(y_true, y_pred):
    matrix = confusion_matrix(y_true, y_pred, labels=[0, 1])
    tn, fp, fn, tp = matrix.ravel()
    n = len(y_true)
    precision = tp / (tp + fp) if tp + fp else 0.0
    recall = tp / (tp + fn) if tp + fn else 0.0
    f1 = 2 * precision * recall / (precision + recall) if precision + recall else 0.0
    result = {
        "accuracy": accuracy_score(y_true, y_pred),
        "precision": precision_score(y_true, y_pred, zero_division=0),
        "recall": recall_score(y_true, y_pred, zero_division=0),
        "f1": f1_score(y_true, y_pred, zero_division=0),
    }
    assert matrix.sum() == n
    np.testing.assert_allclose(list(result.values()), [(tn + tp) / n, precision, recall, f1])
    return matrix, result


def main():
    # Artificial features and labels. No personal or production data.
    X = np.array([[a, b] for a in range(8) for b in range(5)], dtype=float)
    y = (X[:, 0] + X[:, 1] >= 5).astype(int)
    y[[3, 31]] = 1 - y[[3, 31]]
    rows = np.arange(len(y))
    train, test = train_test_split(rows, test_size=0.25, random_state=42, stratify=y)
    assert len(train) == 30 and len(test) == 10
    assert not set(train).intersection(test)
    assert sorted([*train, *test]) == list(rows)
    X_train, X_test = X[train], X[test]
    y_train, y_test = y[train], y[test]
    model = make_pipeline(StandardScaler(), LogisticRegression(max_iter=1000))
    model.fit(X_train, y_train)
    baseline = DummyClassifier(strategy="most_frequent").fit(X_train, y_train)
    np.testing.assert_allclose(model.named_steps["standardscaler"].mean_, X_train.mean(axis=0))
    probabilities = model.predict_proba(X_test)
    assert probabilities.shape == (len(test), 2)
    assert np.all((probabilities >= 0) & (probabilities <= 1))
    np.testing.assert_allclose(probabilities.sum(axis=1), 1)
    assert np.all(baseline.predict(X_test) == np.bincount(y_train).argmax())
    print("Train/test sizes:", len(train), len(test))
    print("Test class counts:", np.bincount(y_test, minlength=2))
    for label, pred in (("Majority baseline", baseline.predict(X_test)),
                        ("Logistic regression", model.predict(X_test))):
        matrix, metrics = evaluate(y_test, pred)
        print(label, "confusion matrix [actual rows, predicted columns]:\n", matrix)
        print({key: round(value, 4) for key, value in metrics.items()})
    manual = evaluate([0]*5 + [1]*5, [0]*4 + [1] + [0]*2 + [1]*3)[1]
    np.testing.assert_allclose(list(manual.values()), [0.7, 0.75, 0.6, 2/3])
    print("Reference classification checks passed. Synthetic experiment only.")


if __name__ == "__main__":
    main()

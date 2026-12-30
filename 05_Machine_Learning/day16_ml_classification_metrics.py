"""Day 16: threshold selection with separate validation and test data.

Dependencies: numpy, scikit-learn.
Run: python 05_Machine_Learning/day16_ml_classification_metrics.py
Synthetic data only; not a production or clinical model.
"""
import numpy as np
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import confusion_matrix, precision_score, recall_score, f1_score
from sklearn.model_selection import train_test_split
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler


def metrics(y_true, scores, threshold):
    predicted = (scores >= threshold).astype(int)
    tn, fp, fn, tp = confusion_matrix(y_true, predicted, labels=[0, 1]).ravel()
    return {
        "TN": int(tn), "FP": int(fp), "FN": int(fn), "TP": int(tp),
        "accuracy": float((tn + tp) / len(y_true)),
        "precision": float(precision_score(y_true, predicted, zero_division=0)),
        "recall": float(recall_score(y_true, predicted, zero_division=0)),
        "f1": float(f1_score(y_true, predicted, zero_division=0)),
    }


def show(threshold, result):
    print(
        f"{threshold:>5.2f}   {result['TN']:>3} {result['FP']:>3} "
        f"{result['FN']:>3} {result['TP']:>3}  "
        f"{result['accuracy']:.3f}  {result['precision']:.3f}  "
        f"{result['recall']:.3f}  {result['f1']:.3f}"
    )


def main():
    # Exact hand-check before fitting a model.
    y_example = np.array([1, 1, 1, 0, 0, 0])
    s_example = np.array([0.90, 0.60, 0.40, 0.70, 0.30, 0.10])
    check = metrics(y_example, s_example, 0.5)
    assert (check["TN"], check["FP"], check["FN"], check["TP"]) == (2, 1, 1, 2)
    assert np.isclose(check["f1"], 2 / 3)

    rng = np.random.default_rng(42)
    X = rng.normal(size=(600, 2))
    noisy_score = 1.7 * X[:, 0] - X[:, 1] + rng.normal(size=600)
    y = (noisy_score > 0.4).astype(int)

    X_train, X_hold, y_train, y_hold = train_test_split(
        X, y, test_size=0.4, random_state=42, stratify=y
    )
    X_val, X_test, y_val, y_test = train_test_split(
        X_hold, y_hold, test_size=0.5, random_state=42, stratify=y_hold
    )
    model = make_pipeline(StandardScaler(), LogisticRegression(max_iter=1000))
    model.fit(X_train, y_train)
    val_scores = model.predict_proba(X_val)[:, 1]

    print(f"Train/validation/test: {len(y_train)}/{len(y_val)}/{len(y_test)}")
    print("Validation thresholds (positive label = 1):")
    print("  cut    TN  FP  FN  TP   acc   prec   rec    F1")
    candidates = [(t, metrics(y_val, val_scores, t)) for t in (0.25, 0.5, 0.75)]
    for t, result in candidates:
        show(t, result)
    # Select by validation F1; tie-break toward 0.5.
    selected, _ = max(candidates, key=lambda pair: (pair[1]["f1"], -abs(pair[0] - 0.5)))
    test_scores = model.predict_proba(X_test)[:, 1]
    result = metrics(y_test, test_scores, selected)
    print(f"Selected threshold using validation only: {selected:.2f}")
    print("Held-out test result:")
    show(selected, result)
    majority = int(np.bincount(y_train).argmax())
    print(f"Training-majority baseline test accuracy: {np.mean(y_test == majority):.3f}")
    assert sum(result[key] for key in ("TN", "FP", "FN", "TP")) == len(y_test)
    assert all(0 <= result[key] <= 1 for key in ("accuracy", "precision", "recall", "f1"))


if __name__ == "__main__":
    main()

"""Day 04: reproducible train/test split and majority-class baseline.
Synthetic sensor observations. Standard library only, no real-world claims.
"""
from collections import Counter
from random import Random

# (unique row ID, temperature, vibration, binary label)
DATA = [
    (1, 32, 0.2, 0),
    (2, 34, 0.3, 0),
    (3, 45, 0.9, 1),
    (4, 36, 0.2, 0),
    (5, 48, 0.8, 1),
    (6, 33, 0.4, 0),
    (7, 51, 0.9, 1),
    (8, 35, 0.3, 0),
    (9, 43, 0.7, 1),
    (10, 37, 0.5, 0),
    (11, 46, 0.8, 1),
    (12, 31, 0.2, 0),
]


def split_rows(rows, test_count=3, seed=42):
    """Return disjoint train/test rows for this independent synthetic dataset."""
    if not 0 < test_count < len(rows):
        raise ValueError("Both splits must be nonempty")
    ids = [row[0] for row in rows]
    if len(set(ids)) != len(ids):
        raise ValueError("Row IDs must be unique")

    shuffled = list(rows)
    Random(seed).shuffle(shuffled)
    return shuffled[test_count:], shuffled[:test_count]


def separate_features_target(rows):
    features = [(row[1], row[2]) for row in rows]
    labels = [row[3] for row in rows]
    return features, labels


def fit_majority(labels):
    """Fit a constant predictor using training labels only."""
    if not labels or any(label not in (0, 1) for label in labels):
        raise ValueError("Nonempty binary training labels required")
    counts = Counter(labels)
    # Deterministic tie-break: choose zero.
    return 1 if counts[1] > counts[0] else 0


def predict_majority(features, majority):
    if majority not in (0, 1):
        raise ValueError("Majority label must be binary")
    return [majority for _ in features]


def evaluate(actual, predicted):
    """Compute confusion counts and accuracy on paired binary labels."""
    if not actual or len(actual) != len(predicted):
        raise ValueError("Nonempty equal-length sequences required")

    tp = tn = fp = fn = 0
    for truth, guess in zip(actual, predicted):
        if truth not in (0, 1) or guess not in (0, 1):
            raise ValueError("Labels must be binary")
        if truth == 1 and guess == 1:
            tp += 1
        elif truth == 0 and guess == 0:
            tn += 1
        elif truth == 0 and guess == 1:
            fp += 1
        else:
            fn += 1

    accuracy = (tp + tn) / len(actual)
    return {"TP": tp, "TN": tn, "FP": fp, "FN": fn, "accuracy": accuracy}


def main():
    train, test = split_rows(DATA)
    train_ids = {row[0] for row in train}
    test_ids = {row[0] for row in test}
    assert train_ids.isdisjoint(test_ids)

    x_train, y_train = separate_features_target(train)
    x_test, y_test = separate_features_target(test)

    majority = fit_majority(y_train)
    predictions = predict_majority(x_test, majority)
    metrics = evaluate(y_test, predictions)

    print(f"Training rows: {len(x_train)}")
    print(f"Test rows: {len(x_test)}")
    print(f"Training majority label: {majority}")
    print("Test labels:", y_test)
    print("Test predictions:", predictions)
    print("Confusion counts:", {key: metrics[key] for key in ("TP", "TN", "FP", "FN")})
    print(f"Accuracy: {metrics['accuracy']:.2%}")
    print("Synthetic demonstration only; tiny test set is not deployment evidence.")


if __name__ == "__main__":
    main()

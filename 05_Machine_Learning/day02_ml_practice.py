"""Day 02: understand features, targets and class frequencies.
Fictional data, standard library only; no trained model.
"""
from collections import Counter


def separate_features_target(rows, feature_names, target_name):
    """Build aligned X and y from explicit column names."""
    if not feature_names or len(set(feature_names)) != len(feature_names):
        raise ValueError("Feature names must be nonempty and unique")
    if target_name in feature_names:
        raise ValueError("The target cannot also be an input feature")

    X = []
    y = []

    for row in rows:
        required = [*feature_names, target_name]
        if any(name not in row for name in required):
            raise ValueError("Record is missing a required field")

        X.append([row[name] for name in feature_names])
        y.append(row[target_name])

    return X, y


def binary_label_counts(labels):
    """Count class 0 and class 1 without discarding a missing class."""
    if any(label not in (0, 1) for label in labels):
        raise ValueError("Binary labels must be 0 or 1")

    counts = Counter(labels)
    return {0: counts[0], 1: counts[1]}


def main():
    regression_rows = [
        {"hours": 2, "questions": 15, "marks": 48},
        {"hours": 4, "questions": 30, "marks": 68},
        {"hours": 6, "questions": 45, "marks": 84},
    ]

    features = ["hours", "questions"]
    X, y = separate_features_target(regression_rows, features, "marks")

    print("Regression features:", X)
    print("Regression target:", y)
    print(f"Feature shape: ({len(X)}, {len(features)})")
    print("Target length:", len(y))

    classification_rows = [
        {"temperature": 32, "vibration": 0.2, "flagged": 0},
        {"temperature": 45, "vibration": 0.8, "flagged": 1},
        {"temperature": 34, "vibration": 0.3, "flagged": 0},
    ]

    X_class, y_class = separate_features_target(
        classification_rows, ["temperature", "vibration"], "flagged"
    )

    print("Classification features:", X_class)
    print("Classification target:", y_class)
    print("Class counts:", binary_label_counts(y_class))
    print("Dataset preparation demonstration only.")


if __name__ == "__main__":
    main()

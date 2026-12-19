"""Day 05: descriptive statistics and train-only standardization.
Self-contained synthetic examples; standard library only.
"""
from collections import Counter
from math import isfinite, sqrt


def valid_values(values):
    numbers = list(values)
    if not numbers:
        raise ValueError("At least one value is required")
    if any(type(x) not in (int, float) or not isfinite(x) for x in numbers):
        raise ValueError("Only finite numeric values are allowed")
    return numbers


def mean(values):
    data = valid_values(values)
    return sum(data) / len(data)


def median(values):
    data = sorted(valid_values(values))
    middle = len(data) // 2
    if len(data) % 2 == 1:
        return data[middle]
    return (data[middle - 1] + data[middle]) / 2


def modes(values):
    counts = Counter(valid_values(values))
    highest = max(counts.values())
    return sorted(x for x, count in counts.items() if count == highest)


def variance(values, sample=False):
    data = valid_values(values)
    if sample and len(data) < 2:
        raise ValueError("Sample variance requires at least two values")
    center = mean(data)
    squared_sum = 0.0
    for value in data:
        squared_sum += (value - center) ** 2
    denominator = len(data) - 1 if sample else len(data)
    return squared_sum / denominator


def fit_standardizer(training_values):
    """Compute mean and population SD using only training data."""
    data = valid_values(training_values)
    center = mean(data)
    scale = sqrt(variance(data))
    if scale == 0:
        raise ValueError("Cannot standardize a constant training feature")
    return center, scale


def transform(values, fitted):
    data = valid_values(values)
    center, scale = fitted
    if not isfinite(center) or not isfinite(scale) or scale <= 0:
        raise ValueError("Invalid fitted standardization parameters")
    return [(value - center) / scale for value in data]


def main():
    data = [2, 4, 4, 6, 9]
    print(f"Mean: {mean(data):.2f}")
    print(f"Median: {median(data):.2f}")
    print("Modes:", modes(data))
    print(f"Range: {max(data) - min(data):.2f}")
    print(f"Population variance: {variance(data):.2f}")
    print(f"Sample variance: {variance(data, sample=True):.2f}")
    print(f"Population SD: {sqrt(variance(data)):.4f}")

    train, held_out = [10, 20, 30], [15, 100]
    fitted = fit_standardizer(train)
    print("Train standardized:", [round(x, 4) for x in transform(train, fitted)])
    print("Held-out standardized:", [round(x, 4) for x in transform(held_out, fitted)])
    print("Synthetic demonstration; no model trained.")


if __name__ == "__main__":
    main()

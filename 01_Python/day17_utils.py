"""Reusable numerical helpers with explicit input contracts."""
from math import isfinite
from numbers import Real


def mean(values):
    """Return the arithmetic mean of a non-empty list/tuple of finite reals."""
    if not isinstance(values, (list, tuple)):
        raise TypeError("expected a list or tuple")
    if not values:
        raise ValueError("at least one value is required")
    cleaned = []
    for item in values:
        if isinstance(item, bool) or not isinstance(item, Real):
            raise TypeError("values must be real numbers")
        try:
            number = float(item)
        except OverflowError as exc:
            raise ValueError("values must be representable as finite floats") from exc
        if not isfinite(number):
            raise ValueError("values must be finite")
        cleaned.append(number)
    # Divide before summing to avoid overflow of the unscaled sum.
    count = len(cleaned)
    result = sum(number / count for number in cleaned)
    if not isfinite(result):
        raise ValueError("mean not representable as a finite float")
    return result


def count_above(values, threshold):
    """Return the number of values strictly greater than a finite threshold."""
    mean(values)  # Reuse the input contract (non-empty finite values).
    mean([threshold])
    return sum(value > threshold for value in values)

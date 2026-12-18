"""Day 03: data quality checks and feature extraction.
Synthetic data only; validation rather than model training.
"""
from math import isfinite


def validate_record(row):
    """Convert CSV-style string fields and enforce exercise-specific rules."""
    fields = ("id", "hours", "questions", "passed")
    if any(field not in row or row[field] is None for field in fields):
        raise ValueError("Missing required field")
    if any(not isinstance(row[field], str) or not row[field].strip() for field in fields):
        raise ValueError("Expected nonblank text fields")

    try:
        record_id = int(row["id"])
        hours = float(row["hours"])
        questions = int(row["questions"])
        passed = int(row["passed"])
    except ValueError as exc:
        raise ValueError("Malformed numeric field") from exc

    if record_id <= 0:
        raise ValueError("ID must be positive")
    if not isfinite(hours) or not 0 <= hours <= 24:
        raise ValueError("Hours must be finite and between 0 and 24")
    if questions < 0:
        raise ValueError("Questions cannot be negative")
    if passed not in (0, 1):
        raise ValueError("Label must be 0 or 1")

    return {
        "id": record_id,
        "hours": hours,
        "questions": questions,
        "passed": passed,
    }


def clean_records(rows):
    """Return valid records, row-indexed rejections and duplicate count."""
    clean = []
    rejected = []
    seen = {}
    duplicates = 0

    for row_number, row in enumerate(rows, start=1):
        try:
            record = validate_record(row)
        except ValueError as exc:
            rejected.append((row_number, str(exc)))
            continue

        record_id = record["id"]
        if record_id in seen:
            if seen[record_id] != record:
                raise ValueError(f"Conflicting duplicate ID: {record_id}")
            duplicates += 1
            continue

        seen[record_id] = record
        clean.append(record)

    return clean, rejected, duplicates


def extract_features_target(rows):
    X = []
    y = []

    for row in rows:
        X.append([row["hours"], row["questions"]])
        y.append(row["passed"])

    return X, y


def main():
    raw = [
        {"id": "1", "hours": "2", "questions": "15", "passed": "0"},
        {"id": "2", "hours": "4", "questions": "30", "passed": "1"},
        {"id": "3", "hours": "6", "questions": "45", "passed": "1"},
        {"id": "2", "hours": "4", "questions": "30", "passed": "1"},
        {"id": "4", "hours": "", "questions": "10", "passed": "0"},
        {"id": "5", "hours": "25", "questions": "20", "passed": "1"},
        {"id": "6", "hours": "3", "questions": "-5", "passed": "0"},
        {"id": "7", "hours": "1", "questions": "4", "passed": "maybe"},
    ]

    clean, rejected, duplicates = clean_records(raw)
    X, y = extract_features_target(clean)

    print("Raw records:", len(raw))
    print("Accepted:", len(clean))
    print("Identical duplicates:", duplicates)
    print("Rejected:", len(rejected))
    for row_number, reason in rejected:
        print(f"Row {row_number}: {reason}")

    print("Clean features:", X)
    print("Clean targets:", y)
    print("Synthetic preparation exercise; no model trained.")


if __name__ == "__main__":
    main()

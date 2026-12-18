"""Day 04: CSV file handling, input validation and reusable functions.
The example uses fictional data and temporary files only.
"""
import csv
from pathlib import Path
from tempfile import TemporaryDirectory


def parse_score(text):
    """Convert a CSV score to an integer between 0 and 100."""
    try:
        score = int(text)
    except (ValueError, TypeError) as exc:
        raise ValueError("Score must be a whole number") from exc

    if not 0 <= score <= 100:
        raise ValueError("Score must be between 0 and 100")
    return score


def load_scores(path):
    """Read and validate records. Reject missing or malformed data."""
    records = []

    with Path(path).open("r", encoding="utf-8", newline="") as file:
        reader = csv.DictReader(file)

        if reader.fieldnames != ["student", "score"]:
            raise ValueError("Expected columns: student,score")

        for line_number, row in enumerate(reader, start=2):
            if None in row or not row["student"] or not row["student"].strip():
                raise ValueError(f"Invalid record at row {line_number}")
            try:
                score = parse_score(row["score"])
            except ValueError as exc:
                raise ValueError(f"Invalid score at row {line_number}: {exc}") from exc

            records.append((row["student"].strip(), score))

    return records


def summarize_scores(records):
    """Calculate simple statistics using one traversal."""
    if not records:
        raise ValueError("At least one record is required")

    total = 0
    smallest = records[0][1]
    largest = records[0][1]

    for _, score in records:
        total += score
        if score < smallest:
            smallest = score
        if score > largest:
            largest = score

    return {
        "count": len(records),
        "mean": total / len(records),
        "minimum": smallest,
        "maximum": largest,
    }


def write_report(path, summary):
    """Create a new report; do not silently overwrite an existing file."""
    with Path(path).open("x", encoding="utf-8") as file:
        file.write(f"Count: {summary['count']}\n")
        file.write(f"Mean: {summary['mean']:.2f}\n")
        file.write(f"Minimum: {summary['minimum']}\n")
        file.write(f"Maximum: {summary['maximum']}\n")


def main():
    with TemporaryDirectory() as folder:
        source = Path(folder) / "synthetic_scores.csv"
        report = Path(folder) / "report.txt"

        with source.open("x", encoding="utf-8", newline="") as file:
            writer = csv.writer(file)
            writer.writerow(["student", "score"])
            writer.writerows([("Student A", 80), ("Student B", 90), ("Student C", 70)])

        records = load_scores(source)
        summary = summarize_scores(records)
        write_report(report, summary)

        print(report.read_text(encoding="utf-8"), end="")


if __name__ == "__main__":
    main()

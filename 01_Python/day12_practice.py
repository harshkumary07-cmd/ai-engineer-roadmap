"""Day 12: reusable CSV analysis functions, with no default filesystem writes."""
from io import StringIO
import pandas as pd

CSV = """attempt_id,subject,score
1,DSA,70
2,SQL,85
3, dsa ,90
4,ML,
5,SQL,50
6,DSA,60
"""


def load_attempts(source):
    """Accept a CSV path or readable text stream."""
    raw = pd.read_csv(source, dtype={"attempt_id": "string", "subject": "string"},
                      keep_default_na=False)
    missing = {"attempt_id", "subject", "score"} - set(raw.columns)
    if missing:
        raise ValueError(f"Missing columns: {sorted(missing)}")
    return raw


def validate_attempts(raw):
    """Return a clean copy; reject ambiguous IDs and invalid scores."""
    clean = raw.copy()
    clean["attempt_id"] = clean["attempt_id"].astype("string").str.strip()
    clean["subject"] = clean["subject"].astype("string").str.strip().str.upper()
    for column in ("attempt_id", "subject"):
        if clean[column].isna().any() or clean[column].eq("").any():
            raise ValueError(f"Missing {column}")
    if clean["attempt_id"].duplicated().any():
        raise ValueError("Duplicate attempt ID")
    original = clean["score"].astype("string").str.strip()
    missing = original.isna() | original.eq("")
    parsed = pd.to_numeric(original.mask(missing), errors="coerce")
    invalid = ~missing & (parsed.isna() | ~parsed.between(0, 100) | parsed.mod(1).ne(0))
    if invalid.fillna(False).any():
        raise ValueError("Score must be an integer 0..100 or empty")
    clean["score"] = parsed.astype("Float64")
    return clean


def make_summary(clean):
    work = clean.assign(passed=clean["score"].ge(60).fillna(False))
    summary = (
        work.groupby("subject")
        .agg(attempts=("attempt_id", "size"), graded=("score", "count"),
             passes=("passed", "sum"), mean_score=("score", "mean"))
        .reset_index()
    )
    summary["pass_pct"] = (
        100 * summary["passes"] / summary["graded"].replace(0, float("nan"))
    )
    return summary


def analyze(source):
    return make_summary(validate_attempts(load_attempts(source)))


def as_csv(summary):
    buffer = StringIO()
    summary.to_csv(buffer, index=False, na_rep="")
    return buffer.getvalue()


def main():
    raw = load_attempts(StringIO(CSV))
    clean = validate_attempts(raw)
    assert raw.loc[2, "subject"] == " dsa " and clean.loc[2, "subject"] == "DSA"
    report = analyze(StringIO(CSV))
    print(report.to_string(index=False))
    print("\nCSV export:\n" + as_csv(report))
    indexed = report.set_index("subject")
    assert indexed["attempts"].to_dict() == {"DSA": 3, "ML": 1, "SQL": 2}
    assert indexed["graded"].to_dict() == {"DSA": 3, "ML": 0, "SQL": 2}
    assert indexed["passes"].to_dict() == {"DSA": 3, "ML": 0, "SQL": 1}
    assert abs(indexed.loc["DSA", "mean_score"] - 220/3) < 1e-9
    assert indexed.loc["SQL", "pass_pct"] == 50
    assert pd.isna(indexed.loc["ML", "pass_pct"])
    assert len(pd.read_csv(StringIO(as_csv(report)))) == 3
    assert analyze(StringIO("attempt_id,subject,score\n")).empty
    for bad in [
        "attempt_id,subject\n1,DSA\n",
        "attempt_id,subject,score\n1,DSA,80\n1,SQL,90\n",
        "attempt_id,subject,score\n1,DSA,abc\n",
        "attempt_id,subject,score\n1,DSA,101\n",
        "attempt_id,subject,score\n1,DSA,70.5\n",
        "attempt_id,subject,score\n,DSA,80\n",
    ]:
        try:
            analyze(StringIO(bad))
        except ValueError:
            pass
        else:
            raise AssertionError("Invalid input was accepted")
    print("Reference CSV checks passed.")


if __name__ == "__main__":
    main()

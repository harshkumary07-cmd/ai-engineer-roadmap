"""Day 11: pandas cleaning, GroupBy and train-only median imputation."""
from io import StringIO
import pandas as pd

CSV = """attempt_id,student,subject,hours,score
1,Asha,DSA,2,70
2,Ravi,SQL,4,85
2,Ravi,SQL,4,85
3,Asha, dsa ,,90
4,Neha,ML,bad,
5,Ravi,SQL,5,110
6,Neha,DSA,3,60
"""


def clean_attempts(raw):
    """Exercise policy: deduplicate exact rows; flag invalid measurements."""
    required = {"attempt_id", "student", "subject", "hours", "score"}
    if not required.issubset(raw.columns):
        raise ValueError("Required columns missing")
    df = raw.drop_duplicates().copy()
    if df["attempt_id"].isna().any() or df["attempt_id"].duplicated().any():
        raise ValueError("Missing or conflicting attempt IDs")
    report = {"exact_duplicates": len(raw) - len(df)}
    df["subject"] = df["subject"].str.strip().str.upper()
    for column in ("hours", "score"):
        original = df[column]
        parsed = pd.to_numeric(original, errors="coerce")
        report[column + "_conversion_failures"] = int(
            (original.notna() & parsed.isna()).sum()
        )
        valid = parsed.ge(0)
        valid &= parsed.ne(float("inf"))
        if column == "score":
            valid &= parsed.le(100)
        invalid = parsed.notna() & ~valid
        report[column + "_out_of_range"] = int(invalid.sum())
        df[column] = parsed.mask(invalid)
    return df, report


def summarize(df):
    return (
        df.groupby("subject", dropna=False)
        .agg(
            attempts=("attempt_id", "size"),
            graded=("score", "count"),
            mean_score=("score", "mean"),
            total_hours=("hours", lambda s: s.sum(min_count=1)),
        )
        .reset_index()
    )


def impute_hours(train, test):
    """Use train-only median; returns new frames and median."""
    median = train["hours"].median()
    if pd.isna(median) or median in (float("inf"), float("-inf")):
        raise ValueError("Training median not finite")
    return (
        train.assign(hours=train["hours"].fillna(median)),
        test.assign(hours=test["hours"].fillna(median)),
        median,
    )


def main():
    raw = pd.read_csv(StringIO(CSV))
    df, report = clean_attempts(raw)
    print("Cleaning report:", report)
    print("Cleaned data:\n", df, sep="")
    summary = summarize(df)
    print("Group report:\n", summary, sep="")
    assert len(raw) == 7 and len(df) == 6
    assert report == {
        "exact_duplicates": 1,
        "hours_conversion_failures": 1,
        "hours_out_of_range": 0,
        "score_conversion_failures": 0,
        "score_out_of_range": 1,
    }
    s = summary.set_index("subject")
    assert s["attempts"].to_dict() == {"DSA": 3, "ML": 1, "SQL": 2}
    assert s["graded"].to_dict() == {"DSA": 3, "ML": 0, "SQL": 1}
    assert abs(s.loc["DSA", "mean_score"] - 220 / 3) < 1e-9
    assert s.loc["SQL", "mean_score"] == 85
    assert s.loc["SQL", "total_hours"] == 9
    assert pd.isna(s.loc["ML", "total_hours"])
    assert pd.isna(s.loc["ML", "mean_score"])
    assert df["score"].count() == 4
    train = pd.DataFrame({"hours": [2.0, None, 6.0]})
    test = pd.DataFrame({"hours": [None, 100.0]})
    train_clean, test_clean, median = impute_hours(train, test)
    assert median == 4
    assert train_clean["hours"].tolist() == [2, 4, 6]
    assert test_clean["hours"].tolist() == [4, 100]
    assert pd.isna(test.loc[0, "hours"])
    print("Train-only median:", median)
    conflict = pd.concat([raw, raw.iloc[[0]].assign(score=99)], ignore_index=True)
    try:
        clean_attempts(conflict)
    except ValueError:
        pass
    else:
        raise AssertionError("Expected conflicting ID rejection")
    print("Reference cleaning checks passed.")


if __name__ == "__main__":
    main()

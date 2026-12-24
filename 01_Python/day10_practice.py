"""Day 10: Pandas reference lab. Install pandas in your virtual environment."""
from io import StringIO
import pandas as pd

CSV = """student,hours,score
A,2,70
B,4,85
C,6,92
D,1,60
E,5,88
"""


def load_students():
    return pd.read_csv(StringIO(CSV))


def main():
    df = load_students()
    print("Data:\n", df, sep="")
    print("Shape:", df.shape)
    print("Types:\n", df.dtypes, sep="")
    df.info()
    print(df.describe())
    assert df.shape == (5, 3)
    assert df.isna().sum().sum() == 0

    series = df["hours"]
    frame = df[["hours"]]
    assert isinstance(series, pd.Series)
    assert isinstance(frame, pd.DataFrame)
    assert series.shape == (5,) and frame.shape == (5, 1)
    indexed = df.set_index("student")
    assert indexed.loc["B", "score"] == 85
    assert indexed.iloc[1, 1] == 85

    qualified = df.loc[(df["hours"] >= 4) & (df["score"] >= 80)].copy()
    print("Qualified:\n", qualified, sep="")
    assert qualified["student"].tolist() == ["B", "C", "E"]
    qualified.loc[qualified["student"] == "B", "hours"] = 10
    assert df.loc[df["student"] == "B", "hours"].iloc[0] == 4

    result = df.assign(passed=df["score"] >= 80)
    result["score_fraction"] = result["score"] / 100
    ordered = result.sort_values("score", ascending=False)
    print("Sorted:\n", ordered, sep="")
    assert int(result["passed"].sum()) == 3
    assert ordered["student"].tolist() == ["C", "E", "B", "A", "D"]
    assert abs(df["score"].mean() - 79.0) < 1e-9
    X, y = df[["hours"]], df["score"]
    assert X.shape == (5, 1) and y.shape == (5,)

    incomplete = pd.DataFrame({"hours": [1, None, 3], "score": [65, 75, None]})
    print("Missing counts:\n", incomplete.isna().sum(), sep="")
    assert incomplete.isna().sum().to_dict() == {"hours": 1, "score": 1}
    print("Pandas reference checks passed.")


if __name__ == "__main__":
    main()

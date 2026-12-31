"""Run from the repository root: python 01_Python/day17_practice.py."""
from day17_utils import mean, count_above


def build_report(values):
    average = mean(values)
    return {"count": len(values), "average": average,
            "above_average": count_above(values, average)}


def main():
    readings = [60, 75, 90, 85, 40]
    print("Readings:", readings)
    print("Report:", build_report(readings))
    try:
        build_report([])
    except ValueError as exc:
        print("Rejected empty input:", exc)


if __name__ == "__main__":
    main()

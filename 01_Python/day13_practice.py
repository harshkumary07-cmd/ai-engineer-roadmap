"""Day 13: CSV analyzer CLI. Reuses the committed Day 12 analysis functions."""
import argparse
from io import StringIO
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

import pandas as pd
from day12_practice import CSV, analyze, as_csv


def write_report(text, output=None):
    """Print to stdout or create a new UTF-8 file, never overwrite."""
    if output is None:
        sys.stdout.write(text)
    else:
        with Path(output).open("x", encoding="utf-8", newline="") as handle:
            handle.write(text)


def run_self_tests():
    report = analyze(StringIO(CSV))
    indexed = report.set_index("subject")
    assert indexed["attempts"].to_dict() == {"DSA": 3, "ML": 1, "SQL": 2}
    assert indexed["passes"].to_dict() == {"DSA": 3, "ML": 0, "SQL": 1}
    assert indexed.loc["SQL", "pass_pct"] == 50
    assert pd.isna(indexed.loc["ML", "pass_pct"])
    assert analyze(StringIO("attempt_id,subject,score\n")).empty
    for bad in [
        "attempt_id,subject,score\n1,DSA,80\n1,SQL,90\n",
        "attempt_id,subject,score\n1,DSA,bad\n",
        "attempt_id,subject,score\n1,DSA,101\n",
        "attempt_id,subject\n1,DSA\n",
    ]:
        try:
            analyze(StringIO(bad))
        except ValueError:
            pass
        else:
            raise AssertionError("Expected invalid input rejection")
    with TemporaryDirectory() as dirname:
        source = Path(dirname) / "input.csv"
        source.write_text(CSV, encoding="utf-8")
        expected = as_csv(analyze(source))
        destination = Path(dirname) / "report.csv"
        write_report(expected, destination)
        assert destination.read_text(encoding="utf-8") == expected
        try:
            write_report("replacement", destination)
        except FileExistsError:
            pass
        else:
            raise AssertionError("Existing file was overwritten")
        assert destination.read_text(encoding="utf-8") == expected
    print("CSV analyzer reference self-tests passed.")


def main(argv=None):
    parser = argparse.ArgumentParser(description="Summarize assessment attempts from CSV.")
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--demo", action="store_true", help="Use synthetic sample data")
    mode.add_argument("--input", type=Path, help="Input CSV path")
    mode.add_argument("--self-test", action="store_true", help="Run isolated reference tests")
    parser.add_argument("--output", type=Path, help="New CSV destination (must not exist)")
    args = parser.parse_args(argv)
    if args.self_test and args.output is not None:
        parser.error("--output cannot be used with --self-test")
    if args.self_test:
        run_self_tests()
        return 0
    try:
        source = StringIO(CSV) if args.demo else args.input
        report = analyze(source)
        write_report(as_csv(report), args.output)
    except (OSError, ValueError, pd.errors.ParserError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    if args.output is not None:
        print(f"Report created: {args.output}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())

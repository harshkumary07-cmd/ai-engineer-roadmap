"""Day 16: validate input, handle exceptions, and test behavior.

Run: python 01_Python/day16_practice.py
Run tests: python 01_Python/day16_practice.py --test
"""
import sys
import unittest


class InvalidMarkError(ValueError):
    """A mark does not satisfy the input contract."""


def parse_mark(raw: str) -> int:
    """Return an integer mark from a string, constrained to 0..100."""
    if not isinstance(raw, str):
        raise TypeError("mark must be supplied as a string")
    try:
        mark = int(raw.strip())
    except ValueError as exc:
        raise InvalidMarkError("mark must be a whole number") from exc
    if not 0 <= mark <= 100:
        raise InvalidMarkError("mark must be between 0 and 100")
    return mark


def average_marks(raw_marks: list[str]) -> float:
    """Fail explicitly when the list is empty or any mark is invalid."""
    if not isinstance(raw_marks, list):
        raise TypeError("marks must be a list")
    if not raw_marks:
        raise ValueError("at least one mark is required")
    marks = [parse_mark(raw) for raw in raw_marks]
    return sum(marks) / len(marks)


def demo() -> None:
    for raw in ["85", " 0 ", "100", "101", "-1", "abc", "3.5", ""]:
        try:
            mark = parse_mark(raw)
        except InvalidMarkError as exc:
            print(f"{raw!r}: rejected ({exc})")
        else:
            print(f"{raw!r}: accepted ({mark})")
        finally:
            print("Validation attempt finished.")
    print("Average:", average_marks(["75", "85", "95"]))


class TestMarks(unittest.TestCase):
    def test_valid(self):
        for raw, expected in [("0", 0), ("100", 100), (" 42 ", 42)]:
            with self.subTest(raw=raw):
                self.assertEqual(parse_mark(raw), expected)

    def test_invalid_values(self):
        for raw in ["-1", "101", "abc", "", "3.5"]:
            with self.subTest(raw=raw):
                with self.assertRaises(InvalidMarkError):
                    parse_mark(raw)

    def test_wrong_type(self):
        for raw in [None, True, 42, 4.2]:
            with self.subTest(raw=raw):
                with self.assertRaises(TypeError):
                    parse_mark(raw)

    def test_average(self):
        self.assertEqual(average_marks(["0", "100"]), 50.0)

    def test_empty(self):
        with self.assertRaises(ValueError):
            average_marks([])

    def test_invalid_average(self):
        with self.assertRaises(InvalidMarkError):
            average_marks(["50", "oops"])

    def test_bad_container(self):
        with self.assertRaises(TypeError):
            average_marks("50")


if __name__ == "__main__":
    if "--test" in sys.argv:
        unittest.main(argv=[sys.argv[0]], verbosity=2)
    else:
        demo()

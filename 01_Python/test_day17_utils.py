"""Run: python -m unittest discover -s 01_Python -p "test_day17*.py" -v"""
import unittest
from day17_utils import mean, count_above
from day17_practice import build_report


class TestDay17Utils(unittest.TestCase):
    def test_mean(self):
        self.assertAlmostEqual(mean([10, 20, 30]), 20)
        self.assertAlmostEqual(mean((1.5, 2.5)), 2)

    def test_single_and_negative(self):
        self.assertEqual(mean([-4]), -4)
        self.assertEqual(mean([-10, 10]), 0)

    def test_large_finite_values(self):
        self.assertAlmostEqual(mean([1e308, 1e308]) / 1e308, 1)

    def test_empty(self):
        with self.assertRaises(ValueError):
            mean([])

    def test_wrong_type(self):
        for invalid in [[True, 1], ["2"], [None], [1 + 2j], "12"]:
            with self.subTest(invalid=invalid):
                with self.assertRaises(TypeError):
                    mean(invalid)

    def test_non_finite(self):
        for invalid in [float("inf"), float("-inf"), float("nan"), 10**400]:
            with self.subTest(value=invalid):
                with self.assertRaises(ValueError):
                    mean([invalid])

    def test_strict_threshold(self):
        self.assertEqual(count_above([2, 4, 4, 7], 4), 1)
        self.assertEqual(count_above([2, 4], 10), 0)

    def test_invalid_threshold(self):
        with self.assertRaises(ValueError):
            count_above([1, 2], float("nan"))
        with self.assertRaises(TypeError):
            count_above([1, 2], True)

    def test_report(self):
        self.assertEqual(build_report([10, 20, 30]),
                         {"count": 3, "average": 20.0, "above_average": 1})


if __name__ == "__main__":
    unittest.main()

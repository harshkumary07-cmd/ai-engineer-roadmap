"""Day 18: practical standard-library collections.
Run: python 01_Python/day18_practice.py
Tests: python 01_Python/day18_practice.py --test
"""
from collections import Counter, defaultdict, deque
import sys
import unittest


def summarize_statuses(statuses):
    """Count strings in a list or tuple, including repeated values."""
    if not isinstance(statuses, (list, tuple)):
        raise TypeError("statuses must be a list or tuple")
    if any(not isinstance(status, str) or not status.strip()
           for status in statuses):
        raise ValueError("statuses must contain nonblank strings")
    return Counter(statuses)


def group_readings(records):
    """Group (service, integer reading) pairs in input order."""
    if not isinstance(records, (list, tuple)):
        raise TypeError("records must be a list or tuple")
    groups = defaultdict(list)
    for record in records:
        if not isinstance(record, (list, tuple)) or len(record) != 2:
            raise ValueError("each record must be a pair")
        service, reading = record
        if not isinstance(service, str) or not service.strip():
            raise ValueError("service must be a nonblank string")
        if type(reading) is not int:
            raise TypeError("reading must be an integer (not bool)")
        groups[service].append(reading)
    return dict(groups)


def recent_events(events, capacity):
    """Keep only the most recent capacity events in arrival order."""
    if type(capacity) is not int:
        raise TypeError("capacity must be an integer")
    if capacity < 0:
        raise ValueError("capacity must be nonnegative")
    if not isinstance(events, (list, tuple)):
        raise TypeError("events must be a list or tuple")
    history = deque(maxlen=capacity)
    for event in events:
        history.append(event)
    return list(history)


def main():
    counts = summarize_statuses(["ok", "error", "ok", "warning", "error"])
    print("Counts:", dict(counts))
    print("Most frequent:", counts.most_common(2))
    print("Absent key:", counts["timeout"])
    readings = [("api", 20), ("db", 35), ("api", 28)]
    print("Grouped readings:", group_readings(readings))
    print("Most recent 3:", recent_events(["A", "B", "C", "D", "E"], 3))
    queue = deque(["first", "second"])
    queue.append("third")
    print("FIFO removal:", queue.popleft())
    print("Remaining:", list(queue))


class TestCollections(unittest.TestCase):
    def test_counter(self):
        counts = summarize_statuses(["ok", "error", "ok"])
        self.assertEqual(counts, {"ok": 2, "error": 1})
        self.assertEqual(counts["absent"], 0)

    def test_empty_status(self):
        self.assertEqual(summarize_statuses([]), {})

    def test_invalid_status(self):
        for invalid in [[""], [None], [4]]:
            with self.subTest(invalid=invalid):
                with self.assertRaises(ValueError):
                    summarize_statuses(invalid)
        with self.assertRaises(TypeError):
            summarize_statuses("ok")

    def test_group(self):
        self.assertEqual(group_readings([("api", 1), ("db", -5), ("api", 2)]),
                         {"api": [1, 2], "db": [-5]})

    def test_invalid_record(self):
        with self.assertRaises(ValueError):
            group_readings([("api",)])
        with self.assertRaises(TypeError):
            group_readings([("api", True)])
        with self.assertRaises(ValueError):
            group_readings([("", 1)])

    def test_recent(self):
        self.assertEqual(recent_events([1, 2, 3, 4], 2), [3, 4])
        self.assertEqual(recent_events([1], 3), [1])
        self.assertEqual(recent_events([], 2), [])

    def test_zero_capacity(self):
        self.assertEqual(recent_events([1, 2], 0), [])

    def test_invalid_capacity(self):
        with self.assertRaises(ValueError):
            recent_events([], -1)
        with self.assertRaises(TypeError):
            recent_events([], True)


if __name__ == "__main__":
    if "--test" in sys.argv:
        unittest.main(argv=[sys.argv[0]], verbosity=2)
    else:
        main()

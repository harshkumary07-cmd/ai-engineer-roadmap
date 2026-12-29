"""Day 15: small OOP reference exercise; no external dependencies."""


class Attempt:
    def __init__(self, subject, score):
        if not isinstance(subject, str) or not subject.strip():
            raise ValueError("Subject required")
        self._subject = subject.strip().upper()
        self.score = score

    @property
    def subject(self):
        return self._subject

    @property
    def score(self):
        return self._score

    @score.setter
    def score(self, value):
        if value is not None and (type(value) is not int or not 0 <= value <= 100):
            raise ValueError("Integer 0..100 or None required")
        self._score = value


class SubjectReport:
    def __init__(self, subject):
        if not isinstance(subject, str) or not subject.strip():
            raise ValueError("Subject required")
        self._subject = subject.strip().upper()
        self._attempts = []

    @property
    def subject(self):
        return self._subject

    def add(self, attempt):
        if not isinstance(attempt, Attempt) or attempt.subject != self.subject:
            raise ValueError("Attempt must match report subject")
        self._attempts.append(attempt)

    def summary(self):
        scores = [attempt.score for attempt in self._attempts if attempt.score is not None]
        graded = len(scores)
        passes = sum(score >= 60 for score in scores)
        return {
            "subject": self.subject,
            "attempts": len(self._attempts),
            "graded": graded,
            "passes": passes,
            "mean": sum(scores) / graded if graded else None,
            "pass_pct": 100 * passes / graded if graded else None,
        }


def main():
    report = SubjectReport(" dsa ")
    pending = Attempt("DSA", None)
    for attempt in (Attempt("DSA", 80), pending, Attempt("DSA", 50)):
        report.add(attempt)
    assert report.summary() == {
        "subject": "DSA", "attempts": 3, "graded": 2,
        "passes": 1, "mean": 65.0, "pass_pct": 50.0,
    }
    print("Initial:", report.summary())
    pending.score = 90
    assert report.summary()["graded"] == 3
    assert report.summary()["passes"] == 2
    assert report.summary()["mean"] == 220 / 3
    print("Updated:", report.summary())
    other = SubjectReport("DSA")
    assert other.summary()["attempts"] == 0
    assert other.summary()["mean"] is None
    other.add(Attempt("DSA", 0))
    assert other.summary()["graded"] == 1 and other.summary()["pass_pct"] == 0
    assert report.summary()["attempts"] == 3
    for score in (-1, 101, True, "80", 80.5):
        try:
            pending.score = score
        except ValueError:
            pass
        else:
            raise AssertionError("Invalid score accepted")
        assert pending.score == 90
    try:
        report.add(Attempt("SQL", 90))
    except ValueError:
        pass
    else:
        raise AssertionError("Incorrect subject accepted")
    print("Reference OOP checks passed.")


if __name__ == "__main__":
    main()

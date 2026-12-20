"""Day 06: OOP inheritance, abstraction and composition.
Run with Python 3. Standard library only.
Reference implementation: attempt the exercises before reading.
"""
from abc import ABC, abstractmethod


class Assessment(ABC):
    """Common interface shared by assessment types."""

    def __init__(self, title: str):
        if not isinstance(title, str) or not title.strip():
            raise ValueError("A nonempty title is required")
        self._title = title.strip()

    @property
    def title(self) -> str:
        return self._title

    @abstractmethod
    def score(self) -> float:
        """Return a percentage from 0 to 100."""


class CodingAssessment(Assessment):
    """Score based on the number of passed tests."""

    def __init__(self, title: str, tests: list[bool]):
        super().__init__(title)
        if not tests or any(type(item) is not bool for item in tests):
            raise ValueError("Provide a nonempty list of boolean test results")
        self._tests = list(tests)

    def score(self) -> float:
        return 100.0 * sum(self._tests) / len(self._tests)


class QuizAssessment(Assessment):
    """Score based on the number of correct answers."""

    def __init__(self, title: str, correct: int, total: int):
        super().__init__(title)
        if type(correct) is not int or type(total) is not int:
            raise ValueError("Counts must be integers")
        if total <= 0 or not 0 <= correct <= total:
            raise ValueError("Require 0 <= correct <= total and total > 0")
        self._correct = correct
        self._total = total

    def score(self) -> float:
        return 100.0 * self._correct / self._total


class Candidate:
    """Composition: a candidate has zero or more assessments."""

    def __init__(self, name: str):
        if not isinstance(name, str) or not name.strip():
            raise ValueError("A nonempty name is required")
        self.name = name.strip()
        self._assessments: list[Assessment] = []

    def add_assessment(self, assessment: Assessment) -> None:
        if not isinstance(assessment, Assessment):
            raise TypeError("Expected an Assessment")
        self._assessments.append(assessment)

    def average(self) -> float | None:
        if not self._assessments:
            return None
        return sum(item.score() for item in self._assessments) / len(self._assessments)

    def report(self) -> str:
        lines = [f"Candidate: {self.name}"]
        for assessment in self._assessments:
            lines.append(f"{assessment.title}: {assessment.score():.1f}%")
        average = self.average()
        lines.append("Average: N/A" if average is None else f"Average: {average:.1f}%")
        return "\n".join(lines)


def main() -> None:
    candidate = Candidate("Demo Learner")
    candidate.add_assessment(CodingAssessment("Array practice", [True, True, False, True]))
    candidate.add_assessment(QuizAssessment("SQL basics", 9, 10))
    print(candidate.report())
    print()
    print(Candidate("New Learner").report())


if __name__ == "__main__":
    main()

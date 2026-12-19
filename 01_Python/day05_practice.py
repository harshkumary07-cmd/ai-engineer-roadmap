"""Day 05 Python OOP: fictional student/course example."""
class Student:
    def __init__(self, name):
        if not isinstance(name, str) or not name.strip():
            raise ValueError("Name must be nonempty text")
        self.name = name.strip()
        self._scores = []

    def add_score(self, score):
        # bool is a subclass of int; reject booleans as marks.
        if type(score) is not int or not 0 <= score <= 100:
            raise ValueError("Score must be an integer from 0 to 100")
        self._scores.append(score)

    def scores(self):
        # Separate copy; callers cannot change stored scores through this list.
        return self._scores.copy()

    def average(self):
        if not self._scores:
            raise ValueError("No scores recorded")
        return sum(self._scores) / len(self._scores)

    def __repr__(self):
        return f"Student(name={self.name!r})"


class Course:
    def __init__(self, title):
        if not isinstance(title, str) or not title.strip():
            raise ValueError("Title must be nonempty text")
        self.title = title.strip()
        self._students = []

    def add_student(self, student):
        if not isinstance(student, Student):
            raise TypeError("Expected a Student instance")
        if student in self._students:
            raise ValueError("Student already enrolled")
        self._students.append(student)

    def averages(self):
        result = []
        for student in self._students:
            average = student.average() if student.scores() else None
            result.append((student.name, average))
        return result

    def course_mean(self):
        total = 0
        count = 0
        for student in self._students:
            scores = student.scores()
            total += sum(scores)
            count += len(scores)
        if count == 0:
            raise ValueError("No scores recorded in course")
        return total / count


def main():
    first = Student("Student A")
    second = Student("Student B")
    for score in (80, 90, 70):
        first.add_score(score)
    for score in (100, 80):
        second.add_score(score)

    course = Course("Python OOP")
    course.add_student(first)
    course.add_student(second)

    for name, average in course.averages():
        print(f"{name}: {average:.2f}" if average is not None else f"{name}: no scores")
    print(f"Course mean: {course.course_mean():.2f}")


if __name__ == "__main__":
    main()

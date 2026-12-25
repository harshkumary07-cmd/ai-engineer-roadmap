-- Day 11: multi-table joins and correct aggregation.
-- Run in a disposable SQLite database. All tables below are temporary.
DROP TABLE IF EXISTS temp.day11_attempts;
DROP TABLE IF EXISTS temp.day11_enrollments;
DROP TABLE IF EXISTS temp.day11_courses;
DROP TABLE IF EXISTS temp.day11_students;
CREATE TEMP TABLE day11_students (
    student_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TEMP TABLE day11_courses (
    course_id INTEGER PRIMARY KEY,
    title TEXT NOT NULL,
    credits INTEGER NOT NULL
);
CREATE TEMP TABLE day11_enrollments (
    enrollment_id INTEGER PRIMARY KEY,
    student_id INTEGER NOT NULL,
    course_id INTEGER NOT NULL,
    UNIQUE(student_id, course_id)
);
CREATE TEMP TABLE day11_attempts (
    attempt_id INTEGER PRIMARY KEY,
    enrollment_id INTEGER NOT NULL,
    score INTEGER CHECK (score BETWEEN 0 AND 100)
);
INSERT INTO day11_students VALUES (1,'Asha'),(2,'Ravi'),(3,'Neha'),(4,'Isha');
INSERT INTO day11_courses VALUES (10,'DSA',4),(20,'SQL',3),(30,'ML',3),(40,'OS',3);
INSERT INTO day11_enrollments VALUES
    (101,1,10),(102,1,20),(103,2,10),(104,2,30),(105,3,20);
INSERT INTO day11_attempts VALUES
    (1,101,70),(2,101,90),(3,102,85),(4,103,50),(5,104,NULL);

-- Q1: One row per enrollment (1:1 join to each dimension table).
SELECT e.enrollment_id, s.name, c.title, c.credits
FROM day11_enrollments e
JOIN day11_students s ON s.student_id = e.student_id
JOIN day11_courses c ON c.course_id = e.course_id
ORDER BY e.enrollment_id;

-- Q2: One row per enrollment with its best grade and attempt count.
WITH best AS (
    SELECT enrollment_id, MAX(score) AS best_score, COUNT(*) AS attempts
    FROM day11_attempts
    GROUP BY enrollment_id
)
SELECT e.enrollment_id, s.name, c.title, COALESCE(b.attempts, 0) AS attempts,
       b.best_score
FROM day11_enrollments e
JOIN day11_students s ON s.student_id = e.student_id
JOIN day11_courses c ON c.course_id = e.course_id
LEFT JOIN best b ON b.enrollment_id = e.enrollment_id
ORDER BY e.enrollment_id;

-- Q3: One row per student; include those with no enrollments.
-- Compute grades at enrollment grain before calculating credits.
WITH best AS (
    SELECT enrollment_id, MAX(score) AS best_score
    FROM day11_attempts
    GROUP BY enrollment_id
)
SELECT s.student_id, s.name, COUNT(e.enrollment_id) AS courses,
       COALESCE(SUM(c.credits), 0) AS enrolled_credits,
       SUM(CASE WHEN b.best_score >= 60 THEN c.credits ELSE 0 END) AS passed_credits
FROM day11_students s
LEFT JOIN day11_enrollments e ON e.student_id = s.student_id
LEFT JOIN day11_courses c ON c.course_id = e.course_id
LEFT JOIN best b ON b.enrollment_id = e.enrollment_id
GROUP BY s.student_id, s.name
ORDER BY s.student_id;

-- Q4: One row per course, including courses with no enrollments.
WITH best AS (
    SELECT enrollment_id, MAX(score) AS best_score
    FROM day11_attempts
    GROUP BY enrollment_id
)
SELECT c.course_id, c.title, COUNT(e.enrollment_id) AS enrolled,
       COUNT(b.best_score) AS graded,
       ROUND(AVG(b.best_score), 2) AS average_best
FROM day11_courses c
LEFT JOIN day11_enrollments e ON e.course_id = c.course_id
LEFT JOIN best b ON b.enrollment_id = e.enrollment_id
GROUP BY c.course_id, c.title
ORDER BY c.course_id;

-- Q5: Students with no graded passing course (includes no enrollment).
SELECT s.student_id, s.name
FROM day11_students s
WHERE NOT EXISTS (
    SELECT 1
    FROM day11_enrollments e
    JOIN day11_attempts a ON a.enrollment_id = e.enrollment_id
    WHERE e.student_id = s.student_id AND a.score >= 60
)
ORDER BY s.student_id;

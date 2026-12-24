-- Day 10: CASE and conditional aggregation. Run in a disposable SQLite DB.
-- Temporary tables do not modify existing persistent tables.
DROP TABLE IF EXISTS temp.day10_attempts;
DROP TABLE IF EXISTS temp.day10_students;
CREATE TEMP TABLE day10_students (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TEMP TABLE day10_attempts (
    id INTEGER PRIMARY KEY,
    student_id INTEGER NOT NULL,
    subject TEXT NOT NULL,
    score INTEGER CHECK (score BETWEEN 0 AND 100)
);
INSERT INTO day10_students VALUES (1,'Asha'),(2,'Ravi'),(3,'Neha'),(4,'Isha');
INSERT INTO day10_attempts VALUES
    (1,1,'DSA',90),(2,1,'SQL',65),(3,1,'ML',NULL),
    (4,2,'DSA',50),(5,2,'SQL',80),
    (6,3,'DSA',NULL);

-- Q1: Label each attempt.
SELECT id, student_id, subject, score,
       CASE WHEN score IS NULL THEN 'Pending'
            WHEN score >= 80 THEN 'Strong'
            WHEN score >= 60 THEN 'Pass'
            ELSE 'Needs practice' END AS result
FROM day10_attempts
ORDER BY id;

-- Q2: Count graded passes, failures and pending attempts per student.
SELECT s.id, s.name, COUNT(a.id) AS attempts,
       SUM(CASE WHEN a.score >= 60 THEN 1 ELSE 0 END) AS passes,
       SUM(CASE WHEN a.score < 60 THEN 1 ELSE 0 END) AS failures,
       SUM(CASE WHEN a.id IS NOT NULL AND a.score IS NULL THEN 1 ELSE 0 END) AS pending
FROM day10_students AS s
LEFT JOIN day10_attempts AS a ON s.id = a.student_id
GROUP BY s.id, s.name
ORDER BY s.id;

-- Q3: Subject-wise graded count and pass percentage.
SELECT subject, COUNT(score) AS graded,
       ROUND(100.0 * SUM(CASE WHEN score >= 60 THEN 1 ELSE 0 END)
             / NULLIF(COUNT(score), 0), 2) AS pass_pct
FROM day10_attempts
GROUP BY subject
ORDER BY subject;

-- Q4: Maximum graded score by subject per student (NULL when no grade).
SELECT s.id, s.name,
       MAX(CASE WHEN a.subject = 'DSA' THEN a.score END) AS dsa_best,
       MAX(CASE WHEN a.subject = 'SQL' THEN a.score END) AS sql_best,
       MAX(CASE WHEN a.subject = 'ML' THEN a.score END) AS ml_best
FROM day10_students AS s
LEFT JOIN day10_attempts AS a ON s.id = a.student_id
GROUP BY s.id, s.name
ORDER BY s.id;

-- Q5: CTE with conditional aggregation and derived readiness label.
WITH progress AS (
    SELECT s.id, s.name, COUNT(a.id) AS attempts,
           SUM(CASE WHEN a.score >= 60 THEN 1 ELSE 0 END) AS passes
    FROM day10_students AS s
    LEFT JOIN day10_attempts AS a ON s.id = a.student_id
    GROUP BY s.id, s.name
)
SELECT id, name, passes,
       CASE WHEN attempts = 0 THEN 'Not started'
            WHEN passes >= 2 THEN 'Milestone met'
            ELSE 'Practice required' END AS status
FROM progress
ORDER BY id;

-- Day 05: run in a fresh disposable SQLite connection.
-- Fictional sample rows; table exists only in the current connection.
CREATE TEMP TABLE day05_scores (
    id INTEGER PRIMARY KEY,
    department TEXT NOT NULL,
    score INTEGER CHECK (score IS NULL OR score BETWEEN 0 AND 100)
);

INSERT INTO day05_scores (id, department, score) VALUES
    (1, 'CSE', 80),
    (2, 'CSE', 90),
    (3, 'CSE', NULL),
    (4, 'ECE', 70),
    (5, 'ECE', 90),
    (6, 'ME', 40);

-- Q1: Whole-table aggregates.
SELECT COUNT(*) AS total_rows, COUNT(score) AS recorded_scores,
       SUM(score) AS total_score, AVG(score) AS mean_score,
       MIN(score) AS minimum_score, MAX(score) AS maximum_score
FROM day05_scores;

-- Q2: Group by department.
SELECT department, COUNT(*) AS student_count,
       COUNT(score) AS recorded_scores, AVG(score) AS average_score
FROM day05_scores
GROUP BY department
ORDER BY department;

-- Q3: Filter groups by average.
SELECT department, AVG(score) AS average_score
FROM day05_scores
WHERE score IS NOT NULL
GROUP BY department
HAVING AVG(score) >= 80
ORDER BY average_score DESC, department ASC;

-- Q4: Conditional aggregation.
SELECT department,
       SUM(CASE WHEN score >= 75 THEN 1 ELSE 0 END) AS at_least_75
FROM day05_scores
GROUP BY department
ORDER BY department;

-- Q5: Distinct non-NULL values.
SELECT COUNT(DISTINCT score) AS unique_recorded_scores
FROM day05_scores;

-- Q6: Departments with two or more recorded scores.
SELECT department, COUNT(score) AS recorded_scores
FROM day05_scores
GROUP BY department
HAVING COUNT(score) >= 2
ORDER BY department;

-- Q7: Max by department.
SELECT department, MAX(score) AS maximum_score
FROM day05_scores
GROUP BY department
ORDER BY department;

-- Q8: Missing scores (NULL).
SELECT id, department FROM day05_scores WHERE score IS NULL ORDER BY id;

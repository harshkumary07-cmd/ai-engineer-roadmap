-- Day 12: SQL window functions. Execute in a disposable SQLite database.
DROP TABLE IF EXISTS temp.day12_results;
CREATE TEMP TABLE day12_results (
    attempt_id INTEGER PRIMARY KEY,
    student TEXT NOT NULL,
    subject TEXT NOT NULL,
    score INTEGER CHECK(score BETWEEN 0 AND 100)
);
INSERT INTO day12_results VALUES
    (1,'Asha','DSA',90),(2,'Ravi','DSA',90),(3,'Neha','DSA',70),
    (4,'Isha','DSA',60),(5,'Asha','SQL',85),(6,'Ravi','SQL',80),
    (7,'Neha','SQL',80),(8,'Isha','SQL',NULL);

-- Q1: rank graded attempts per subject; preserve ties for rank functions.
SELECT subject, student, score,
       ROW_NUMBER() OVER (PARTITION BY subject ORDER BY score DESC, attempt_id) AS row_num,
       RANK() OVER (PARTITION BY subject ORDER BY score DESC) AS score_rank,
       DENSE_RANK() OVER (PARTITION BY subject ORDER BY score DESC) AS dense_rank
FROM day12_results
WHERE score IS NOT NULL
ORDER BY subject, row_num;

-- Q2: top two distinct score levels per subject (ties included).
WITH ranked AS (
    SELECT attempt_id, subject, student, score,
           DENSE_RANK() OVER (PARTITION BY subject ORDER BY score DESC) AS level
    FROM day12_results
    WHERE score IS NOT NULL
)
SELECT subject, student, score, level
FROM ranked
WHERE level <= 2
ORDER BY subject, level, attempt_id;

-- Q3: one highest-scoring graded attempt per subject (deterministic tie break).
WITH numbered AS (
    SELECT subject, student, score,
           ROW_NUMBER() OVER (PARTITION BY subject ORDER BY score DESC, attempt_id) AS rn
    FROM day12_results
    WHERE score IS NOT NULL
)
SELECT subject, student, score FROM numbered WHERE rn=1 ORDER BY subject;

-- Q4: running sum ordered by attempt_id within subject.
SELECT subject, attempt_id, score,
       SUM(score) OVER (
           PARTITION BY subject ORDER BY attempt_id
           ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
       ) AS running_total
FROM day12_results
WHERE score IS NOT NULL
ORDER BY subject, attempt_id;

-- Q5: previous graded score within a subject, ordered by attempt_id.
SELECT subject, attempt_id, score,
       LAG(score) OVER (PARTITION BY subject ORDER BY attempt_id) AS previous_score
FROM day12_results
WHERE score IS NOT NULL
ORDER BY subject, attempt_id;

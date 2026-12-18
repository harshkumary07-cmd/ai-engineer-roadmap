# Day 04 — SQL Catch-up: SELECT, WHERE and ORDER BY

**AI Engineer Journey | Harsh Kumar | 45-minute introductory block**

## 1. Relational database and SQL

A relational database organizes related data into tables. Each row is a record and each column represents an attribute. A primary key uniquely identifies each row. SQL (Structured Query Language) is a language used to define, query and manipulate relational data.

A database management system (DBMS) is software that manages databases; SQL is a language used by many relational DBMSs. This exercise uses SQLite syntax that also resembles common standard SQL.

## 2. Sample schema and data

Use a disposable SQLite database or a scratch SQL environment, not a production database.

```sql
CREATE TABLE students (
    student_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    score INTEGER NOT NULL CHECK (score BETWEEN 0 AND 100)
);

INSERT INTO students (student_id, name, score)
VALUES (1, 'Student A', 80),
       (2, 'Student B', 90),
       (3, 'Student C', 70),
       (4, 'Student D', 90),
       (5, 'Student E', 40);
```

## 3. Select and filter

```sql
SELECT student_id, name, score
FROM students
WHERE score >= 75
ORDER BY score DESC, student_id ASC;
```

| student_id | name | score |
| ---: | --- | ---: |
| 2 | Student B | 90 |
| 4 | Student D | 90 |
| 1 | Student A | 80 |

SELECT chooses output columns, FROM identifies the table, WHERE retains matching rows, ORDER BY sorts the output. For deterministic ordering of ties, specify a secondary key. Without ORDER BY there is no guarantee of row order.

| Operator | Example |
| --- | --- |
| = | score = 90 |
| <> | score <> 90 |
| >= | score >= 75 |
| AND | score >= 60 AND score <= 90 |
| OR | score = 40 OR score = 90 |
| BETWEEN | score BETWEEN 60 AND 90 (inclusive) |
| IN | score IN (70,80,90) |
| IS NULL | column IS NULL (not = NULL) |

## 4. DISTINCT and aliases

```sql
SELECT DISTINCT score
FROM students
ORDER BY score DESC;
```

Expected: 90,80,70,40. DISTINCT deduplicates the selected column combination, not the entire underlying table.

```sql
SELECT name AS student_name, score AS marks
FROM students
WHERE score >= 90
ORDER BY student_id;
```

Aliases rename result columns without modifying schema.

## 5. Independent practice

Write the queries first, then compare results.

1. Return names and scores for marks at least 80, ordered by student_id. Expected A, B, D.
2. Return rows with marks between 60 and 90 inclusive, sorted descending by marks and ascending ID. Expected IDs 2,4,1,3.
3. Return distinct scores ascending. Expected 40,70,80,90.
4. Return the highest-scoring student (break ties by ID) using ORDER BY and LIMIT 1. Expected ID 2.

Explain the difference between WHERE and SELECT, why ORDER BY matters, and why "score = NULL" is not a correct null check.

Joins, grouping, aggregates, database normalization and Python integration will be taught in later blocks. This file is in 10_Notes to avoid changing the existing repository folder structure.

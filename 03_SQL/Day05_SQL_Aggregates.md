# Day 05 — SQL Aggregate Functions and Grouping

**AI Engineer Journey | Harsh Kumar | SQLite-compatible practice**

Prerequisites: SELECT, FROM, WHERE, ORDER BY, DISTINCT and aliases. Read Day04_SQL_Basics.md first. In this exercise a score may be missing (NULL).

## 1. Aggregate functions

An aggregate function computes a summary from a collection of rows, often returning one result per group.

| Function | Meaning |
| --- | --- |
| COUNT(*) | Number of rows, including rows containing NULL |
| COUNT(column) | Number of non-NULL values in that column |
| COUNT(DISTINCT column) | Number of distinct non-NULL values |
| SUM(column) | Sum of non-NULL numeric values |
| AVG(column) | Mean of non-NULL numeric values |
| MIN(column) | Smallest non-NULL value |
| MAX(column) | Largest non-NULL value |

COUNT returns zero when no matching rows exist; SUM/AVG/MIN/MAX generally return NULL when no non-NULL inputs exist. NULL is missing/unknown data, not automatically zero.

## 2. Practice table

Use a disposable SQLite database. The provided script day05_practice.sql creates a temporary table and inserts fictional records.

| id | department | score |
| ---: | --- | ---: |
| 1 | CSE | 80 |
| 2 | CSE | 90 |
| 3 | CSE | NULL |
| 4 | ECE | 70 |
| 5 | ECE | 90 |
| 6 | ME | 40 |

```sql
SELECT COUNT(*) AS total_rows,
       COUNT(score) AS recorded_scores,
       SUM(score) AS total_score,
       AVG(score) AS mean_score,
       MIN(score) AS minimum_score,
       MAX(score) AS maximum_score
FROM day05_scores;
```

Expected: 6, 5, 370, 74.0, 40, 90.

## 3. GROUP BY

GROUP BY combines rows with the same grouping key for aggregation. Each group produces one summary row in this query.

```sql
SELECT department,
       COUNT(*) AS student_count,
       COUNT(score) AS recorded_scores,
       AVG(score) AS average_score
FROM day05_scores
GROUP BY department
ORDER BY department;
```

| department | student_count | recorded_scores | average_score |
| --- | ---: | ---: | ---: |
| CSE | 3 | 2 | 85 |
| ECE | 2 | 2 | 80 |
| ME | 1 | 1 | 40 |

When writing portable SQL, select grouping keys or aggregated columns; avoid arbitrary non-grouped columns. SQLite permits some nonportable behavior that other engines reject.

## 4. WHERE vs HAVING

WHERE filters individual rows before grouping. HAVING filters groups after aggregation.

```sql
SELECT department, AVG(score) AS average_score
FROM day05_scores
WHERE score IS NOT NULL
GROUP BY department
HAVING AVG(score) >= 80
ORDER BY average_score DESC, department ASC;
```

Expected: CSE 85, ECE 80.

The WHERE condition removes missing score rows; HAVING retains groups whose computed mean is at least 80.

```mermaid
flowchart LR
    A[FROM] --> B[WHERE]
    B --> C[GROUP BY]
    C --> D[HAVING]
    D --> E[SELECT]
    E --> F[ORDER BY]
    F --> G[LIMIT]
```

This is the useful logical query-processing order, not a claim about the DBMS physical execution plan.

## 5. Conditional aggregation

```sql
SELECT department,
       SUM(CASE WHEN score >= 75 THEN 1 ELSE 0 END) AS at_least_75
FROM day05_scores
GROUP BY department
ORDER BY department;
```

Expected: CSE 2, ECE 1, ME 0. NULL comparison is not true, so this expression contributes zero; it counts records known to meet the threshold, not whether missing scores actually fail.

## 6. DISTINCT and missing values

```sql
SELECT COUNT(DISTINCT score) AS unique_recorded_scores
FROM day05_scores;
```

Expected: 4 (40,70,80,90). WHERE score IS NULL finds missing values. Do not use score = NULL.

## 7. Exercises

1. Find number of rows and recorded scores per department.
2. Return departments with at least two recorded scores.
3. Return maximum score per department.
4. Count distinct recorded scores in CSE.
5. Explain difference between WHERE score >= 75 and HAVING AVG(score) >= 75.

Run the reference SQL in a new disposable SQLite connection. The script intentionally creates a temporary table named day05_scores; use a clean session to avoid name conflicts. No production or existing database changes are required. Joins come next after basic grouping.

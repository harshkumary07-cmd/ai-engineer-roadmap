# Day 10 — SQL CASE and Conditional Aggregation

## 1. What is CASE?

CASE is a SQL expression that returns a value based on conditions. It is similar to if/else in a programming language, but evaluates within a SQL expression. The first matching WHEN branch wins. Without ELSE, unmatched rows produce NULL.

**Searched CASE syntax:**

```sql
CASE
    WHEN condition1 THEN value1
    WHEN condition2 THEN value2
    ELSE default_value
END
```

**Simple CASE syntax:**

```sql
CASE subject
    WHEN 'DSA' THEN 'Coding'
    WHEN 'SQL' THEN 'Database'
    ELSE 'Other'
END
```

Use IS NULL to check missing values; comparison with NULL produces unknown rather than true.

## 2. Dataset

Run day10_practice.sql inside a temporary/disposable SQLite database. The tables contain synthetic student assessments only.

| Student id | Name |
|---:|---|
| 1 | Asha |
| 2 | Ravi |
| 3 | Neha |
| 4 | Isha |

| Attempt id | Student id | Subject | Score |
|---:|---:|---|---:|
| 1 | 1 | DSA | 90 |
| 2 | 1 | SQL | 65 |
| 3 | 1 | ML | NULL |
| 4 | 2 | DSA | 50 |
| 5 | 2 | SQL | 80 |
| 6 | 3 | DSA | NULL |

Pass threshold 60, strong threshold 80 (example only). NULL means an ungraded attempt, not a failure.

## 3. Label rows

```sql
SELECT id, score,
       CASE WHEN score IS NULL THEN 'Pending'
            WHEN score >= 80 THEN 'Strong'
            WHEN score >= 60 THEN 'Pass'
            ELSE 'Needs practice' END AS result
FROM day10_attempts
ORDER BY id;
```

| id | score | result |
|---:|---:|---|
| 1 | 90 | Strong |
| 2 | 65 | Pass |
| 3 | NULL | Pending |
| 4 | 50 | Needs practice |
| 5 | 80 | Strong |
| 6 | NULL | Pending |

Check the order: placing score >=60 before score >=80 would also classify strong scores as Pass.

## 4. Conditional aggregation

Conditional aggregation computes summaries of selected rows in one group using CASE inside an aggregate function.

```sql
SUM(CASE WHEN score >= 60 THEN 1 ELSE 0 END)
COUNT(CASE WHEN score >= 60 THEN 1 END)
```

Both count qualifying rows for a nonempty group. COUNT skips NULL. Writing COUNT(CASE WHEN ... THEN 1 ELSE 0 END) counts all rows because zero is not NULL. This is a common interview mistake.

## 5. LEFT JOIN with unmatched rows

```sql
SELECT s.id, s.name, COUNT(a.id) AS attempts,
       SUM(CASE WHEN a.score >= 60 THEN 1 ELSE 0 END) AS passes,
       SUM(CASE WHEN a.score < 60 THEN 1 ELSE 0 END) AS failures,
       SUM(CASE WHEN a.id IS NOT NULL AND a.score IS NULL THEN 1 ELSE 0 END) AS pending
FROM day10_students s
LEFT JOIN day10_attempts a ON s.id = a.student_id
GROUP BY s.id, s.name
ORDER BY s.id;
```

| id | name | attempts | passes | failures | pending |
|---:|---|---:|---:|---:|---:|
| 1 | Asha | 3 | 2 | 0 | 1 |
| 2 | Ravi | 2 | 1 | 1 | 0 |
| 3 | Neha | 1 | 0 | 0 | 1 |
| 4 | Isha | 0 | 0 | 0 | 0 |

Why COUNT(a.id) instead of COUNT(*)? The LEFT JOIN produces a placeholder row even for a student with no attempts. COUNT(a.id) skips that NULL. The explicit a.id check also prevents treating the placeholder as pending.

## 6. Conditional percentage

```sql
SELECT subject, COUNT(score) AS graded,
       ROUND(100.0 * SUM(CASE WHEN score >= 60 THEN 1 ELSE 0 END)
             / NULLIF(COUNT(score), 0), 2) AS pass_pct
FROM day10_attempts
GROUP BY subject
ORDER BY subject;
```

| subject | graded | pass_pct |
|---|---:|---:|
| DSA | 2 | 50.00 |
| ML | 0 | NULL |
| SQL | 2 | 100.00 |

NULLIF prevents division by zero. 100.0 ensures decimal arithmetic in SQLite. The numerator counts passing attempts and denominator counts graded attempts, not pending ones. NULL means undefined percentage, not 0%.

## 7. Pivot-like reports

```sql
SELECT s.id, s.name,
       MAX(CASE WHEN a.subject = 'DSA' THEN a.score END) AS dsa_best,
       MAX(CASE WHEN a.subject = 'SQL' THEN a.score END) AS sql_best,
       MAX(CASE WHEN a.subject = 'ML' THEN a.score END) AS ml_best
FROM day10_students s
LEFT JOIN day10_attempts a ON s.id = a.student_id
GROUP BY s.id, s.name
ORDER BY s.id;
```

| id | name | dsa_best | sql_best | ml_best |
|---:|---|---:|---:|---:|
| 1 | Asha | 90 | 65 | NULL |
| 2 | Ravi | 50 | 80 | NULL |
| 3 | Neha | NULL | NULL | NULL |
| 4 | Isha | NULL | NULL | NULL |

MAX ignores NULL inputs; when all inputs are NULL, it returns NULL. This distinguishes a missing grade from score zero. To report first/latest instead of best, additional ordering logic is needed.

## 8. Combine CTE + CASE

The fifth query in the lab uses a CTE to compute per-student counts before returning a derived readiness label. This separates aggregation from presentation.

| Student | Passes | Status |
|---|---:|---|
| Asha | 2 | Milestone met |
| Ravi | 1 | Practice required |
| Neha | 0 | Practice required |
| Isha | 0 | Not started |

## 9. Independent exercise

1. Label 90+ as excellent; 80–89 strong; 60–79 pass; missing as pending.
2. Count attempts with scores >=80 per student, including zero-attempt students.
3. Calculate failure rate per subject among graded attempts only.
4. Make a report containing best score split by subject.
5. Add a student with a score of 0 and ensure it is not confused with NULL.
6. Explain why filtering a.score in WHERE can unintentionally remove unmatched students from a LEFT JOIN.

## 10. Interview recap

- CASE returns an expression; it is not a procedural IF statement.
- GROUP BY defines output grain; conditional aggregation counts categories per group.
- COUNT(*) counts rows; COUNT(column) ignores NULL.
- Use WHERE for pre-group filtering and HAVING for conditions on grouped results.
- Validate NULL, zero, no matching rows and duplicate attempts explicitly.

**Memory rule:** output grain → join keys → conditions → aggregate → NULL/zero tests → order.

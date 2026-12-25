# Day 11 — SQL Multi-table Joins and Aggregation

## 1. Relationships and grain

A primary key uniquely identifies a row. A foreign key represents a relationship to a key in another table. A one-to-many relationship allows several child rows for one parent. Grain is what a single output row represents, e.g. one student, one enrollment or one attempt.

```mermaid
erDiagram
    STUDENT ||--o{ ENROLLMENT : has
    COURSE ||--o{ ENROLLMENT : contains
    ENROLLMENT ||--o{ ATTEMPT : receives
```

Students and courses have a many-to-many relationship through enrollments. Attempts link to enrollments, not directly to course names. Use stable IDs; names may repeat.

Today's lab uses temporary SQLite tables and consistent synthetic relationships without foreign-key enforcement for portability of this exercise. In a persistent database, use actual foreign-key constraints and suitable indexes.

## 2. Dataset

Students: 1 Asha, 2 Ravi, 3 Neha, 4 Isha.
Courses: 10 DSA (4 credits), 20 SQL (3), 30 ML (3), 40 OS (3).

| enrollment_id | student | course | attempt scores |
|---:|---|---|---|
| 101 | Asha | DSA | 70, 90 |
| 102 | Asha | SQL | 85 |
| 103 | Ravi | DSA | 50 |
| 104 | Ravi | ML | NULL |
| 105 | Neha | SQL | No attempts |

Isha has no enrollment. OS has no enrollment. NULL means not graded. Pass threshold = 60 for the synthetic example.

## 3. Three-table join

```sql
SELECT e.enrollment_id, s.name, c.title, c.credits
FROM day11_enrollments e
JOIN day11_students s ON s.student_id = e.student_id
JOIN day11_courses c ON c.course_id = e.course_id
ORDER BY e.enrollment_id;
```

One row per enrollment: 101 Asha DSA 4; 102 Asha SQL 3; 103 Ravi DSA 4; 104 Ravi ML 3; 105 Neha SQL 3. INNER JOIN retains matching rows. Here every enrollment has valid student/course keys.

## 4. Join fan-out and double counting

If enrollment 101 joins to two attempts, it produces two rows. Counting credits after joining attempts gives Asha 4+4+3=11 instead of 7. This is a grain error, not an arithmetic mistake.

Avoid blindly using SUM(DISTINCT credits): two different courses could have identical credit values, and DISTINCT would incorrectly collapse them.

Correct approach: aggregate attempts to one row per enrollment before joining to the enrollment table.

```sql
WITH best AS (
    SELECT enrollment_id, MAX(score) AS best_score, COUNT(*) AS attempts
    FROM day11_attempts
    GROUP BY enrollment_id
)
SELECT e.enrollment_id, s.name, c.title,
       COALESCE(b.attempts,0) AS attempts, b.best_score
FROM day11_enrollments e
JOIN day11_students s ON s.student_id=e.student_id
JOIN day11_courses c ON c.course_id=e.course_id
LEFT JOIN best b ON b.enrollment_id=e.enrollment_id
ORDER BY e.enrollment_id;
```

| enrollment | student | course | attempts | best_score |
|---:|---|---|---:|---:|
| 101 | Asha | DSA | 2 | 90 |
| 102 | Asha | SQL | 1 | 85 |
| 103 | Ravi | DSA | 1 | 50 |
| 104 | Ravi | ML | 1 | NULL |
| 105 | Neha | SQL | 0 | NULL |

Notice the two NULL best scores have different meanings: one pending attempt vs no attempt.

## 5. Per-student report

Q3 in the lab starts from students (preserves Isha), joins enrollments and course credits, then joins best per enrollment. COUNT(e.enrollment_id) counts actual courses; COALESCE(SUM(c.credits),0) reports zero for none. Passed credits count an enrollment only if its best grade >=60.

| student | courses | enrolled_credits | passed_credits |
|---|---:|---:|---:|
| Asha | 2 | 7 | 7 |
| Ravi | 2 | 7 | 0 |
| Neha | 1 | 3 | 0 |
| Isha | 0 | 0 | 0 |

## 6. Per-course report and NULLs

Q4 starts from courses so OS remains in the result. Grade count uses COUNT(best_score), and AVG ignores missing values. We average one best score per enrolled student, not every attempt.

| course | enrolled | graded | average_best |
|---|---:|---:|---:|
| DSA | 2 | 2 | 70.00 |
| SQL | 2 | 1 | 85.00 |
| ML | 1 | 0 | NULL |
| OS | 0 | 0 | NULL |

Rounding occurs for display. Undefined average is NULL, not zero.

## 7. NOT EXISTS across multiple tables

```sql
SELECT s.student_id, s.name
FROM day11_students s
WHERE NOT EXISTS (
    SELECT 1
    FROM day11_enrollments e
    JOIN day11_attempts a ON a.enrollment_id=e.enrollment_id
    WHERE e.student_id=s.student_id AND a.score >= 60
)
ORDER BY s.student_id;
```

Returns Ravi, Neha, Isha. The subquery asks whether at least one actual passing attempt exists for that student. NOT EXISTS avoids the NULL pitfalls of some NOT IN expressions.

## 8. Independent practice

1. Reconstruct Q1 using only IDs as join keys.
2. Return each course and count of enrollments (including OS).
3. Return each student's total graded courses, using one best score per enrollment.
4. Find courses without any graded score.
5. Add a course worth 4 credits and enroll Asha; explain why SUM(DISTINCT credits) fails.
6. Predict the count of rows when enrollments join directly with attempts using LEFT JOIN.
7. Explain the effect of placing a.score>=60 in WHERE after a LEFT JOIN compared with ON.

**Interview recall:** Determine output grain first; identify join cardinality; preaggregate child records; validate duplicates, unmatched rows and NULL handling. Index foreign keys in production based on workload; inspect the execution plan before claiming performance gains.

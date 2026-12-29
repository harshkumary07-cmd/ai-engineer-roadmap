# Day 15 — SQL Interview Patterns: Joins, Correlated Subqueries and Ranking

## 1. Interview approach

Translate a question into an output grain, predicates, joins, aggregation, tie policy and NULL behavior. Write a small test dataset before optimizing. Today's SQLite exercise uses fictional salary units (not real salary data).

| Department | Employees with salaries |
|---|---|
| Engineering | Asha 900, Ravi 900, Neha 700 |
| Data | Isha 800, Dev 600 |
| Support | Kabir NULL |
| Research | none |

Mira has salary 500 but no assigned department; exclude such rows from department-relative comparisons. NULL salary means unknown, not zero.

## 2. LEFT JOIN and aggregation

```sql
SELECT d.id,d.name,COUNT(e.id) AS employees,
       COUNT(e.salary) AS known_salaries,
       ROUND(AVG(e.salary),2) AS average_salary
FROM day15_departments d
LEFT JOIN day15_employees e ON d.id=e.department_id
GROUP BY d.id,d.name
ORDER BY d.id;
```

| Department | Employees | Known salaries | Average |
|---|---:|---:|---:|
| Engineering | 3 | 3 | 833.33 |
| Data | 2 | 2 | 700 |
| Support | 1 | 0 | NULL |
| Research | 0 | 0 | NULL |

COUNT(e.id) counts actual employees. COUNT(e.salary) counts known values. AVG ignores NULL inputs but returns NULL for an all-missing or empty set. The LEFT JOIN preserves empty departments.

## 3. Correlated subquery

A correlated subquery refers to columns from the outer query. Conceptually it evaluates relative to each outer row, although the database optimizer may transform the execution.

```sql
SELECT e.id,e.name,e.salary
FROM day15_employees e
WHERE e.salary > (
    SELECT AVG(other.salary)
    FROM day15_employees other
    WHERE other.department_id=e.department_id
)
ORDER BY e.id;
```

Asha, Ravi and Isha earn above the known average of their assigned department. Neha and Dev do not. Kabir is unknown; Mira has NULL department_id. Comparisons against NULL yield unknown and the WHERE condition does not keep them.

## 4. Second distinct salary in each department

```sql
WITH ranked AS (
    SELECT id,name,department_id,salary,
           DENSE_RANK() OVER (
              PARTITION BY department_id ORDER BY salary DESC
           ) AS rnk
    FROM day15_employees
    WHERE salary IS NOT NULL AND department_id IS NOT NULL
)
SELECT d.name AS department,r.name,r.salary
FROM ranked r JOIN day15_departments d ON d.id=r.department_id
WHERE r.rnk=2
ORDER BY d.id,r.id;
```

Results: Engineering/Neha/700 and Data/Dev/600. DENSE_RANK includes all ties and has no gaps. A department with fewer than two distinct salaries has no matching rows. If the question requires the second employee rather than second distinct salary, use ROW_NUMBER with a deterministic tie-breaker.

## 5. Anti-join and missing data

```sql
SELECT d.id,d.name
FROM day15_departments d
WHERE NOT EXISTS (
    SELECT 1 FROM day15_employees e
    WHERE e.department_id=d.id AND e.salary IS NOT NULL
)
ORDER BY d.id;
```

Support and Research have no employee with a known salary. This is not the same as no employees, since Support has Kabir.

## 6. Compare a row against its department average using windows

AVG(salary) OVER(PARTITION BY department_id) preserves row-level detail. Calculate salary minus average in an outer SELECT.

| Employee | Salary | Difference |
|---|---:|---:|
| Asha | 900 | 66.67 |
| Ravi | 900 | 66.67 |
| Neha | 700 | -133.33 |
| Isha | 800 | 100.00 |
| Dev | 600 | -100.00 |

Do not round the average before computing the difference unless the reporting contract asks for that. Use appropriate decimal types for currency in a production database.

## 7. Independent practice

1. Return highest salary per department with ties.
2. Return only departments with two or more employees.
3. Return employees whose salary equals their department average.
4. Rewrite above-average query using a CTE of department averages joined by ID.
5. Add another employee at second salary and explain how rank output changes.
6. Explain WHERE versus HAVING and NULL behavior.

Use day15_practice.sql as a reference after attempting. Tested in SQLite. In production, select appropriate foreign keys, NOT NULL constraints and indexes; do not infer a performance advantage without measuring the execution plan.

# Day 18 — SQL Window Functions and Tie Handling

## 1. Definition

Window functions calculate a value for each row using related rows in a defined window. Unlike GROUP BY, they normally preserve individual input rows.

```sql
SUM(salary) OVER (PARTITION BY department)
```

This adds department total to every employee row. GROUP BY department would collapse rows into a department summary.

General syntax:

```sql
function(arguments) OVER (
    PARTITION BY column
    ORDER BY column
    ROWS BETWEEN ... AND ...
)
```

PARTITION BY divides rows into independent groups, ORDER BY defines analytic order, and a frame defines which rows are used by frame-sensitive functions. Final display order needs its own ORDER BY.

## 2. Ranking functions

Engineering salaries: Ana=900, Bob=900, Cara=700.

| Name | Salary | ROW_NUMBER | RANK | DENSE_RANK |
|---|---:|---:|---:|---:|
| Ana | 900 | 1 | 1 | 1 |
| Bob | 900 | 2 | 1 | 1 |
| Cara | 700 | 3 | 3 | 2 |

- ROW_NUMBER: distinct sequence number for each row; add a unique tie-breaker for deterministic order.
- RANK: tied values share rank, and gaps appear after ties.
- DENSE_RANK: tied values share rank, but distinct levels have consecutive ranks.

For ROW_NUMBER, order by salary DESC, employee_id. For salary-level RANK and DENSE_RANK, order only by salary DESC: adding employee_id would incorrectly destroy salary ties. Use a separate final ORDER BY for display.

## 3. Top N interpretation

"Top two employees" may mean exactly two rows or all employees tied at a qualifying level. Clarify which.

```sql
WITH ranked AS (
    SELECT employee_id, department, salary,
           DENSE_RANK() OVER (
               PARTITION BY department ORDER BY salary DESC
           ) AS salary_level
    FROM day18_employees
)
SELECT *
FROM ranked
WHERE salary_level <= 2;
```

This returns the top two distinct salary levels, potentially more than two employees. For only two employees, ROW_NUMBER with deterministic tie-breaking is appropriate. For ranks with competition-style gaps, use RANK. To filter window results, calculate them in a CTE/subquery first because WHERE operates before the window calculation at that query level.

## 4. Running totals: ROWS vs RANGE

For account A transactions:

| ID | Date | Amount | ROWS running | RANGE date peers |
|---:|---|---:|---:|---:|
| 1 | Jan 1 | 100 | 100 | 150 |
| 2 | Jan 1 | 50 | 150 | 150 |
| 3 | Jan 2 | 200 | 350 | 350 |
| 4 | Jan 4 | 25 | 375 | 375 |

ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW accumulates physical positions in the window order. Include transaction_id for deterministic ordering on duplicate dates.

RANGE BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW with ORDER BY txn_date includes peers with equal date. Both Jan 1 rows get 150. Specify the frame explicitly rather than depending on default frames.

## 5. LAG and LEAD

LAG retrieves an earlier ordered row's value within a partition; LEAD retrieves a later row. Default offset is 1, and the missing previous/next value defaults to NULL.

```sql
LAG(amount) OVER (
    PARTITION BY account_id ORDER BY txn_date, transaction_id
)
```

For account A, previous amounts are NULL, 100, 50, 200. Changes from previous are NULL, -50, 150, -175. Preserve NULL unless the problem explicitly defines a replacement. LAG follows row order, not necessarily previous calendar day.

## 6. Moving average

```sql
AVG(amount) OVER (
    PARTITION BY account_id ORDER BY txn_date, transaction_id
    ROWS BETWEEN 1 PRECEDING AND CURRENT ROW
)
```

This is the average of the current and preceding transaction, at most two rows. Account A: 100, 75, 125, 112.5. It is not a two-calendar-day rolling average; duplicate/missing dates make the distinction important.

## 7. Expected lab output

- Q1: Engineering row/rank/dense triples (1,1,1), (2,1,1), (3,3,2); Sales (1,1,1), (2,2,2), (3,2,2).
- Q2: all six sample employees, because each department has only two distinct salary levels.
- Q3: account A running rows 100,150,350,375; peer totals 150,150,350,375. Account B 10,40 for both.
- Q4: account A changes as above; account B NULL,20.
- Q5: account A averages as above; account B 10,20.

Execute the SQLite-compatible script in a fresh scratch database. It uses sample tables, not production records.

## 8. Independent interview practice

1. Return exactly one highest-paid employee per department, breaking ties by smallest employee_id.
2. Return all highest-paid employees per department, preserving ties.
3. Return the second distinct salary per department with DENSE_RANK.
4. Change one salary to add a third distinct level, predict Q2 output before running.
5. Calculate running account totals and compare ROWS to RANGE on duplicate dates.

Recall rule: define grain -> partition -> order -> tie policy -> frame -> filter -> display order. Explain each part before typing.

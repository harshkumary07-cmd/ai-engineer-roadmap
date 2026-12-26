# Day 12 — SQL Window Functions

## 1. What is a window function?

A window function calculates a value using a set of rows related to the current row, without collapsing all input rows into one group. Unlike GROUP BY aggregation, it can retain row-level details.

```sql
FUNCTION(...) OVER (
    PARTITION BY group_column
    ORDER BY sort_column
)
```

PARTITION BY divides the input into independent windows. ORDER BY within OVER defines the sequence used by the function, not necessarily the final display order. The outer ORDER BY controls result presentation. A window frame can further restrict the rows considered by some functions.

Prerequisites: GROUP BY, joins, NULL handling and CTEs. If those fail, revise Day 05–11 before ranking.

## 2. Dataset

| ID | student | subject | score |
|---:|---|---|---:|
| 1 | Asha | DSA | 90 |
| 2 | Ravi | DSA | 90 |
| 3 | Neha | DSA | 70 |
| 4 | Isha | DSA | 60 |
| 5 | Asha | SQL | 85 |
| 6 | Ravi | SQL | 80 |
| 7 | Neha | SQL | 80 |
| 8 | Isha | SQL | NULL |

Each row is one assessment attempt, not a unique student across all subjects. Filter pending grades (NULL) before ranking; decide business rules before assigning ranks.

## 3. ROW_NUMBER, RANK and DENSE_RANK

| Function | Ties | Example for scores 90,90,70,60 |
|---|---|---|
| ROW_NUMBER | Unique sequential number | 1,2,3,4 |
| RANK | Same rank for ties, gap after tie | 1,1,3,4 |
| DENSE_RANK | Same rank for ties, no gaps | 1,1,2,3 |

```sql
SELECT subject, student, score,
       ROW_NUMBER() OVER (PARTITION BY subject ORDER BY score DESC, attempt_id) AS row_num,
       RANK() OVER (PARTITION BY subject ORDER BY score DESC) AS score_rank,
       DENSE_RANK() OVER (PARTITION BY subject ORDER BY score DESC) AS dense_rank
FROM day12_results
WHERE score IS NOT NULL
ORDER BY subject, row_num;
```

| subject | student | score | row_num | rank | dense_rank |
|---|---|---:|---:|---:|---:|
| DSA | Asha | 90 | 1 | 1 | 1 |
| DSA | Ravi | 90 | 2 | 1 | 1 |
| DSA | Neha | 70 | 3 | 3 | 2 |
| DSA | Isha | 60 | 4 | 4 | 3 |
| SQL | Asha | 85 | 1 | 1 | 1 |
| SQL | Ravi | 80 | 2 | 2 | 2 |
| SQL | Neha | 80 | 3 | 2 | 2 |

Use an explicit unique tie-breaker for deterministic ROW_NUMBER. Do not add attempt_id to RANK or DENSE_RANK if equal scores should share a rank.

## 4. Top-N per group (interview pattern)

Window results cannot generally be filtered in the WHERE of the same SELECT in SQLite. Compute ranks in a CTE and filter outside.

```sql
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
```

DSA: Asha, Ravi, Neha. SQL: Asha, Ravi, Neha. Top two distinct score levels can yield more than two rows because ties are included. If exactly one winner is required, use ROW_NUMBER() and rn=1 with a tie-breaker.

## 5. Running totals (frame introduction)

```sql
SELECT subject, attempt_id, score,
       SUM(score) OVER (
           PARTITION BY subject ORDER BY attempt_id
           ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
       ) AS running_total
FROM day12_results
WHERE score IS NOT NULL
ORDER BY subject, attempt_id;
```

| subject | running totals |
|---|---|
| DSA | 90,180,250,310 |
| SQL | 85,165,245 |

ROWS specifies physical positions in the ordered window. Using an explicit frame avoids surprising peer-row behavior of default RANGE frames. Here attempt_id is unique and gives a deterministic order; it represents sequence for this synthetic dataset. In real event data use timestamp plus a stable tie-breaker.

## 6. Previous row (LAG)

```sql
SELECT subject, attempt_id, score,
       LAG(score) OVER (PARTITION BY subject ORDER BY attempt_id) AS previous_score
FROM day12_results
WHERE score IS NOT NULL
ORDER BY subject, attempt_id;
```

First graded row in each subject has no predecessor; default previous value is NULL. The filter means "previous graded attempt," not "previous attempt of any kind." LEAD looks ahead instead.

## 7. GROUP BY versus OVER

GROUP BY subject + AVG(score) produces one row per subject. AVG(score) OVER(PARTITION BY subject) produces an average beside each original row. Use GROUP BY first if the question asks for one row per student/course before a ranking, e.g. total sales per customer before ranking customers. Do not rank raw transactions when asked to rank total spend.

## 8. Independent assignments

1. Rank all graded attempts globally; remove PARTITION BY.
2. Return only second distinct score per subject, including ties.
3. Explain the difference between top two ranks and exactly two rows.
4. Show each graded score and subject average without collapsing rows.
5. Use LAG with an outer difference calculation; note first difference is NULL.
6. Add a tied top score and show how all three ranking functions change.

**Interview rule:** define the output grain, tie policy, partition, ordering and frame. Filter ranked output in an outer query.

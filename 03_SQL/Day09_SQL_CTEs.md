# Day 09 — Common Table Expressions (CTEs)

## 1. Definition

A common table expression is a named temporary result of a query that is available within one SQL statement. A CTE can improve readability by separating intermediate steps. It is not a permanently stored table and is not guaranteed to be physically materialized or faster than a subquery.

## 2. Basic syntax

```sql
WITH expensive_orders AS (
    SELECT * FROM day09_orders WHERE amount >= 300
)
SELECT order_id, amount
FROM expensive_orders
ORDER BY order_id;
```

The outer statement consumes the named query. A CTE has statement-level scope; define it again for a new statement.

## 3. Aggregation with CTE

```sql
WITH totals AS (
    SELECT customer_id, SUM(amount) AS total
    FROM day09_orders
    GROUP BY customer_id
)
SELECT customer_id, total
FROM totals
WHERE total > 500;
```

This divides aggregation and final filtering into logical steps. Filter groups with HAVING in a single query when that is simpler.

## 4. Chained CTEs

```sql
WITH totals AS (
    SELECT customer_id, SUM(amount) AS total
    FROM day09_orders GROUP BY customer_id
),
above_average AS (
    SELECT customer_id, total
    FROM totals WHERE total > (SELECT AVG(total) FROM totals)
)
SELECT c.name, a.total
FROM above_average AS a
JOIN day09_customers AS c ON a.customer_id = c.customer_id;
```

Separate CTE declarations with commas. Earlier CTEs can be referenced by later CTEs in these examples.

## 5. Unmatched customers and row grain

Build one row per customer first. Preserve customers with zero orders using LEFT JOIN, COUNT(order_id), and COALESCE(SUM(amount),0). COUNT(*) incorrectly counts the manufactured unmatched row as 1. If comparing against an average, define whether it is across ordering customers or all customers.

## 6. Independent exercises

1. List orders >= 300 using a CTE.
2. Compute customer totals > 500.
3. Compare customer totals with the average among ordering customers.
4. Include customers without orders and give their counts and totals.
5. Find all customers with the maximum total, including ties.

Use SQLite and synthetic data in day09_practice.sql. Predict results before executing. Recursive CTEs are outside today's scope.

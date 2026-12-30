# Day 16 — CTEs, Correlated Subqueries and EXISTS

## 1. Revision: subqueries

A subquery is a query nested inside another SQL statement. An uncorrelated subquery does not depend on external row values. A correlated subquery references an alias from the outer query; reason about it for each outer row, although the optimizer may transform its execution.

## 2. Sample business data

| ID | Product | Category | Price |
|---:|---|---|---:|
| 1 | Mouse | Accessories | 500 |
| 2 | Keyboard | Accessories | 1500 |
| 3 | Monitor | Displays | 8000 |
| 4 | Premium monitor | Displays | 12000 |
| 5 | Cable | Accessories | 200 |

Orders: product 1 quantities 2 and 1; product 2 quantity 2; product 3 quantity 1. Products 4 and 5 have no orders. Revenue uses the listed unit price for each product; an actual sales system should store historical order-line prices.

## 3. CTE

A common table expression is a named temporary query result scoped to one SQL statement, defined using WITH. It expresses intermediate logic; the engine need not materialize it.

```sql
WITH sales AS (
    SELECT product_id, SUM(quantity) AS units
    FROM day16_orders
    GROUP BY product_id
)
SELECT * FROM sales;
```

```text
orders -> group by product -> sales CTE -> join with products -> report
```

Use a LEFT JOIN and COALESCE to preserve products without orders and return zero units rather than NULL. See Q1 in the practice file.

Expected Q1:

| product_id | name | units | revenue |
|---:|---|---:|---:|
| 1 | Mouse | 3 | 1500 |
| 2 | Keyboard | 2 | 3000 |
| 3 | Monitor | 1 | 8000 |
| 4 | Premium monitor | 0 | 0 |
| 5 | Cable | 0 | 0 |

## 4. Correlated subquery

```sql
SELECT p.name, p.price
FROM day16_products p
WHERE p.price > (
    SELECT AVG(q.price)
    FROM day16_products q
    WHERE q.category = p.category
);
```

The inner AVG uses p.category from the outer row. Accessories average = 2200/3; Displays average = 10000. Only Keyboard and Premium monitor are above their respective averages.

Without the correlation predicate, the query compares every product against the overall average, answering a different question.

## 5. EXISTS and NOT EXISTS

```sql
SELECT p.name
FROM day16_products p
WHERE EXISTS (
    SELECT 1 FROM day16_orders o
    WHERE o.product_id = p.product_id
);
```

EXISTS is true if at least one matching row exists. The chosen value in SELECT 1 does not affect this existence check. NOT EXISTS finds unmatched entities and avoids the NULL-related pitfalls of NOT IN.

Expected ordered IDs: Q3 = 1,2,3; Q4 = 4,5.

## 6. Multiple CTEs

Define comma-separated CTEs inside a single WITH. A later CTE can refer to an earlier one. Q5 calculates product revenue (including zeros), computes the average revenue, then filters products above that benchmark.

Average revenue = (1500 + 3000 + 8000 + 0 + 0) / 5 = 2500.
Expected result: Keyboard (3000), Monitor (8000).

## 7. Practical assignment

Run the SQL file in a blank SQLite database or a compatible SQL editor. Recreate the database before rerunning the full script; the script intentionally does not drop existing tables.

Write independently:
1. Return products below their category's average price.
2. Return categories with at least one unsold product.
3. Add another order with quantity 2 for product 4; predict the updated Q1 and Q5 output before running.
4. Explain why the product report includes zero revenue and what would happen using INNER JOIN.

### Interview recap

CTEs improve readability, not automatically performance. A correlated subquery is defined by its outer reference. EXISTS tests the existence of a row; LEFT JOIN preserves unmatched left rows. Verify grain, NULL handling and tie conditions before optimizing queries.

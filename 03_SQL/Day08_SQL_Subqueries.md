# Day 08 — SQL Subqueries

## 1. Definition

A subquery is a query nested inside another SQL statement. It can provide a scalar value, a set of values, or rows for the outer query. These examples use SQLite; equivalent syntax applies broadly.

## 2. Scalar subquery

Find orders more expensive than the average order.

```sql
SELECT order_id, amount
FROM day08_orders
WHERE amount > (SELECT AVG(amount) FROM day08_orders)
ORDER BY order_id;
```

The inner query calculates one average; the outer query filters individual orders. A scalar subquery should logically return at most one value.

## 3. IN: set membership

```sql
SELECT name
FROM day08_customers
WHERE customer_id IN (
    SELECT customer_id FROM day08_orders WHERE amount >= 500
)
ORDER BY customer_id;
```

Duplicates inside the subquery do not duplicate customer rows. IN is membership, not a join.

## 4. EXISTS: correlated subquery

```sql
SELECT c.name
FROM day08_customers AS c
WHERE EXISTS (
    SELECT 1 FROM day08_orders AS o
    WHERE o.customer_id = c.customer_id
)
ORDER BY c.customer_id;
```

The inner query refers to the outer row. Conceptually EXISTS asks whether at least one matching row exists. A database optimizer may rewrite execution; do not assume physical execution is always one full inner scan per outer row.

## 5. Find unmatched rows

Use NOT EXISTS when looking for customers with no orders. It avoids the common NULL trap of NOT IN when its subquery includes NULL.

## 6. Subquery in FROM

A derived table first produces a result set, which the outer query can query. Use clear aliases and consistent row grain. For example, sum orders per customer before selecting customers whose total exceeds 500.

## 7. Practice

1. Orders strictly above average.
2. Customers with at least one order worth 500 or more.
3. Customers with no orders; test the unmatched row.
4. Customer totals over 500.
5. Compare EXISTS with LEFT JOIN + WHERE order_id IS NULL.

Run day08_practice.sql in a fresh SQLite connection. It creates only temporary demo tables. Explain each query before running the reference.

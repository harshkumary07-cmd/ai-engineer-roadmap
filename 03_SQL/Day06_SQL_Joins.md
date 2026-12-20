# Day 06 — SQL Joins: From Scratch to Interview Practice

**Prerequisites:** SELECT, WHERE, ORDER BY, GROUP BY, aggregates and NULL. Practice using locally created synthetic tables. The supplied script works on SQLite; no server or real customer records are needed.

## 1. Why joins?

Relational databases store connected information in separate tables to reduce duplication. A join combines rows according to a relationship.

**customers**

| customer_id (PK) | name |
|---:|---|
| 1 | Asha |
| 2 | Bharat |
| 3 | Chitra |
| 4 | Dev |

**orders**

| order_id (PK) | customer_id (FK) | amount |
|---:|---:|---:|
| 101 | 1 | 500 |
| 102 | 1 | 200 |
| 103 | 2 | 300 |
| 104 | 4 | 120 |

PK (primary key) identifies a row uniquely and cannot be NULL. FK (foreign key) references a key in another table. One customer can place many orders; each order belongs to one customer in this schema.

```text
customers                         orders
customer_id (PK)  1 ---------- * customer_id (FK)
name                               order_id (PK)
                                   amount
```

A join of one customer with two matching orders produces two result rows, not one. SQL joins operate on rows; a set-diagram analogy alone does not explain duplicate multiplicity.

## 2. INNER JOIN

Returns one row per matching pair. Customers without matching orders are excluded.

```sql
SELECT c.customer_id, c.name, o.order_id, o.amount
FROM customers AS c
INNER JOIN orders AS o
    ON c.customer_id = o.customer_id
ORDER BY o.order_id;
```

| customer_id | name | order_id | amount |
|---:|---|---:|---:|
| 1 | Asha | 101 | 500 |
| 1 | Asha | 102 | 200 |
| 2 | Bharat | 103 | 300 |
| 4 | Dev | 104 | 120 |

Aliases c and o make column origins clear and avoid ambiguous names.

## 3. LEFT JOIN

Preserves all rows from the left table, and adds right-side matches. If no match exists, right-side fields become NULL.

```sql
SELECT c.customer_id, c.name, o.order_id, o.amount
FROM customers AS c
LEFT JOIN orders AS o
    ON c.customer_id = o.customer_id
ORDER BY c.customer_id, o.order_id;
```

| customer_id | name | order_id | amount |
|---:|---|---:|---:|
| 1 | Asha | 101 | 500 |
| 1 | Asha | 102 | 200 |
| 2 | Bharat | 103 | 300 |
| 3 | Chitra | NULL | NULL |
| 4 | Dev | 104 | 120 |

### Find customers with no orders (anti-join)

```sql
SELECT c.name
FROM customers AS c
LEFT JOIN orders AS o
    ON c.customer_id = o.customer_id
WHERE o.order_id IS NULL;
```

Result: Chitra. Test the non-nullable primary key on the joined side, not a nullable business attribute.

## 4. RIGHT and FULL OUTER JOIN

- RIGHT JOIN preserves all rows from the right table. Rewrite it as LEFT JOIN with tables reversed if needed.
- FULL OUTER JOIN preserves unmatched rows on both sides as well as all matches.
- Support and syntax vary by database engine/version. The lab uses widely compatible SQLite constructs.

A full outer join can be reproduced with a left join plus unmatched right-hand rows using UNION ALL and an IS NULL check on a non-nullable key. It must preserve duplicates; using UNION can remove legitimate duplicate output rows.

## 5. CROSS JOIN

Every row of one table paired with every row of the other. There is no join key. Four customers × three products = 12 result rows. Useful for combinations, but accidental cross joins create an enormous result.

```sql
SELECT c.name, p.product_name
FROM customers AS c
CROSS JOIN products AS p
ORDER BY c.customer_id, p.product_id;
```

## 6. SELF JOIN

Join the same table with different aliases. Example employee and manager.

```sql
SELECT e.name AS employee, m.name AS manager
FROM employees AS e
LEFT JOIN employees AS m
    ON e.manager_id = m.employee_id
ORDER BY e.employee_id;
```

The manager may be NULL for the head of an organization. LEFT JOIN keeps that employee.

## 7. JOIN and aggregates

Report every customer with their order count and total spending:

```sql
SELECT c.customer_id, c.name,
       COUNT(o.order_id) AS order_count,
       COALESCE(SUM(o.amount), 0) AS total_amount
FROM customers AS c
LEFT JOIN orders AS o
    ON c.customer_id = o.customer_id
GROUP BY c.customer_id, c.name
ORDER BY c.customer_id;
```

| customer_id | name | order_count | total_amount |
|---:|---|---:|---:|
| 1 | Asha | 2 | 700 |
| 2 | Bharat | 1 | 300 |
| 3 | Chitra | 0 | 0 |
| 4 | Dev | 1 | 120 |

COUNT(*) would count Chitra's preserved row as one, even though there is no order. COUNT(o.order_id) ignores NULL. SUM over only NULL results is NULL; COALESCE converts it to zero for this report.

### Find customers spending at least 300

```sql
SELECT c.name, SUM(o.amount) AS total
FROM customers AS c
JOIN orders AS o ON c.customer_id = o.customer_id
GROUP BY c.customer_id, c.name
HAVING SUM(o.amount) >= 300
ORDER BY total DESC, c.customer_id;
```

Result: Asha 700, Bharat 300.

## 8. ON vs WHERE — essential interview trap

```sql
-- Keep every customer, but only match orders costing >= 300.
SELECT c.name, o.amount
FROM customers AS c
LEFT JOIN orders AS o
    ON c.customer_id = o.customer_id AND o.amount >= 300
ORDER BY c.customer_id, o.order_id;
```

Result: Asha 500, Bharat 300, Chitra NULL, Dev NULL.

Putting the threshold in WHERE instead filters the result **after** the LEFT JOIN. NULL >= 300 is UNKNOWN, so unmatched rows disappear. Only Asha 500 and Bharat 300 remain. WHERE can intentionally do this, but it does not preserve unmatched rows in this example.

## 9. Multi-table joins and cardinality

Customers -> Orders -> Products through an order_items bridge table. One order may contain multiple products; the bridge stores order_id and product_id.

Joining the order and line items repeats the order amount for each item. Do not blindly sum the order-level amount after a one-to-many line-item join. Aggregate at the correct grain (one row per order or actual item totals) first.

## 10. Logical query processing (simplified)

```text
FROM / JOIN / ON
       |
     WHERE
       |
    GROUP BY
       |
     HAVING
       |
     SELECT
       |
    ORDER BY
       |
     LIMIT
```

This explains query semantics; a database optimizer may physically execute operations in a different order.

## 11. Practical execution

Use [day06_practice.sql](day06_practice.sql) in SQLite, in an isolated session. It creates temporary tables with four customers, four orders, three products and four employees, and runs ten queries.

If sqlite3 CLI is installed, run from the repository root in CMD:

```cmd
sqlite3 :memory: < 03_SQL\day06_practice.sql
```

The script creates only temporary tables; use a fresh session for each execution. Do not run experiments against a production database.

## 12. Independent assignments

1. Return all orders and customer names ordered by amount descending.
2. Return every customer, including those with zero orders, with count and total.
3. Return names of customers whose order count exceeds one.
4. Find customers with no orders, using both LEFT JOIN and NOT EXISTS.
5. Find employee/manager pairs including the head of the organization.
6. Explain why WHERE amount >= 300 removes preserved NULL rows.
7. Add a new customer with no orders and predict which query results change.

## 13. Quick revision

| Join | Preserves |
|---|---|
| INNER | Matching pairs only |
| LEFT | Left rows, plus every matching right row |
| RIGHT | Right rows, plus every matching left row |
| FULL | Rows from both sides, with every matching pair |
| CROSS | All combinations |
| SELF | Same table in different roles, using a join type |

Always identify the expected result grain, verify join keys, consider NULL, and count rows after joining. Never use DISTINCT merely to hide a wrong join.

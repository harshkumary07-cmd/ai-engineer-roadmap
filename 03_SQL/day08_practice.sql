-- Day 08: isolated SQLite subqueries, synthetic data only.
CREATE TEMP TABLE day08_customers (
    customer_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TEMP TABLE day08_orders (
    order_id INTEGER PRIMARY KEY,
    customer_id INTEGER NOT NULL,
    amount INTEGER NOT NULL CHECK (amount >= 0)
);
INSERT INTO day08_customers VALUES (1,'Asha'),(2,'Bharat'),(3,'Chitra'),(4,'Dev');
INSERT INTO day08_orders VALUES (101,1,500),(102,1,200),(103,2,300),(104,4,120);

-- Q1: above-average orders (average = 280).
SELECT order_id, amount
FROM day08_orders
WHERE amount > (SELECT AVG(amount) FROM day08_orders)
ORDER BY order_id;

-- Q2: customers with an order >= 500.
SELECT name
FROM day08_customers
WHERE customer_id IN (SELECT customer_id FROM day08_orders WHERE amount >= 500)
ORDER BY customer_id;

-- Q3: customers with orders.
SELECT c.name
FROM day08_customers AS c
WHERE EXISTS (
    SELECT 1 FROM day08_orders AS o WHERE o.customer_id = c.customer_id
)
ORDER BY c.customer_id;

-- Q4: customers with no orders.
SELECT c.name
FROM day08_customers AS c
WHERE NOT EXISTS (
    SELECT 1 FROM day08_orders AS o WHERE o.customer_id = c.customer_id
)
ORDER BY c.customer_id;

-- Q5: totals above 500 using a derived table.
SELECT c.name, totals.total
FROM day08_customers AS c
JOIN (
    SELECT customer_id, SUM(amount) AS total
    FROM day08_orders GROUP BY customer_id
) AS totals ON totals.customer_id = c.customer_id
WHERE totals.total > 500
ORDER BY c.customer_id;

-- Day 09: temporary SQLite tables. Run in a fresh connection.
CREATE TEMP TABLE day09_customers (
    customer_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TEMP TABLE day09_orders (
    order_id INTEGER PRIMARY KEY,
    customer_id INTEGER NOT NULL,
    amount INTEGER NOT NULL CHECK (amount >= 0)
);
INSERT INTO day09_customers VALUES (1,'Asha'),(2,'Bharat'),(3,'Chitra'),(4,'Dev'),(5,'Esha');
INSERT INTO day09_orders VALUES (101,1,500),(102,1,200),(103,2,300),(104,4,120),(105,5,700);

-- Q1: expensive orders.
WITH expensive AS (
    SELECT order_id, amount FROM day09_orders WHERE amount >= 300
)
SELECT * FROM expensive ORDER BY order_id;

-- Q2: customer totals over 500.
WITH totals AS (
    SELECT customer_id, SUM(amount) AS total
    FROM day09_orders GROUP BY customer_id
)
SELECT customer_id, total FROM totals WHERE total > 500 ORDER BY customer_id;

-- Q3: above-average total among customers who ordered.
WITH totals AS (
    SELECT customer_id, SUM(amount) AS total
    FROM day09_orders GROUP BY customer_id
),
above_average AS (
    SELECT customer_id, total FROM totals
    WHERE total > (SELECT AVG(total) FROM totals)
)
SELECT c.name, a.total
FROM above_average AS a JOIN day09_customers AS c ON c.customer_id = a.customer_id
ORDER BY c.customer_id;

-- Q4: include customers with no orders.
WITH customer_summary AS (
    SELECT c.customer_id, c.name, COUNT(o.order_id) AS order_count,
           COALESCE(SUM(o.amount), 0) AS total
    FROM day09_customers AS c
    LEFT JOIN day09_orders AS o ON c.customer_id = o.customer_id
    GROUP BY c.customer_id, c.name
)
SELECT name, order_count, total FROM customer_summary ORDER BY customer_id;

-- Q5: highest total, keeping ties.
WITH totals AS (
    SELECT customer_id, SUM(amount) AS total
    FROM day09_orders GROUP BY customer_id
)
SELECT c.name, t.total FROM totals AS t
JOIN day09_customers AS c ON c.customer_id = t.customer_id
WHERE t.total = (SELECT MAX(total) FROM totals)
ORDER BY c.customer_id;

-- Day 13: analytical reports across joins, aggregates, CTEs and windows.
-- Use a disposable SQLite database. Values are imaginary units, not real money.
DROP TABLE IF EXISTS temp.day13_orders;
DROP TABLE IF EXISTS temp.day13_customers;
CREATE TEMP TABLE day13_customers (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TEMP TABLE day13_orders (
    id INTEGER PRIMARY KEY,
    customer_id INTEGER NOT NULL,
    order_date TEXT NOT NULL,
    amount INTEGER NOT NULL CHECK (amount >= 0),
    status TEXT NOT NULL CHECK (status IN ('completed','cancelled'))
);
INSERT INTO day13_customers VALUES (1,'Asha'),(2,'Ravi'),(3,'Neha'),(4,'Isha'),(5,'Dev');
INSERT INTO day13_orders VALUES
    (1,1,'2026-01-03',200,'completed'),
    (2,1,'2026-02-04',300,'completed'),
    (3,2,'2026-02-12',500,'completed'),
    (4,3,'2026-01-05',100,'completed'),
    (5,3,'2026-02-10',200,'completed'),
    (6,4,'2026-03-01',100,'completed'),
    (7,1,'2026-03-02',900,'cancelled');

-- Q1: Completed orders and spending for every customer, including zero activity.
SELECT c.id, c.name, COUNT(o.id) AS completed_orders,
       COALESCE(SUM(o.amount),0) AS total_spend
FROM day13_customers c
LEFT JOIN day13_orders o ON c.id=o.customer_id AND o.status='completed'
GROUP BY c.id,c.name
ORDER BY c.id;

-- Q2: Third highest distinct total spend among customers with completed orders.
WITH totals AS (
    SELECT customer_id, SUM(amount) AS total_spend
    FROM day13_orders WHERE status='completed'
    GROUP BY customer_id
), ranked AS (
    SELECT customer_id,total_spend,
           DENSE_RANK() OVER (ORDER BY total_spend DESC) AS spend_rank
    FROM totals
)
SELECT c.id,c.name,r.total_spend
FROM ranked r JOIN day13_customers c ON c.id=r.customer_id
WHERE r.spend_rank=3
ORDER BY c.id;

-- Q3: Top two distinct spend levels, including ties.
WITH totals AS (
    SELECT customer_id,SUM(amount) AS total_spend
    FROM day13_orders WHERE status='completed'
    GROUP BY customer_id
), ranked AS (
    SELECT customer_id,total_spend,
           DENSE_RANK() OVER (ORDER BY total_spend DESC) AS spend_rank
    FROM totals
)
SELECT c.id,c.name,r.total_spend,r.spend_rank
FROM ranked r JOIN day13_customers c ON c.id=r.customer_id
WHERE r.spend_rank <= 2
ORDER BY r.spend_rank,c.id;

-- Q4: Monthly completed revenue, cumulative revenue, and previous observed month's revenue.
WITH monthly AS (
    SELECT strftime('%Y-%m',order_date) AS month, SUM(amount) AS revenue
    FROM day13_orders WHERE status='completed'
    GROUP BY strftime('%Y-%m',order_date)
)
SELECT month,revenue,
       SUM(revenue) OVER (
           ORDER BY month ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
       ) AS cumulative,
       LAG(revenue) OVER (ORDER BY month) AS previous_observed_month
FROM monthly
ORDER BY month;

-- Q5: Customers without any completed order, including those with only cancelled orders.
SELECT c.id,c.name
FROM day13_customers c
WHERE NOT EXISTS (
    SELECT 1 FROM day13_orders o
    WHERE o.customer_id=c.id AND o.status='completed'
)
ORDER BY c.id;

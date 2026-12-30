-- Day 16: SQLite-compatible CTEs, correlated subqueries, and EXISTS.
-- Run in an empty scratch database (not a production database).
CREATE TABLE day16_products (
    product_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    category TEXT NOT NULL,
    price INTEGER NOT NULL
);
CREATE TABLE day16_orders (
    order_id INTEGER PRIMARY KEY,
    product_id INTEGER NOT NULL REFERENCES day16_products(product_id),
    quantity INTEGER NOT NULL CHECK (quantity > 0)
);
INSERT INTO day16_products VALUES
    (1, 'Mouse', 'Accessories', 500),
    (2, 'Keyboard', 'Accessories', 1500),
    (3, 'Monitor', 'Displays', 8000),
    (4, 'Premium monitor', 'Displays', 12000),
    (5, 'Cable', 'Accessories', 200);
INSERT INTO day16_orders VALUES
    (1, 1, 2), (2, 1, 1), (3, 2, 2), (4, 3, 1);

-- Q1: total units and revenue per product (including unsold).
WITH sales AS (
    SELECT product_id, SUM(quantity) AS units
    FROM day16_orders GROUP BY product_id
)
SELECT p.product_id, p.name, COALESCE(s.units, 0) AS units,
       p.price * COALESCE(s.units, 0) AS revenue
FROM day16_products p
LEFT JOIN sales s ON p.product_id = s.product_id
ORDER BY p.product_id;

-- Q2: products priced above their own category's average.
SELECT p.product_id, p.name, p.price
FROM day16_products p
WHERE p.price > (
    SELECT AVG(q.price)
    FROM day16_products q
    WHERE q.category = p.category
)
ORDER BY p.product_id;

-- Q3: products with at least one order.
SELECT p.product_id, p.name
FROM day16_products p
WHERE EXISTS (
    SELECT 1 FROM day16_orders o WHERE o.product_id = p.product_id
)
ORDER BY p.product_id;

-- Q4: products never ordered.
SELECT p.product_id, p.name
FROM day16_products p
WHERE NOT EXISTS (
    SELECT 1 FROM day16_orders o WHERE o.product_id = p.product_id
)
ORDER BY p.product_id;

-- Q5: products whose revenue is above the average revenue of all products.
WITH totals AS (
    SELECT p.product_id, p.name,
           p.price * COALESCE(SUM(o.quantity), 0) AS revenue
    FROM day16_products p
    LEFT JOIN day16_orders o ON p.product_id = o.product_id
    GROUP BY p.product_id, p.name, p.price
),
benchmark AS (
    SELECT AVG(revenue) AS average_revenue FROM totals
)
SELECT t.product_id, t.name, t.revenue
FROM totals t CROSS JOIN benchmark b
WHERE t.revenue > b.average_revenue
ORDER BY t.product_id;

-- Day 17: multi-table analytics. Run in an empty SQLite scratch database.
CREATE TABLE day17_customers (
    customer_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TABLE day17_orders (
    order_id INTEGER PRIMARY KEY,
    customer_id INTEGER NOT NULL REFERENCES day17_customers(customer_id),
    status TEXT NOT NULL CHECK (status IN ('completed', 'cancelled'))
);
CREATE TABLE day17_products (
    product_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    category TEXT NOT NULL
);
CREATE TABLE day17_items (
    order_id INTEGER NOT NULL REFERENCES day17_orders(order_id),
    product_id INTEGER NOT NULL REFERENCES day17_products(product_id),
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    unit_price INTEGER NOT NULL CHECK (unit_price >= 0),
    PRIMARY KEY (order_id, product_id)
);
CREATE TABLE day17_payments (
    payment_id INTEGER PRIMARY KEY,
    order_id INTEGER NOT NULL REFERENCES day17_orders(order_id),
    amount INTEGER NOT NULL CHECK (amount >= 0)
);
INSERT INTO day17_customers VALUES (1,'Asha'),(2,'Ravi'),(3,'Neha'),(4,'Omar');
INSERT INTO day17_orders VALUES
    (101,1,'completed'),(102,1,'cancelled'),
    (103,2,'completed'),(104,3,'completed');
INSERT INTO day17_products VALUES
    (1,'Mouse','Accessories'),(2,'Keyboard','Accessories'),
    (3,'Stand','Furniture'),(4,'Monitor','Displays');
INSERT INTO day17_items VALUES
    (101,1,2,100),(101,2,1,500),
    (102,2,1,500),(103,1,1,100),(103,3,2,200);
INSERT INTO day17_payments VALUES (1,101,300),(2,101,400),(3,103,100);

-- Q1: completed-order line details, one row per order/product.
SELECT o.order_id, c.name AS customer, p.name AS product,
       i.quantity, i.quantity*i.unit_price AS line_total
FROM day17_orders o
JOIN day17_customers c ON o.customer_id = c.customer_id
JOIN day17_items i ON o.order_id = i.order_id
JOIN day17_products p ON i.product_id = p.product_id
WHERE o.status = 'completed'
ORDER BY o.order_id, p.product_id;

-- Q2: per-customer completed order count and booked revenue, including zero.
WITH item_totals AS (
    SELECT order_id, SUM(quantity*unit_price) AS revenue
    FROM day17_items GROUP BY order_id
)
SELECT c.customer_id, c.name, COUNT(o.order_id) AS completed_orders,
       COALESCE(SUM(t.revenue),0) AS revenue
FROM day17_customers c
LEFT JOIN day17_orders o
    ON c.customer_id = o.customer_id AND o.status = 'completed'
LEFT JOIN item_totals t ON o.order_id = t.order_id
GROUP BY c.customer_id, c.name
ORDER BY c.customer_id;

-- Q3: completed orders with payments and balances. Aggregate independently.
WITH item_totals AS (
    SELECT order_id, SUM(quantity*unit_price) AS revenue
    FROM day17_items GROUP BY order_id
), payment_totals AS (
    SELECT order_id, SUM(amount) AS paid
    FROM day17_payments GROUP BY order_id
)
SELECT o.order_id, COALESCE(i.revenue,0) AS revenue,
       COALESCE(p.paid,0) AS paid,
       COALESCE(i.revenue,0)-COALESCE(p.paid,0) AS balance
FROM day17_orders o
LEFT JOIN item_totals i ON i.order_id = o.order_id
LEFT JOIN payment_totals p ON p.order_id = o.order_id
WHERE o.status = 'completed'
ORDER BY o.order_id;

-- Q4: revenue by product category, preserving categories with no sales.
WITH product_sales AS (
    SELECT i.product_id, SUM(i.quantity*i.unit_price) AS revenue
    FROM day17_items i
    JOIN day17_orders o ON o.order_id = i.order_id
    WHERE o.status = 'completed'
    GROUP BY i.product_id
)
SELECT p.category, COALESCE(SUM(s.revenue),0) AS revenue
FROM day17_products p
LEFT JOIN product_sales s ON p.product_id = s.product_id
GROUP BY p.category
ORDER BY p.category;

-- Q5: customer revenue with dense ranks, including ties.
WITH customer_totals AS (
    SELECT c.customer_id, c.name,
           COALESCE(SUM(i.quantity*i.unit_price),0) AS revenue
    FROM day17_customers c
    LEFT JOIN day17_orders o
        ON c.customer_id = o.customer_id AND o.status = 'completed'
    LEFT JOIN day17_items i ON o.order_id = i.order_id
    GROUP BY c.customer_id, c.name
)
SELECT customer_id, name, revenue,
       DENSE_RANK() OVER (ORDER BY revenue DESC) AS revenue_rank
FROM customer_totals
ORDER BY revenue_rank, customer_id;

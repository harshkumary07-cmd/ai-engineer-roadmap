-- Day 06: SQLite joins lab. Run in a new isolated connection.
-- Synthetic data only. The tables are temporary, not persistent.
CREATE TEMP TABLE customers (
    customer_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);

CREATE TEMP TABLE orders (
    order_id INTEGER PRIMARY KEY,
    customer_id INTEGER NOT NULL REFERENCES customers(customer_id),
    amount INTEGER NOT NULL CHECK (amount >= 0)
);

CREATE TEMP TABLE products (
    product_id INTEGER PRIMARY KEY,
    product_name TEXT NOT NULL
);

CREATE TEMP TABLE employees (
    employee_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    manager_id INTEGER REFERENCES employees(employee_id)
);

INSERT INTO customers VALUES
    (1, 'Asha'), (2, 'Bharat'), (3, 'Chitra'), (4, 'Dev');
INSERT INTO orders VALUES
    (101, 1, 500), (102, 1, 200), (103, 2, 300), (104, 4, 120);
INSERT INTO products VALUES
    (1, 'Notebook'), (2, 'Pen'), (3, 'Bag');
INSERT INTO employees VALUES
    (1, 'Mira', NULL), (2, 'Ravi', 1), (3, 'Sara', 1), (4, 'Ishan', 2);

-- Query 1: inner join
SELECT c.customer_id, c.name, o.order_id, o.amount
FROM customers AS c
INNER JOIN orders AS o ON c.customer_id = o.customer_id
ORDER BY o.order_id;

-- Query 2: left join, including a customer with no orders
SELECT c.customer_id, c.name, o.order_id, o.amount
FROM customers AS c
LEFT JOIN orders AS o ON c.customer_id = o.customer_id
ORDER BY c.customer_id, o.order_id;

-- Query 3: customers with no orders
SELECT c.name
FROM customers AS c
LEFT JOIN orders AS o ON c.customer_id = o.customer_id
WHERE o.order_id IS NULL
ORDER BY c.customer_id;

-- Query 4: aggregate after left join
SELECT c.customer_id, c.name, COUNT(o.order_id) AS order_count,
       COALESCE(SUM(o.amount), 0) AS total_amount
FROM customers AS c
LEFT JOIN orders AS o ON c.customer_id = o.customer_id
GROUP BY c.customer_id, c.name
ORDER BY c.customer_id;

-- Query 5: HAVING filters aggregated groups
SELECT c.name, SUM(o.amount) AS total
FROM customers AS c
JOIN orders AS o ON c.customer_id = o.customer_id
GROUP BY c.customer_id, c.name
HAVING SUM(o.amount) >= 300
ORDER BY total DESC, c.customer_id;

-- Query 6: filter matches inside ON; preserve all customers
SELECT c.name, o.amount
FROM customers AS c
LEFT JOIN orders AS o ON c.customer_id = o.customer_id AND o.amount >= 300
ORDER BY c.customer_id, o.order_id;

-- Query 7: filter joined rows using WHERE; NULL rows are removed
SELECT c.name, o.amount
FROM customers AS c
LEFT JOIN orders AS o ON c.customer_id = o.customer_id
WHERE o.amount >= 300
ORDER BY c.customer_id, o.order_id;

-- Query 8: cross join creates all combinations
SELECT c.name, p.product_name
FROM customers AS c
CROSS JOIN products AS p
ORDER BY c.customer_id, p.product_id;

-- Query 9: self join for manager names
SELECT e.name AS employee, m.name AS manager
FROM employees AS e
LEFT JOIN employees AS m ON e.manager_id = m.employee_id
ORDER BY e.employee_id;

-- Query 10: full outer join emulation via unmatched right rows.
-- Given the sample referential data, all orders have customers.
SELECT c.customer_id, c.name, o.order_id
FROM customers AS c
LEFT JOIN orders AS o ON c.customer_id = o.customer_id
UNION ALL
SELECT c.customer_id, c.name, o.order_id
FROM orders AS o
LEFT JOIN customers AS c ON c.customer_id = o.customer_id
WHERE c.customer_id IS NULL
ORDER BY 1, 3;

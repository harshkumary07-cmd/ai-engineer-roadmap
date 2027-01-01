-- Day 18 — Window functions and ties. Run in an empty SQLite scratch DB.
CREATE TABLE day18_employees (
    employee_id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    department TEXT NOT NULL,
    salary INTEGER NOT NULL
);
INSERT INTO day18_employees VALUES
    (1,'Ana','Engineering',900),(2,'Bob','Engineering',900),
    (3,'Cara','Engineering',700),(4,'Dev','Sales',800),
    (5,'Esha','Sales',600),(6,'Farah','Sales',600);

CREATE TABLE day18_transactions (
    transaction_id INTEGER PRIMARY KEY,
    account_id TEXT NOT NULL,
    txn_date TEXT NOT NULL,
    amount INTEGER NOT NULL
);
INSERT INTO day18_transactions VALUES
    (1,'A','2027-01-01',100),(2,'A','2027-01-01',50),
    (3,'A','2027-01-02',200),(4,'A','2027-01-04',25),
    (5,'B','2027-01-01',10),(6,'B','2027-01-03',30);

-- Q1: rank employees within department. Only row_number breaks salary ties.
SELECT employee_id, name, department, salary,
       ROW_NUMBER() OVER (
           PARTITION BY department ORDER BY salary DESC, employee_id
       ) AS row_num,
       RANK() OVER (
           PARTITION BY department ORDER BY salary DESC
       ) AS salary_rank,
       DENSE_RANK() OVER (
           PARTITION BY department ORDER BY salary DESC
       ) AS dense_salary_rank
FROM day18_employees
ORDER BY department, row_num;

-- Q2: top two distinct salary levels in each department, including all ties.
WITH ranked AS (
    SELECT employee_id, name, department, salary,
           DENSE_RANK() OVER (
               PARTITION BY department ORDER BY salary DESC
           ) AS salary_level
    FROM day18_employees
)
SELECT department, employee_id, name, salary, salary_level
FROM ranked
WHERE salary_level <= 2
ORDER BY department, salary_level, employee_id;

-- Q3: row-by-row total versus peer-day total.
SELECT account_id, transaction_id, txn_date, amount,
       SUM(amount) OVER (
           PARTITION BY account_id ORDER BY txn_date, transaction_id
           ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
       ) AS running_rows,
       SUM(amount) OVER (
           PARTITION BY account_id ORDER BY txn_date
           RANGE BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
       ) AS running_date_peers
FROM day18_transactions
ORDER BY account_id, txn_date, transaction_id;

-- Q4: compare amount to previous transaction per account.
WITH prior AS (
    SELECT account_id, transaction_id, amount,
           LAG(amount) OVER (
               PARTITION BY account_id ORDER BY txn_date, transaction_id
           ) AS previous_amount
    FROM day18_transactions
)
SELECT account_id, transaction_id, amount, previous_amount,
       amount - previous_amount AS change_from_previous
FROM prior
ORDER BY account_id, transaction_id;

-- Q5: trailing two-transaction average (not a two-day window).
SELECT account_id, transaction_id, amount,
       AVG(amount) OVER (
           PARTITION BY account_id ORDER BY txn_date, transaction_id
           ROWS BETWEEN 1 PRECEDING AND CURRENT ROW
       ) AS trailing_two_average
FROM day18_transactions
ORDER BY account_id, txn_date, transaction_id;

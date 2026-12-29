-- Day 15: SQL interview patterns, synthetic department/employee data.
-- Execute in a disposable SQLite database; temporary tables only.
DROP TABLE IF EXISTS temp.day15_employees;
DROP TABLE IF EXISTS temp.day15_departments;
CREATE TEMP TABLE day15_departments (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL
);
CREATE TEMP TABLE day15_employees (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    department_id INTEGER,
    salary INTEGER CHECK(salary >= 0)
);
INSERT INTO day15_departments VALUES (1,'Engineering'),(2,'Data'),(3,'Support'),(4,'Research');
INSERT INTO day15_employees VALUES
    (1,'Asha',1,900),(2,'Ravi',1,900),(3,'Neha',1,700),
    (4,'Isha',2,800),(5,'Dev',2,600),(6,'Kabir',3,NULL),
    (7,'Mira',NULL,500);

-- Q1: department headcount and known-salary average, including empty departments.
SELECT d.id,d.name,COUNT(e.id) AS employees,COUNT(e.salary) AS known_salaries,
       ROUND(AVG(e.salary),2) AS average_salary
FROM day15_departments d
LEFT JOIN day15_employees e ON d.id=e.department_id
GROUP BY d.id,d.name
ORDER BY d.id;

-- Q2: employees earning above their own department's known-salary average.
SELECT e.id,e.name,e.salary
FROM day15_employees e
WHERE e.salary > (
    SELECT AVG(other.salary)
    FROM day15_employees other
    WHERE other.department_id=e.department_id
)
ORDER BY e.id;

-- Q3: second distinct known salary per department, ties included.
WITH ranked AS (
    SELECT id,name,department_id,salary,
           DENSE_RANK() OVER (PARTITION BY department_id ORDER BY salary DESC) AS rnk
    FROM day15_employees
    WHERE salary IS NOT NULL AND department_id IS NOT NULL
)
SELECT d.name AS department,r.name,r.salary
FROM ranked r JOIN day15_departments d ON d.id=r.department_id
WHERE r.rnk=2
ORDER BY d.id,r.id;

-- Q4: departments without any employee with a known salary.
SELECT d.id,d.name
FROM day15_departments d
WHERE NOT EXISTS (
    SELECT 1 FROM day15_employees e
    WHERE e.department_id=d.id AND e.salary IS NOT NULL
)
ORDER BY d.id;

-- Q5: department-relative salary for each assigned employee with known salary.
WITH comparison AS (
    SELECT id,name,department_id,salary,
           AVG(salary) OVER (PARTITION BY department_id) AS dept_avg
    FROM day15_employees
    WHERE salary IS NOT NULL AND department_id IS NOT NULL
)
SELECT id,name,salary,ROUND(salary-dept_avg,2) AS above_average
FROM comparison
ORDER BY id;

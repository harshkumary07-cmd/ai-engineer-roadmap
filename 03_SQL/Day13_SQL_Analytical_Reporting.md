# Day 13 — Analytical SQL Reporting and Interview Patterns

## 1. Business question first

Analytical SQL turns rows into actionable summaries. First determine output grain (one customer, one month, one order), then filters, joins, aggregates, ranking and order. This lab uses fictional order data.

```mermaid
flowchart TD
    A[Identify grain and filters] --> B[Join on IDs]
    B --> C[Aggregate to desired grain]
    C --> D[Rank or calculate window metric]
    D --> E[Filter and order result]
    E --> F[Check ties and unmatched rows]
```

## 2. Dataset

| Customer ID | Name | Completed order amounts |
|---:|---|---|
| 1 | Asha | 200,300 |
| 2 | Ravi | 500 |
| 3 | Neha | 100,200 |
| 4 | Isha | 100 |
| 5 | Dev | none |

Asha also has a cancelled order of 900; exclude it. Order dates in the SQL file allow monthly reports. Amounts are synthetic integer units.

## 3. Complete customer report

```sql
SELECT c.id,c.name,COUNT(o.id) AS completed_orders,
       COALESCE(SUM(o.amount),0) AS total_spend
FROM day13_customers c
LEFT JOIN day13_orders o
  ON c.id=o.customer_id AND o.status='completed'
GROUP BY c.id,c.name
ORDER BY c.id;
```

| Customer | Completed orders | Spend |
|---|---:|---:|
| Asha | 2 | 500 |
| Ravi | 1 | 500 |
| Neha | 2 | 300 |
| Isha | 1 | 100 |
| Dev | 0 | 0 |

The status condition belongs in ON for this report, so the LEFT JOIN retains Dev. Putting o.status='completed' in WHERE would remove unmatched rows. COUNT(o.id) skips the unmatched placeholder. COALESCE converts NULL sum to zero because the policy explicitly defines no completed spending as zero.

## 4. Interview pattern: third highest total spending

The business question asks for third highest **distinct** total among customers with completed orders. This requires aggregating orders before ranking customers.

```sql
WITH totals AS (
    SELECT customer_id,SUM(amount) AS total_spend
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
```

| Customer | Total | Dense rank |
|---|---:|---:|
| Asha | 500 | 1 |
| Ravi | 500 | 1 |
| Neha | 300 | 2 |
| Isha | 100 | 3 |

Answer: Isha, 100. If several customers tie at third level, all are returned. If fewer than three distinct levels, return no rows. ROW_NUMBER would return one deterministic row if tie-breaker provided; RANK would skip rank 2 after the first tie. Neither matches the specified rule.

Q3 in the lab uses the same pattern for top two distinct levels: Asha, Ravi and Neha.

## 5. Monthly reporting

```sql
WITH monthly AS (
    SELECT strftime('%Y-%m',order_date) AS month,SUM(amount) AS revenue
    FROM day13_orders WHERE status='completed'
    GROUP BY strftime('%Y-%m',order_date)
)
SELECT month,revenue,
       SUM(revenue) OVER(
           ORDER BY month ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW
       ) AS cumulative,
       LAG(revenue) OVER (ORDER BY month) AS previous_observed_month
FROM monthly
ORDER BY month;
```

| Month | Revenue | Cumulative | Previous observed month |
|---|---:|---:|---:|
| 2026-01 | 300 | 300 | NULL |
| 2026-02 | 1000 | 1300 | 300 |
| 2026-03 | 100 | 1400 | 1000 |

SQLite uses strftime to derive year-month from ISO date strings. Other database dialects may use different date functions. Missing months are absent, so LAG refers to the previous observed period, not necessarily the prior calendar month. A full calendar table is needed for zero-filled missing months.

## 6. Absence of qualifying activity

NOT EXISTS returns customers with no matching completed order. Here Dev has none. This is different from "no orders at all" if a customer has only cancelled orders.

## 7. Independent assignments

1. Return customers with completed total >=300, using HAVING on the grouped result.
2. Return the second distinct total with ties.
3. Add a customer with only cancelled orders; verify Q1 and Q5.
4. Add a second customer tied at rank 3; verify both are returned.
5. Compute monthly revenue change using LAG; first month change remains NULL.
6. Explain why ranking raw order amounts fails for a total-per-customer question.

**Interview checklist:** output grain, meaningful filters, join keys, correct aggregate, ties, nulls and missing periods.

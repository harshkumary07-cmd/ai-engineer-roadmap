# Day 17 — Multi-Table Analytical Query Practice

## 1. Data relationships

A customer's orders can contain many line items. A product can appear in many items. An order can also have multiple payment rows.

```text
customers (1) -> (many) orders
orders (1)    -> (many) items
products (1) -> (many) items
orders (1)    -> (many) payments
```

Grain means what one row represents. Before joining, identify the grain of each table and of the requested result.

| Table | Grain |
|---|---|
| customers | One customer |
| orders | One order |
| items | One product line per order/product |
| products | One product |
| payments | One recorded payment |

We store price on the item, because historical sale prices need not equal current product prices. The example uses integer currency units and assumes all payment entries represent successful payments with no refunds. These simplified assumptions are not sufficient for real financial reporting.

## 2. Sample data

| Order | Customer | Status | Item-line totals | Payments |
|---:|---|---|---|---|
| 101 | Asha | completed | 200 + 500 | 300 + 400 |
| 102 | Asha | cancelled | 500 | none |
| 103 | Ravi | completed | 100 + 400 | 100 |
| 104 | Neha | completed | no items | none |

Omar has no orders. Monitor has no sales. Order 104 intentionally illustrates a missing-item edge case.

## 3. Q1: join four tables for completed line details

Use INNER JOIN from orders to customers, items and products. Filter completed orders. Result grain: one row per order/product line.

| Order | Customer | Product | Quantity | Line total |
|---:|---|---|---:|---:|
| 101 | Asha | Mouse | 2 | 200 |
| 101 | Asha | Keyboard | 1 | 500 |
| 103 | Ravi | Mouse | 1 | 100 |
| 103 | Ravi | Stand | 2 | 400 |

Order 104 is absent because it has no items; cancelled order 102 is removed by the status filter.

## 4. Q2: preserve every customer including zero sales

Aggregate item revenue per order first; then LEFT JOIN customers to completed orders and totals.

```sql
LEFT JOIN day17_orders o
  ON c.customer_id = o.customer_id AND o.status = 'completed'
```

Putting o.status = 'completed' in WHERE instead would discard null-extended rows, removing customers without completed orders. COUNT(o.order_id) counts matched orders; COUNT(*) includes the unmatched row and can misleadingly return 1 for a customer with no orders.

| Customer | Orders | Revenue |
|---|---:|---:|
| Asha | 1 | 700 |
| Ravi | 1 | 500 |
| Neha | 1 | 0 |
| Omar | 0 | 0 |

The intentional missing-item order still counts as completed under this sample contract. In a real system, additionally flag incomplete orders rather than interpreting missing line items as genuine zero booked revenue.

## 5. Q3: avoid join fan-out

One order with two items and two payments creates four rows if both child tables are joined directly. Summing line totals would count each item twice; summing payments would count each payment twice.

```text
                 items: 2 rows
order 101 -> join               -> 2 x 2 = 4 rows
                 payments: 2 rows

Correct: aggregate items by order_id
         aggregate payments by order_id
         join the two one-row-per-order results
```

For order 101, the bad join yields 1400 revenue and 1400 paid instead of 700 each. DISTINCT on amounts is not a universal solution: two legitimate transactions can have equal amounts.

| Order | Revenue | Paid | Balance |
|---:|---:|---:|---:|
| 101 | 700 | 700 | 0 |
| 103 | 500 | 100 | 400 |
| 104 | 0 | 0 | 0 |

A negative balance in another dataset might represent an overpayment; do not blindly clip it. Real payment reconciliation requires refunds, currency, statuses and timing.

## 6. Q4: category revenue

Aggregate completed sales per product first, then LEFT JOIN products and group by category. Expect Accessories 800, Displays 0, Furniture 400.

## 7. Q5: ranking with ties

Compute revenue per customer then DENSE_RANK over revenue descending. Do not include customer ID in the ranking expression if equal revenue should share a rank; use ID in the final ORDER BY for deterministic output.

| Customer | Revenue | Dense rank |
|---|---:|---:|
| Asha | 700 | 1 |
| Ravi | 500 | 2 |
| Neha | 0 | 3 |
| Omar | 0 | 3 |

## 8. Independent SQL exercises

1. Return customers with no completed orders using NOT EXISTS.
2. Return all completed orders where revenue exceeds paid amount.
3. Add a payment of 200 for order 103. Predict how the balance changes before running Q3.
4. Add a second order for Asha and a new item line. Ensure Q2 counts orders, not items.
5. Find products never sold in completed orders, including products appearing only in cancelled orders.

Run the provided script in an empty scratch SQLite database. It uses standard joins/CTEs/window ranking and SQLite-compatible DDL; use a modern database supporting DENSE_RANK. Avoid re-running schema creation in an already initialized database.

## 9. Interview checklist

Define grain -> inspect cardinality -> select join types -> filter at proper stage -> aggregate at correct grain -> handle NULL -> check ties -> validate using manual expected output.

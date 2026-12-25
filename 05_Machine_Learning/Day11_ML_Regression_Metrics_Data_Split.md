# Day 11 — Regression Evaluation and Data Splitting

## 1. Why evaluate on unseen data?

Training fits parameters to observed data. Evaluation estimates how a model behaves on observations it did not use during fitting. A small training error is not proof of future performance.

```mermaid
flowchart TD
    A[Data + target] --> B[Split before learned preprocessing]
    B --> C[Training]
    B --> D[Validation]
    B --> E[Test]
    C --> F[Fit preprocessing and model]
    D --> G[Choose model and settings]
    F --> G
    G --> H[Finalize model]
    H --> I[Evaluate once on untouched test]
    E --> I
```

Validation is optional for a fixed educational model; if selecting settings/models using data, use a validation set or cross-validation. Keep test data untouched until final evaluation.

## 2. Split strategies

| Strategy | Appropriate when | Caution |
|---|---|---|
| Seeded random split | Independent, exchangeable rows | Duplicates or related rows can leak |
| Group split | Repeated users, patients, devices | Keep entire groups in one partition |
| Chronological split | Future forecasting | Train on earlier observations, test on later |
| Cross-validation | Small datasets, model selection | Respect group/time structure; preprocess within folds |

Common illustrative partitions are 80/20 (train/test) or 70/15/15 (train/validation/test); there is no universal ratio. Dataset size, dependence and the deployment scenario determine the choice. A seed makes a split repeatable, not automatically representative.

## 3. Regression errors (Day 09 review)

For actual targets y_i and predictions p_i:

- Residual e_i = y_i - p_i.
- MAE = (sum |e_i|)/n. Average magnitude, same unit as target.
- MSE = (sum e_i^2)/n. Penalizes larger residuals more, squared target units.
- RMSE = sqrt(MSE). Same units as target; still sensitive to large errors.
- R-squared = 1 - SSE/SST. SSE = sum((y_i-p_i)^2), SST = sum((y_i-mean(y))^2), where mean(y) is the evaluation set's actual mean.

R-squared is a relative squared-error score, not a percentage of exact predictions. It may be negative when evaluation predictions are worse in SSE than predicting the evaluation target mean. It is undefined for constant evaluation targets; the lab returns None rather than hiding the mathematical issue. The mean of the evaluation targets is used only in the R-squared denominator, NOT as a real predictive baseline.

## 4. Manual example

| actual | predicted | residual | absolute error | squared error |
|---:|---:|---:|---:|---:|
| 10 | 9 | 1 | 1 | 1 |
| 12 | 15 | -3 | 3 | 9 |
| 14 | 14 | 0 | 0 | 0 |
| Sum | | -2 | 4 | 10 |

MAE = 4/3 = 1.3333. MSE = 10/3 = 3.3333. RMSE = sqrt(10/3) = 1.8257.

Mean actual = 12. SST = (10-12)^2 + (12-12)^2 + (14-12)^2 = 8. R-squared = 1-10/8 = -0.25.

This negative score does not mean the model has -25% accuracy; its squared error is 25% larger than the evaluation-mean benchmark.

## 5. Baseline versus model

Use the Day 10 training mean as a constant predictor, computed from training labels only. Compute metrics for both baseline and model on exactly the same held-out rows. If selecting a model based on results, use validation rather than the final test set.

A real dataset may show a different conclusion under another split. Always report the number of observations and how the split was made.

## 6. From-scratch practical

The lab generates a small synthetic dataset, makes a seeded split of distinct row indices, and fits simple OLS only on training rows:

- x = 1..12; y = 2*x + 1 + a fixed illustrative noise term.
- Training = nine rows, held-out test = three rows.
- Constant baseline = mean of training y.
- OLS slope/intercept from Day 10.
- Print held-out predictions, MAE, MSE, RMSE and R-squared.

The random split is an educational illustration for independent synthetic rows. This toy data does not establish real-world predictive ability. In production, time/group dependence may require a different split.

## 7. Interpreting and diagnosing errors

```text
Train error small + test error large  → possible overfitting or split mismatch
Train and test errors both large     → possible underfitting / weak features / noise
Both small                          → investigate leakage and generalization
```

These are clues, not guarantees. Compare similar metrics, sample sizes, distributions and baselines. Examine residuals by input range and relevant groups. A model may perform poorly for a subgroup despite a good overall metric.

## 8. Independent assignments

1. Calculate all four metrics for actual=[3,5,7], predicted=[2,5,9].
2. Explain why test labels must not compute imputation statistics.
3. Repeat the seeded split; check disjoint indices and complete coverage.
4. Fit the baseline independently, then predict and evaluate.
5. Create a constant-target example and explain why R-squared is undefined.
6. Describe the right split for repeated samples from one device and for next-week forecasting.
7. Report the comparison and explicitly state that it is synthetic.

**Interview rule:** choose evaluation based on deployment, prevent leakage, compare with a simple baseline, report limitations.

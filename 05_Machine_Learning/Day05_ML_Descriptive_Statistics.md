# Day 05 — ML Mathematics: Descriptive Statistics

**AI Engineer Journey | Harsh Kumar | ML foundations**

Prerequisites: Day 01–04 ML concepts, features/targets, data quality, train/test separation and basic Python functions. These statistics describe observed data; they are not model performance claims.

## 1. Why statistics for ML?

Statistics helps summarize datasets, investigate distributions, identify data issues and compare models. Descriptive statistics summarizes observations. Inferential statistics draws uncertain conclusions about a wider population from samples and assumptions.

A population is the full group of interest; a sample is a subset. Distinguish population quantities from sample estimates.

## 2. Measures of central tendency

Dataset: [2, 4, 4, 6, 9].

### Mean

Arithmetic mean = sum of values / count.

(2 + 4 + 4 + 6 + 9) / 5 = 5.

Mean uses every observation and is sensitive to extreme values.

### Median

Sort the observations. For odd n, take middle value; for even n, average the two middle values. Here median = 4.

Median is more resistant to extreme values than mean. For [1,2,3,100], median=2.5 while mean=26.5.

### Mode

Most frequently occurring value(s). Here mode = 4. If frequencies tie, multiple modes can exist. In a dataset of all distinct values, every value ties at frequency 1; there is no uniquely informative mode.

| Measure | Best use / limitation |
| --- | --- |
| Mean | Quantitative summary; affected by outliers |
| Median | Center for skewed distributions; robust to extreme values |
| Mode | Common category/value; ties possible |

## 3. Measures of dispersion

Dispersion describes spread.

### Range

Maximum minus minimum = 9 - 2 = 7. Sensitive to extreme values.

### Population variance

Average squared deviation from population mean:

`variance_pop = sum((x - mean)^2) / n`

| x | x - 5 | Squared difference |
| ---: | ---: | ---: |
| 2 | -3 | 9 |
| 4 | -1 | 1 |
| 4 | -1 | 1 |
| 6 | 1 | 1 |
| 9 | 4 | 16 |

Sum squared deviations = 28. Population variance = 28/5 = 5.6.

### Sample variance

For at least two observations, the usual unbiased estimator of population variance under independent identically distributed sampling uses n-1 instead of n.

`variance_sample = sum((x - sample_mean)^2) / (n - 1)`

In this dataset, sample variance = 28/4 = 7. Do not mix denominators without clarifying whether the dataset represents a complete population or an estimate from a sample.

### Standard deviation

Square root of variance. In the same units as the original values.

Population standard deviation = sqrt(5.6) ≈ 2.3664.
Sample standard deviation = sqrt(7) ≈ 2.6458.

## 4. Standardization (train-only)

For a numerical feature, z = (x - training_mean) / training_standard_deviation.

Training values: 10,20,30. Mean=20, population SD≈8.165. The value 30 becomes ≈1.225. A constant training column has SD=0; this educational lab rejects it rather than dividing by zero.

Fit mean and SD on training observations only. Apply exactly those stored statistics to held-out observations. Do not fit new parameters on test data.

```mermaid
flowchart LR
    A[Training values] --> B[Fit mean and SD]
    B --> C[Transform train]
    B --> D[Transform test]
    E[Held-out values] --> D
```

Standardized held-out data does not necessarily have mean zero or SD one. Test performance cannot be inferred from train scaling alone.

## 5. Min-max comparison

Min-max: (x - train_min)/(train_max - train_min). Standardization: center by mean, scale by SD. Both depend on train-only statistics and neither is mandatory for every algorithm. Tree-based models often don't require these transformations; distance- and gradient-based models may benefit.

## 6. Practical lab

```cmd
python 05_Machine_Learning/day05_ml_statistics.py
```

Uses Python standard library, a small synthetic dataset, manual mean/median/variance, mode counts, and a train-only standardization function. It validates finite numeric values, rejects empty data and invalid constant scaling. The lab is not a statistical inference study or a trained model.

Expected descriptive results on [2,4,4,6,9]: mean 5, median 4, mode [4], pop variance 5.6, sample variance 7. Population SD ≈2.3664.

## 7. Practice and viva

1. Compute mean and median of [1,2,3,4,100].
2. Calculate population and sample variance for [2,4,6].
3. Explain how a very large outlier changes mean versus median.
4. Implement mean and median independently without statistics.mean/median.
5. Fit standardization on train=[10,20,30], apply to held-out 100. Why isn't the held-out z-score bounded?
6. Explain why zero variance requires special handling and why scaling cannot be fitted on the full dataset before evaluation.

Do not claim ML mastery until you can explain the formulas, implement core functions and reproduce the result.

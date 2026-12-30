# Day 16 — Classification Metrics and Thresholds

## 1. Recap: classification

A classifier predicts a discrete class. Binary classification has two labels, conventionally 0 and 1. Logistic regression can return an estimated probability for class 1. A threshold converts that score into a label.

```text
Input features -> fitted model -> score for class 1 -> threshold -> class
                                              0.72 >= 0.50 -> 1
```

Always define which class is positive. In an alert classifier, 1 might mean an alert that actually needs investigation.

## 2. Confusion matrix

Rows represent actual labels and columns represent predicted labels (scikit-learn convention).

| Actual / Predicted | 0 | 1 |
|---|---:|---:|
| 0 | TN | FP |
| 1 | FN | TP |

- TP: a real issue correctly alerted.
- TN: a normal case correctly not alerted.
- FP: an alert when there is no issue.
- FN: a real issue that was missed.

## 3. Metrics

| Metric | Formula | Interpretation |
|---|---|---|
| Accuracy | (TP + TN) / total | Fraction of correct predictions |
| Precision | TP / (TP + FP) | Of predicted positives, fraction actually positive |
| Recall (sensitivity) | TP / (TP + FN) | Of actual positives, fraction detected |
| Specificity | TN / (TN + FP) | Fraction of actual negatives correctly rejected |
| F1 | 2 × precision × recall / (precision + recall) | Harmonic mean balancing precision and recall |

A denominator can be zero. In the lab we explicitly return zero for undefined precision/recall/F1 via scikit-learn's zero_division=0 convention; this is a reporting choice, not a meaningful observed rate.

### Worked example

100 examples: TP=30, TN=50, FP=10, FN=10.

- Accuracy = 80/100 = 0.80
- Precision = 30/40 = 0.75
- Recall = 30/40 = 0.75
- Specificity = 50/60 ≈ 0.833
- F1 = 0.75

Accuracy can be misleading with imbalance: predicting negative for every row in a dataset with 990 negatives and 10 positives yields 99% accuracy but zero detected positives.

## 4. Threshold trade-off: dry run

Use these fixed scores and labels:

| Actual | Score |
|---:|---:|
| 1 | 0.90 |
| 1 | 0.60 |
| 1 | 0.40 |
| 0 | 0.70 |
| 0 | 0.30 |
| 0 | 0.10 |

Classify as positive if score >= threshold.

| Threshold | TP | FP | FN | TN | Precision | Recall | F1 |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 0.25 | 3 | 2 | 0 | 1 | 0.60 | 1.00 | 0.75 |
| 0.50 | 2 | 1 | 1 | 2 | 0.667 | 0.667 | 0.667 |
| 0.75 | 1 | 0 | 2 | 3 | 1.00 | 0.333 | 0.50 |

Lowering a threshold cannot decrease recall on a fixed set of scores; it may add false positives. Precision need not change monotonically. Threshold choice depends on relative costs and the deployment objective, not a universal default.

## 5. Validation vs test set

```text
All examples
    |-- training: fit scaling and model
    |-- validation: choose threshold
    |-- test: final evaluation after selection
```

Never fit preprocessing on test data or choose the threshold by inspecting test metrics. The experiment uses stratification to preserve class proportions approximately. This is appropriate for independent synthetic samples; temporal or grouped production data may require a different split.

## 6. Practice lab

Install dependencies in your activated virtual environment if needed:

```bash
python -m pip install numpy scikit-learn
python 05_Machine_Learning/day16_ml_classification_metrics.py
```

Read the hand-check first. The lab generates 600 synthetic examples with two numeric features and noisy labels, trains a scaler/logistic-regression pipeline on 360, selects a threshold on 120, then evaluates 120 held-out examples. It compares with a majority-class baseline.

1. Calculate the fixed example confusion matrix by hand.
2. Run the lab and explain which threshold was selected and why.
3. Change the validation objective to recall subject to precision >= 0.70; define behavior if none qualify.
4. Explain why model probability estimates may need calibration.
5. Describe which errors matter more in an observability alert system such as SentinelAI. This is an analogy, not a claim about the project's actual accuracy.

## 7. Interview revision

- Why is accuracy unreliable for imbalanced classes?
- When could higher recall matter more than higher precision?
- Why choose a threshold on validation data only?
- What is the difference between a probability estimate and a predicted class?
- ROC-AUC and PR-AUC are later topics; do not confuse them with F1 computed at a specific threshold.

Record actual lab output and the meaning of each metric in your own words. Synthetic performance does not demonstrate real-world model quality.

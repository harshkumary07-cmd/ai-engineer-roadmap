# Day 04 — ML Foundations: Data, Features, Labels and Evaluation

**AI Engineer Journey | Harsh Kumar | Job-oriented ML foundations**

Prerequisite: Day 01 ML introduction and basic Python lists/functions. These notes are intended to be taught before running the lab.

## 1. A machine-learning problem

Machine learning uses data to learn a model or pattern useful for a specified task. Before choosing a model, define the question, what data is available at prediction time, and how success is measured.

Example: a fictional machine monitoring system wants to predict whether a sensor observation belongs to a flagged class. The target is not an instruction to take safety-critical action; this is synthetic practice data.

| Observation | Temperature | Vibration | Flagged label |
| --- | ---: | ---: | ---: |
| 1 | 32 | 0.2 | 0 |
| 2 | 46 | 0.8 | 1 |
| 3 | 34 | 0.3 | 0 |

- Sample/observation: one row.
- Feature: input variable available to the model, such as temperature or vibration.
- Target/label: the outcome the model must learn to predict, here 0 or 1.
- Dataset: collection of observations.
- Model: learned mathematical or computational mapping from features to predictions.

In common notation, X represents input features and y represents target labels.

## 2. Types of machine learning

| Type | What is available? | Example tasks |
| --- | --- | --- |
| Supervised | Input features and associated targets | Classification, regression |
| Unsupervised | Inputs without provided target labels | Clustering, dimensionality reduction |
| Reinforcement learning | Agent interacts with environment and receives rewards | Sequential decision making |

Classification predicts discrete categories. Regression estimates continuous numerical targets. An integer target is not automatically classification: number of sales can be a numerical prediction target.

## 3. Machine-learning workflow

```mermaid
flowchart TD
    A[Define problem and metric] --> B[Collect and validate data]
    B --> C[Separate features and target]
    C --> D[Split data]
    D --> E[Train-only preprocessing and model fitting]
    E --> F[Validate and choose model]
    F --> G[Final held-out test evaluation]
    G --> H[Document errors and limitations]
```

Good engineering includes reproducible inputs, data checks, sensible baselines and honest evaluation, not just running a library's fit function.

## 4. Data splitting

| Split | Purpose |
| --- | --- |
| Training | Learn parameters and fit preprocessing |
| Validation | Select models/hyperparameters or compare alternatives |
| Test | Estimate held-out performance after decisions are made |

Typical illustrative ratios: 70/15/15 or 80/20 train/test for a single predeclared model. Choose based on dataset size, task and grouping/time structure; these are not universal rules.

```text
Dataset: [------------------------------]
Train:   [---------------------]
Valid:                        [----]
Test:                              [----]
```

The lab uses a deterministic 9/3 train/test split of 12 fictional observations. No model selection is performed, so there is no validation split. A three-sample test set is intentionally tiny and cannot provide a reliable real-world performance estimate.

### Random, stratified, group and time splits

- Random split: reasonable for independent similarly distributed examples.
- Stratified split: aims to preserve class proportions.
- Group split: keep related records (e.g. same person/device) together to avoid leakage.
- Time split: train on earlier observations and evaluate on later ones for forecasting; do not randomly shuffle future observations into training.

## 5. What is data leakage?

Data leakage occurs when information unavailable at real prediction time (or reserved for evaluation) influences training.

Examples:
- A feature includes the answer or post-outcome information.
- An imputer or scaler is fitted on the entire dataset before splitting.
- Duplicate or related records leak across train and test groups.
- Choosing hyperparameters repeatedly based on the final test set.

**Rule:** Split before fitting learned preprocessing. Fit using training data; use the fitted transformations on validation/test. Keep the final test isolated until model decisions are complete.

## 6. Baseline model

A baseline is a simple reference against which an improvement is measured.

For classification, a majority-class baseline predicts the label occurring most often in the training data. It intentionally ignores feature values. Do not calculate the majority using the test set.

```text
Training labels: 0,0,1,0,1
Counts: 0 -> 3; 1 -> 2
Baseline prediction for every future row: 0
```

This is not a sophisticated ML classifier. Its purpose is to test the complete data-to-evaluation workflow.

## 7. Classification evaluation

Accuracy = correct predictions / number of predictions.

For binary labels:
- True positive (TP): actual 1, predicted 1.
- True negative (TN): actual 0, predicted 0.
- False positive (FP): actual 0, predicted 1.
- False negative (FN): actual 1, predicted 0.

| Actual / predicted | Predicted 0 | Predicted 1 |
| --- | --- | --- |
| Actual 0 | TN | FP |
| Actual 1 | FN | TP |

Accuracy = (TP + TN) / total.

If 95 out of 100 records are class 0, a constant class-0 baseline can reach 95% accuracy but detect none of class 1. Later we study precision, recall, F1 and confusion matrices in depth. Never infer deployment readiness from accuracy on a tiny synthetic dataset.

## 8. Lab workflow (no third-party packages)

Run:
```cmd
python 05_Machine_Learning/day04_ml_lab.py
```

The script uses 12 synthetic sensor observations:
1. split row IDs deterministically into training and test;
2. separate feature pairs from target labels;
3. fit majority label using training labels only;
4. predict on test features;
5. compute confusion counts and accuracy from held-out labels;
6. print results and the synthetic-data limitation.

No external datasets, internet, credentials or pip installations are needed. The code demonstrates the workflow; it is not SentinelAI's production model.

## 9. Independent assessment

- Identify feature columns and target in a new dataset (house price, spam detection, customer churn).
- Explain when classification differs from regression.
- Explain why we do not fit preprocessing on held-out test rows.
- Manually compute majority baseline predictions and confusion counts.
- Implement train/test split, majority baseline and accuracy without looking at the script.
- Record weaknesses and tests before moving to NumPy/Pandas and real supervised models.

Day 04 is foundational; advanced models, hyperparameter tuning and deployment come later.

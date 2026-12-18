# Day 02 — Machine Learning: Types, Features and Targets

**AI Engineer Journey | Harsh Kumar | Python 3 / ML foundation**

Prerequisite: Day 01 ML introduction, variables, lists, loops and functions. These are reference notes; understanding and independent implementation are pending.

## 1. What problem does machine learning solve?

Traditional programming normally specifies explicit rules that transform inputs into outputs. Machine learning learns model parameters or useful structure from examples according to a chosen objective.

```mermaid
flowchart LR
    A[Historical examples] --> B[Learning algorithm]
    B --> C[Learned model]
    D[New input] --> C
    C --> E[Prediction]
```

The model is not automatically correct. Its usefulness depends on data quality, task definition, evaluation and whether future inputs resemble the conditions under which it was developed.

## 2. Main types of machine learning

| Type | Learning signal | Typical tasks |
| --- | --- | --- |
| Supervised | Examples with known targets | Classification, regression |
| Unsupervised | Data without provided target labels for the task | Clustering, dimensionality reduction |
| Reinforcement learning | Rewards from interactions and decisions | Learning a sequential policy |

Self-supervised learning constructs a learning signal from the data itself; for example, predicting a masked part of an input. This is an extension, not today's implementation.

## 3. Supervised learning

A supervised dataset can be written as input-output pairs (x, y), where x is available input information and y is the result we want to predict.

### A. Regression

Regression predicts a numerical quantity.

Examples: house price, delivery duration, next-day electricity demand.

| Hours studied | Questions practiced | Marks (target) |
| ---: | ---: | ---: |
| 2 | 15 | 48 |
| 4 | 30 | 68 |
| 6 | 45 | 84 |

Predict marks from the two inputs. Even if marks are integers, predicting the numerical amount is a regression problem.

### B. Classification

Classification predicts a discrete category.

| Temperature | Vibration | Fault label (target) |
| ---: | ---: | ---: |
| 32 | 0.2 | 0 |
| 45 | 0.8 | 1 |

Binary classification has two categories (e.g. flagged/not flagged); multiclass has more than two mutually exclusive classes; multilabel can assign multiple labels to a single example.

**Classification vs regression**

| Question | Task |
| --- | --- |
| Predict the exact marks a student may score | Regression |
| Predict whether the marks exceed a specified threshold | Binary classification |
| Predict the category of a document | Multiclass classification |
| Predict which of several relevant tags apply | Multilabel classification |

The definition of the output determines the task, not the fact that the data is stored as numbers.

## 4. Unsupervised learning

In clustering, similar records are grouped without provided target labels. Examples include exploring customer segments or grouping sensor operating patterns. The output requires interpretation; a cluster number is not automatically a meaningful ground-truth category.

Dimensionality reduction represents data using fewer dimensions, often to support exploration or downstream tasks.

## 5. Reinforcement learning

An agent observes an environment, chooses actions and receives reward signals. Its objective is to learn a policy that achieves cumulative reward. It differs from ordinary supervised learning because actions can change future states and the agent may not receive correct action labels.

Do not assume a simulation reward is equivalent to profit or real-world safety.

## 6. Dataset vocabulary

| Term | Meaning |
| --- | --- |
| Sample / observation | One training or evaluation record |
| Feature | Input variable used by a model |
| Target | Desired output to predict |
| Label | Observed target value, commonly used in classification |
| Feature matrix X | Rows of feature values |
| Target vector y | One target per row (for this single-target task) |
| Model | Learned mapping from inputs to predictions |
| Training | Learning parameters or structures from training data |
| Prediction / inference | Applying the fitted model to input data |

```text
Dataset:
hours   questions   marks
  2        15        48
  4        30        68
  6        45        84

X (features):          y (target):
[[2, 15],                [48,
 [4, 30],                 68,
 [6, 45]]                 84]
Shape: (3, 2)          Length: 3
```

The n in X's shape is the number of samples, and d is the number of features. X dimensions for tabular models are usually n by d. In Python today we use a list of lists before learning NumPy arrays.

## 7. Numerical and categorical data

| Feature type | Example | Common preparation (later) |
| --- | --- | --- |
| Numerical continuous | Temperature | Scale if relevant |
| Numerical discrete | Number of questions | Validate integer domain |
| Nominal categorical | Department | One-hot encoding or suitable model |
| Ordinal categorical | Low / medium / high | Encode meaningful order if appropriate |
| Date/time | Timestamp | Time-aware splits, derived calendar features |
| Text | Review | Tokenization/representations (later) |

An identifier is usually not a meaningful feature by itself. A target-derived value is leakage, not a valid predictor unless genuinely available at the intended prediction time.

## 8. Separate features and target with Python

```python
rows = [
    {"hours": 2, "questions": 15, "marks": 48},
    {"hours": 4, "questions": 30, "marks": 68},
    {"hours": 6, "questions": 45, "marks": 84},
]

X = []
y = []

for row in rows:
    X.append([row["hours"], row["questions"]])
    y.append(row["marks"])

print(X)
print(y)
```

Expected:
```text
[[2, 15], [4, 30], [6, 45]]
[48, 68, 84]
```

Do not sort or shuffle X and y separately: their row correspondence must remain intact.

## 9. Practical assignment

Run:
```cmd
python 05_Machine_Learning/day02_ml_practice.py
```

The reference script separates a regression example into X/y, reports its shape, and counts the class labels of a second synthetic classification example. It is a dataset preparation exercise, not a trained model or an accuracy experiment.

Independent tasks:
1. Identify features/target in a house-price task and a spam-filter task.
2. Write X/y extraction for a new dataset using a loop.
3. Add one record and trace how dimensions change.
4. Explain why a post-outcome feature is invalid for a pre-outcome prediction.
5. Explain the difference between classification and regression without relying on variable types.

## 10. Rapid revision

- Supervised learning has observed targets; unsupervised learning does not use provided target labels for the task.
- Regression predicts numerical quantities; classification predicts categories.
- X contains inputs; y contains the output to learn.
- ID, outcome-derived fields and future information need careful treatment.
- Data must be validated and evaluated before real predictions can be trusted.

Next: Day 03 data quality and preprocessing; Day 04 train/test split and baseline.

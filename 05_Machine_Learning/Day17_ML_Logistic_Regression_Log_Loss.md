# Day 17 — Logistic Regression, Sigmoid and Log Loss

## 1. Problem: binary classification

Regression commonly predicts a continuous target. Binary classification predicts one of two labels. Logistic regression, despite its name, is a probabilistic classification model that estimates the probability of class 1 given the features.

Example: whether a synthetic telemetry alert needs review (0 = no, 1 = yes). Today's lab is educational, not a trained model for actual alerts.

## 2. From linear score to probability

A linear model first computes z = w1*x1 + w2*x2 + ... + b, where w are weights, x are numeric features and b is a bias.

Then sigmoid maps the score to a number in (0,1):

```text
sigmoid(z) = 1 / (1 + exp(-z))
```

| z | Approximate probability |
|---:|---:|
| -4 | 0.018 |
| -2 | 0.119 |
| 0 | 0.500 |
| 2 | 0.881 |
| 4 | 0.982 |

```text
features -> weighted sum z -> sigmoid -> probability -> threshold -> class
```

At threshold 0.5, z >= 0 implies predicted label 1. A different threshold shifts the decision boundary. Scores are model estimates and may not be well calibrated.

### Worked calculation

Two standardized features x1=2 and x2=-1; weights w1=0.8, w2=0.4; b=-0.2.
z = 0.8(2) + 0.4(-1) - 0.2 = 1.0.
sigmoid(1) ≈ 0.731. At threshold 0.5, predict 1.

The log odds log(p/(1-p)) equal z. The model is linear in log odds, not in probability. Holding other features fixed, a one-unit increase in feature j multiplies the modeled odds by exp(wj). This describes a fitted association, not necessarily a causal effect.

## 3. Why log loss?

Accuracy uses only final labels. It treats p=0.51 and p=0.99 as equivalent when both predict 1. Log loss measures probability quality and penalizes confident incorrect predictions.

For one binary target y and prediction p:

```text
loss = -[y*ln(p) + (1-y)*ln(1-p)]
```

For n samples, average the per-sample loss (natural logarithm).

| Actual y | Predicted p | Loss |
|---:|---:|---:|
| 1 | 0.90 | 0.105 |
| 1 | 0.50 | 0.693 |
| 1 | 0.10 | 2.303 |
| 0 | 0.10 | 0.105 |
| 0 | 0.90 | 2.303 |

For y=[1,0] and p=[0.8,0.2], both probabilities assigned to the correct label are 0.8. Mean loss = -ln(0.8) ≈ 0.2231.

Log loss is nonnegative; lower is better. Wrong exact predictions of 0 or 1 can yield infinite theoretical loss. Code commonly clips probabilities for finite numerical evaluation. A numerically stable sigmoid avoids overflow, and a logits-based loss can also avoid explicit probability clipping.

## 4. Training with gradient descent

Initialize weights and bias (zero is fine for binary logistic regression). Repeat:

1. Compute current probabilities p.
2. Compute error p-y.
3. Compute gradient for weights: X-transpose multiplied by (p-y), divided by n.
4. Compute bias gradient: average(p-y).
5. Subtract learning_rate times each gradient from parameters.

```text
initial parameters -> probabilities -> loss / gradient
         ^                                  |
         |__________ update parameters _____|
```

The learning rate controls step size. Too large may prevent convergence; too small may train slowly. The lab uses fixed steps and an educational unregularized objective. Production models commonly use solvers and regularization to improve stability and generalization. The comparison scikit-learn model uses its default regularization, so parameters need not exactly match.

## 5. Preprocessing and data leakage

Split into training and test first. Fit scaling and model only on training examples. Transform the test data using the training scaler. Use validation data for any model/threshold tuning; do not pick parameters by inspecting test results.

Today's lab fixes its hyperparameters and threshold before evaluation. Do not change them repeatedly based on the held-out test.

## 6. Practical lab

```cmd
python -m pip install numpy scikit-learn
python 05_Machine_Learning/day17_ml_logistic_regression.py
```

The lab:

- Checks sigmoid and log loss against hand calculations.
- Generates 600 synthetic examples with two numeric features and sampled binary targets.
- Splits 450 training and 150 test rows with stratification.
- Learns weights using gradient descent; verifies decreasing training loss for this fixed setup.
- Compares with a scikit-learn model and a training-class-prior baseline on held-out data.
- Reports log loss plus accuracy, precision, recall and F1 using threshold 0.5.

A train loss decrease does not guarantee generalization. Synthetic metrics do not demonstrate real-world reliability.

## 7. Independent exercises

1. Compute sigmoid for z=0, 1, -1 by hand or calculator.
2. Compute log loss for actual labels [1,0,1] with predictions [0.9,0.3,0.4].
3. Explain which error is penalized more: p=0.01 or p=0.4 when y=1.
4. Implement the log loss function independently; compare with the reference using valid and invalid inputs.
5. Compare training objective and test evaluation. Why can high accuracy coexist with poor log loss?

## 8. Handwritten revision

Record score, sigmoid, threshold, binary log loss, gradient update and leakage prevention. Explain why logistic regression is a classifier to an interviewer in 30 seconds.

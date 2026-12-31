"""Day 17: binary logistic regression and log loss.

Dependencies: numpy, scikit-learn.
Synthetic, independent examples; no production-performance inference.
"""
import numpy as np
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score, log_loss, precision_score, recall_score, f1_score
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler


def sigmoid(z):
    # Stable evaluation of 1 / (1 + exp(-z)) for positive/negative z.
    z = np.asarray(z, dtype=float)
    return np.exp(-np.logaddexp(0.0, -z))


def binary_log_loss(y, probabilities):
    y = np.asarray(y, dtype=float)
    p = np.asarray(probabilities, dtype=float)
    if y.shape != p.shape or y.size == 0:
        raise ValueError("non-empty matching shapes required")
    if not np.all((y == 0) | (y == 1)):
        raise ValueError("binary targets required")
    if not np.all(np.isfinite(p) & (p >= 0) & (p <= 1)):
        raise ValueError("probabilities must be finite and in [0, 1]")
    p = np.clip(p, 1e-15, 1 - 1e-15)
    return float(-np.mean(y * np.log(p) + (1 - y) * np.log1p(-p)))


def fit_gradient_descent(X, y, steps=800, learning_rate=0.1):
    """Educational full-batch, unregularized binary logistic regression."""
    weights = np.zeros(X.shape[1])
    bias = 0.0
    history = []
    for _ in range(steps):
        error = sigmoid(X @ weights + bias) - y
        weights -= learning_rate * (X.T @ error / len(y))
        bias -= learning_rate * error.mean()
        history.append(binary_log_loss(y, sigmoid(X @ weights + bias)))
    return weights, bias, history


def evaluate(name, y, probabilities):
    pred = (probabilities >= 0.5).astype(int)
    print(f"{name}: log loss={binary_log_loss(y, probabilities):.4f}; "
          f"accuracy={accuracy_score(y, pred):.4f}; "
          f"precision={precision_score(y, pred, zero_division=0):.4f}; "
          f"recall={recall_score(y, pred, zero_division=0):.4f}; "
          f"F1={f1_score(y, pred, zero_division=0):.4f}")


def main():
    assert np.isclose(sigmoid(0), 0.5)
    assert np.allclose(sigmoid(np.array([-1000, 1000])), [0, 1])
    assert np.isclose(binary_log_loss([1, 0], [.8, .2]), -np.log(.8))
    assert binary_log_loss([1], [.99]) < binary_log_loss([1], [.01])

    rng = np.random.default_rng(17)
    X = rng.normal(size=(600, 2))
    true_prob = sigmoid(1.8 * X[:, 0] - 1.2 * X[:, 1] - 0.3)
    y = rng.binomial(1, true_prob)
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.25, random_state=17, stratify=y
    )
    scaler = StandardScaler().fit(X_train)
    X_train = scaler.transform(X_train)
    X_test = scaler.transform(X_test)
    w, b, history = fit_gradient_descent(X_train, y_train)
    assert history[-1] < history[0]
    assert np.all(np.diff(history) <= 1e-12)
    print(f"Train/test: {len(y_train)}/{len(y_test)}")
    print(f"Initial untrained loss: {np.log(2):.4f}")
    print(f"Training loss after 1/800 steps: {history[0]:.4f}/{history[-1]:.4f}")
    print("Learned weights:", np.round(w, 4), "bias:", round(b, 4))
    manual_probs = sigmoid(X_test @ w + b)
    model = LogisticRegression(max_iter=1000)
    model.fit(X_train, y_train)
    sklearn_probs = model.predict_proba(X_test)[:, 1]
    baseline_probs = np.full(len(y_test), y_train.mean())
    print("Held-out test, threshold fixed at 0.5:")
    evaluate("Training class-prior baseline", y_test, baseline_probs)
    evaluate("Gradient descent implementation", y_test, manual_probs)
    evaluate("Scikit-learn (regularized default)", y_test, sklearn_probs)
    assert np.isclose(binary_log_loss(y_test, sklearn_probs),
                      log_loss(y_test, sklearn_probs, labels=[0, 1]))
    print("Numerical checks passed.")


if __name__ == "__main__":
    main()

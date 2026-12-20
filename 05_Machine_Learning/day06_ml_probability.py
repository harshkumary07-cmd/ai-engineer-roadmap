"""Day 06: probability and ML foundations. Python 3; standard library only."""
from math import comb, isclose, isfinite
from random import Random


def check_probability(p: float) -> None:
    if not isfinite(p) or not 0 <= p <= 1:
        raise ValueError("Probability must be between 0 and 1")


def conditional_probability(joint_count: int, condition_count: int) -> float:
    if type(joint_count) is not int or type(condition_count) is not int:
        raise ValueError("Counts must be integers")
    if condition_count <= 0 or not 0 <= joint_count <= condition_count:
        raise ValueError("Condition must have a positive count and contain the joint event")
    return joint_count / condition_count


def bayes(prior: float, likelihood: float, false_likelihood: float) -> tuple[float, float]:
    """P(A), P(B|A), P(B|not A) -> (P(A|B), P(B))."""
    for p in (prior, likelihood, false_likelihood):
        check_probability(p)
    evidence = prior * likelihood + (1 - prior) * false_likelihood
    if evidence == 0:
        raise ValueError("Cannot condition on a zero-probability event")
    return prior * likelihood / evidence, evidence


def binomial_probability(n: int, k: int, p: float) -> float:
    check_probability(p)
    if type(n) is not int or type(k) is not int or n < 0 or not 0 <= k <= n:
        raise ValueError("Require integer n >= 0 and 0 <= k <= n")
    return comb(n, k) * p**k * (1 - p)**(n - k)


def discrete_moments(distribution: dict[float, float]) -> tuple[float, float]:
    if not distribution:
        raise ValueError("Provide a nonempty distribution")
    for value, p in distribution.items():
        if not isfinite(value):
            raise ValueError("Outcomes must be finite")
        check_probability(p)
    if not isclose(sum(distribution.values()), 1.0, rel_tol=0.0, abs_tol=1e-12):
        raise ValueError("Probabilities must sum to one")
    mean = sum(value * p for value, p in distribution.items())
    variance = sum((value - mean)**2 * p for value, p in distribution.items())
    return mean, variance


def simulate_heads(trials: int, p: float = 0.5, seed: int = 606) -> float:
    check_probability(p)
    if type(trials) is not int or trials <= 0:
        raise ValueError("Trial count must be a positive integer")
    rng = Random(seed)
    return sum(rng.random() < p for _ in range(trials)) / trials


def main() -> None:
    print("Synthetic spam example")
    print(f"P(spam | keyword): {conditional_probability(24, 38):.4f}")
    posterior, evidence = bayes(0.30, 0.80, 0.20)
    print(f"Bayes posterior: {posterior:.4f}; P(keyword): {evidence:.2f}")
    print(f"P(exactly 2 heads in 3 fair tosses): {binomial_probability(3, 2, 0.5):.3f}")
    mean, variance = discrete_moments({0: 0.2, 1: 0.5, 2: 0.3})
    print(f"Discrete expected value: {mean:.2f}; variance: {variance:.2f}")
    print("Empirical fair-coin probability (fixed seed):")
    for count in (100, 1000, 10000):
        print(f"{count:5} trials: {simulate_heads(count):.4f}")


if __name__ == "__main__":
    main()

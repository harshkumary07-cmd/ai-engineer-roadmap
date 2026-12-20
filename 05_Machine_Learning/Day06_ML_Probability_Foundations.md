# Day 06 — Probability Foundations for Machine Learning

**Prerequisites:** Fractions, percentages, dataset features/targets, descriptive statistics (Day 05). Focus on interpretation and calculation used in ML, not proof-heavy mathematics.

## 1. Why probability matters

ML systems often make decisions or predictions under uncertainty. Probability quantifies uncertainty, supports classification, risk estimates, sampling and evaluation. A value labeled a probability is not automatically a well-calibrated prediction.

| Term | Meaning | Example |
|---|---|---|
| Experiment | Process with uncertain outcome | Tossing a coin |
| Outcome | One possible result | Heads |
| Sample space S | Set of all possible outcomes | {H,T} |
| Event A | Subset of outcomes | Rolling an even number |
| P(A) | Probability event A occurs | 3/6 for fair die even roll |

For equally likely elementary outcomes, P(A)= favorable outcomes / total outcomes. This counting shortcut is not valid when outcomes have unequal probabilities.

0 <= P(A) <= 1; P(S)=1; P(empty)=0.

## 2. Complement, union and intersection

- Complement A^c: A does not occur. P(A^c)=1-P(A).
- Union A ∪ B: A or B or both.
- Intersection A ∩ B: both A and B.
- Addition law: P(A ∪ B)=P(A)+P(B)-P(A ∩ B).

Example: a fair die. A=even={2,4,6}; B=greater than 4={5,6}. Intersection={6}. P(A ∪ B)=3/6+2/6-1/6=4/6.

## 3. Conditional probability

Probability of A given B occurred:

```text
P(A | B) = P(A ∩ B) / P(B), provided P(B)>0.
```

The denominator changes from the full population to the cases satisfying B.

Suppose a dataset contains 100 labeled messages:

| Actual class | Keyword present | Keyword absent | Total |
|---|---:|---:|---:|
| Spam | 24 | 6 | 30 |
| Not spam | 14 | 56 | 70 |
| Total | 38 | 62 | 100 |

- P(spam)=30/100=0.30.
- P(keyword | spam)=24/30=0.80.
- P(keyword)=38/100=0.38.
- P(spam | keyword)=24/38≈0.6316.

These two conditional probabilities have different denominators. Never swap them.

The multiplication rule follows: P(A ∩ B)=P(A | B)P(B). It does not require independence.

## 4. Independent vs mutually exclusive

Independent events: learning that one occurred does not change the probability of the other (where conditional probability is defined). P(A ∩ B)=P(A)P(B).

Example: two independent fair coin tosses, P(heads twice)=1/2 × 1/2=1/4.

Mutually exclusive events cannot occur together. P(A ∩ B)=0. Rolling a 2 and a 5 on one die are mutually exclusive, but not independent: if a 2 occurred, a 5 cannot occur.

Two mutually exclusive events with positive probabilities are never independent.

## 5. Bayes' theorem and total probability

```text
Prior P(A)   +   Likelihood P(B|A)   +   Evidence P(B)
                        |
                        v
Posterior P(A|B) = P(B|A) P(A) / P(B)
```

If A and its complement cover all outcomes:

P(B)=P(B|A)P(A)+P(B|A^c)P(A^c).

Worked spam example:
- Prior spam: 0.30.
- Keyword given spam: 0.80.
- Keyword given not spam: 0.20.
- Evidence: 0.80×0.30 + 0.20×0.70 = 0.38.
- Posterior: 0.24 / 0.38 ≈ 0.6316.

Naive Bayes uses Bayes' theorem and a simplifying conditional-independence assumption for features given the class. This chapter establishes the mathematics; model implementation comes later.

## 6. Random variables and distributions

A random variable assigns a numerical value to an outcome.

| Type | Example | Representation |
|---|---|---|
| Discrete | Number of failed tests | Probability mass function |
| Continuous | Measurement duration | Density; probabilities over intervals |

For discrete X: each probability is nonnegative and all probabilities sum to one. For continuous X with a density: the probability of an exact point is zero; probability across an interval is the area under the density.

### Bernoulli

One trial with success 1 (probability p) and failure 0 (probability 1-p).

E[X]=p, Var(X)=p(1-p).

### Binomial

Number of successes in n independent Bernoulli trials sharing a fixed probability p.

P(X=k)=C(n,k) p^k (1-p)^(n-k), for 0<=k<=n.

Example: 3 independent fair coin tosses, exactly 2 heads:
C(3,2)×(1/2)^2×(1/2)=3/8.

### Normal distribution (introduction)

A continuous symmetric bell-shaped distribution determined by mean and positive variance. Not all numeric features follow it; standardizing a feature changes scale, not necessarily its distribution shape. We will study when distribution assumptions matter later.

## 7. Expected value and variance

For a discrete variable:

E[X]=sum(x P(X=x)).
Var(X)=sum((x-E[X])² P(X=x)).

| X | P(X) | X × P(X) |
|---:|---:|---:|
| 0 | 0.20 | 0 |
| 1 | 0.50 | 0.50 |
| 2 | 0.30 | 0.60 |

Expected value=1.10. Variance=0.49. The expected value need not be an observable outcome; 1.10 is a distribution mean. Sample variance from prior day estimates variance using a sample and differs from this known probability-distribution calculation.

## 8. Empirical probability vs model probability

Empirical probability=count(event)/count(observations). A fixed-seed simulation approximates theoretical probabilities for illustration. Variation is expected; one run is not a proof.

In binary classification:
- Predicted probability P(y=1|x) is model's estimate.
- A threshold converts score into a class label.
- Calibration concerns whether events predicted with probability around p occur roughly p fraction of the time in comparable groups.
- Accuracy alone does not establish calibration.
- Train on training data; evaluate on separate data.

### Practical implementation

Run [day06_ml_probability.py](day06_ml_probability.py) to calculate probability from a synthetic contingency table, Bayes' posterior, the binomial distribution, expected value, variance and an empirical estimate. It is dependency-free; it does not train a classifier.

## 9. Independent assessment

1. Roll a fair die. Find P(odd), P(odd or greater than 4), P(odd | greater than 4).
2. From the spam table, calculate P(not spam | no keyword).
3. Explain the difference between independent and mutually exclusive events.
4. Calculate exactly 1 head in 3 fair coin tosses.
5. Calculate expected value and variance for X=0 with probability 0.25 and X=4 with probability 0.75.
6. If a model predicts 0.8, explain what additional evidence is needed to judge calibration.
7. Implement a simulation comparing empirical and theoretical probabilities across different trial counts. Report actual results.

## 10. Revision formula sheet

| Concept | Formula |
|---|---|
| Complement | 1-P(A) |
| Union | P(A)+P(B)-P(A∩B) |
| Conditional | P(A∩B)/P(B), P(B)>0 |
| Independence | P(A∩B)=P(A)P(B) |
| Bayes | P(B|A)P(A)/P(B) |
| Binomial | C(n,k)p^k(1-p)^(n-k) |
| Expected value | sum(x*p) |
| Variance | sum((x-E[X])²*p) |

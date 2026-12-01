"""Reproduce the exact finite references and the matched Phase 03 learning check."""
import json
from collections import defaultdict
from fractions import Fraction as F
from itertools import product
from math import exp, log2, sqrt
from random import Random
from statistics import mean, stdev

BITS = (0, 1)
PAIRS = tuple(product(BITS, repeat=2))
METHODS = ("task_score", "public_baseline", "expected_score")
P = F(9, 16)
SEEDS = tuple(range(8))
CHECKPOINTS = (0, 128, 512, 1024, 2048)
RATE = 0.5
TEST = 4096


def query(a, b, j):
    return (a & b) if j == 0 else (a | b)


def prefix_mass(a, b, s, t):
    return (P if a == s else 1 - P) * (P if b == t else 1 - P)


def accuracy_and_loss(code, prefix):
    """Posterior Bayes scores after observing the binary code at one prefix."""
    groups = defaultdict(lambda: [F(0), F(0)])
    for a, b in PAIRS:
        for j in BITS:
            groups[j, code(a, b)][query(a, b, j)] += prefix_mass(a, b, *prefix) / 2
    accuracy = sum(max(masses) for masses in groups.values())
    entropy = -sum(float(x) * log2(x / sum(masses)) for masses in groups.values() for x in masses if x)
    return accuracy, entropy


def exact_references():
    best, copies, parity, public, qubit_projective, parity_loss, best_accuracy_loss = ([] for _ in range(7))
    encodings = tuple(dict(zip(PAIRS, row)) for row in product(BITS, repeat=4))
    for s, t in PAIRS:
        scores = [accuracy_and_loss(lambda a, b: lookup[a, b], (s, t)) for lookup in encodings]
        best_accuracy = max(accuracy for accuracy, _ in scores)
        best.append(best_accuracy)
        best_accuracy_loss.append(min(loss for accuracy, loss in scores if accuracy == best_accuracy))
        copies.append(accuracy_and_loss(lambda a, b: a, (s, t))[0])
        parity_accuracy, loss = accuracy_and_loss(lambda a, b: a ^ b, (s, t))
        parity.append(parity_accuracy)
        parity_loss.append(loss)
        assert abs(best_accuracy_loss[-1] - min(loss for _, loss in scores)) < 1e-12
        public.append(accuracy_and_loss(lambda a, b: 0, (s, t))[0])
        a = prefix_mass(0, 0, s, t)
        b = prefix_mass(1, 1, s, t)
        middle = 1 - a - b
        norm_sq = (a + b) ** 2 + middle**2
        assert (1 - min(a, b)) ** 2 > norm_sq
        assert best_accuracy == 1 - min(a, b) / 2
        qubit_projective.append((1 + sqrt(norm_sq)) / 2)
        optimum = lambda a, b: query(a, b, 1 - s)
        assert accuracy_and_loss(optimum, (s, t))[0] == best_accuracy

    for j in BITS:
        fixed = mean(accuracy_and_loss(lambda a, b: query(a, b, j), prefix)[0] for prefix in PAIRS)
        assert fixed == F(7, 8)

    scores = dict(
        fixed_boolean_write="7/8", optimum=str(mean(best)), copy=str(mean(copies)), parity=str(mean(parity)),
        public=str(mean(public)), parity_bits=mean(parity_loss),
        best_accuracy_bits=mean(best_accuracy_loss), qubit_both_projective_signed_reads=mean(qubit_projective),
    )
    assert [scores[key] for key in ("optimum", "copy", "parity", "public")] == ["57/64", "25/32", "25/32", "3/4"]
    return scores


def tape(seed, size):
    rng = Random(seed)
    for _ in range(size):
        a, b, j = (rng.randrange(2) for _ in range(3))
        s, t = (bit ^ (rng.randrange(16) >= 9) for bit in (a, b))
        yield (a, b, s, t, j), rng.random()


def decision(s, j, emitted):
    return emitted if j == 1 - s else j


def score(method, p, emitted, y, s, j):
    if method == "expected_score":
        difference = int(decision(s, j, 1) == y) - int(decision(s, j, 0) == y)
        return p * (1 - p) * difference
    reward = int(decision(s, j, emitted) == y)
    baseline = int(j == y) if method == "public_baseline" else 0
    return (reward - baseline) * (emitted - p)


def probability(logit):
    return 1 / (1 + exp(-logit))


def exact_metrics(logits, method):
    total_accuracy, retained, second_moment = 0.0, 0.0, 0.0
    gradient = defaultdict(float)
    for a, b, s, t, j, emitted in product(BITS, repeat=6):
        key = (a, b, s)
        p = probability(logits[key])
        # The diagonal qubit state diag(1-p,p) followed by Z has the same law.
        weight = float(prefix_mass(a, b, s, t)) * (p if emitted else 1 - p) / 8
        y = query(a, b, j)
        estimator = score(method, p, emitted, y, s, j)
        gradient[key] += weight * estimator
        second_moment += weight * estimator**2
        total_accuracy += weight * (decision(s, j, emitted) == y)
        retained += weight * (emitted == query(a, b, 1 - s))
    return total_accuracy, retained, second_moment - sum(g * g for g in gradient.values()), gradient


def train(method, seed):
    logits = defaultdict(float)
    accuracy, retained, variance, _ = exact_metrics(logits, method)
    curves = {"0": accuracy}
    initial_variance = variance
    for step, ((a, b, s, t, j), uniform) in enumerate(tape(seed, CHECKPOINTS[-1]), 1):
        key = (a, b, s)
        p = probability(logits[key])
        emitted = int(uniform < p)
        logits[key] += RATE * score(method, p, emitted, query(a, b, j), s, j)
        if step in CHECKPOINTS:
            accuracy, retained, variance, _ = exact_metrics(logits, method)
            curves[str(step)] = accuracy
    correct, correct_write = 0, 0
    for (a, b, s, t, j), uniform in tape(seed + 10000, TEST):
        emitted = int(uniform < probability(logits[a, b, s]))
        correct += decision(s, j, emitted) == query(a, b, j)
        correct_write += emitted == query(a, b, 1 - s)
    return dict(curve=curves, initial_variance=initial_variance, final_variance=variance,
                retention=retained, sampled_test=correct / TEST,
                sampled_retention=correct_write / TEST)


def summarize(rows):
    return {
        "exact_accuracy": {str(step): mean(row["curve"][str(step)] for row in rows) for step in CHECKPOINTS},
        **{name: mean(row[name] for row in rows)
           for name in ("initial_variance", "final_variance", "retention", "sampled_test", "sampled_retention")},
        "sampled_test_across_seed_sd": stdev(row["sampled_test"] for row in rows),
    }


def main():
    for logits in (defaultdict(float), defaultdict(float, {state: (sum(state) - 1) / 3
                                                         for state in product(BITS, repeat=3)})):
        gradients = [exact_metrics(logits, method)[-1] for method in METHODS]
        for key in gradients[0]:
            a, b, s = key
            odds = probability(logits[key])
            context_mass = float(P if a == s else 1 - P) / 4
            exact = context_mass * (2 * query(a, b, 1 - s) - 1) * odds * (1 - odds) / 2
            assert all(abs(gradient[key] - exact) < 1e-14 for gradient in gradients)
    results = {method: [train(method, seed) for seed in SEEDS] for method in METHODS}
    print(json.dumps({
        "configuration": {"report_correct": str(P), "seeds": SEEDS, "steps": CHECKPOINTS,
                          "learning_rate": RATE, "held_out_episodes_per_seed": TEST},
        "references": exact_references(),
        "learning": {method: summarize(rows) for method, rows in results.items()},
    }, indent=2))


if __name__ == "__main__":
    main()

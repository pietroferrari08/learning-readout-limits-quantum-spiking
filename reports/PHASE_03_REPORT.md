# Phase 03 — General stochastic spiking learning

**30 November 2026 · Scientific decision gate**

The supervisor accepted Phase 02R and authorized the three-bin competing-write task. The tighter Phase 02R bound is now consolidated. The driven SQSN's 70.5407% lag-one accuracy is at least 6.8688 percentage points above the optimized Lüders ceiling of 63.671875%. The entire two-bin law has a one-bit classical realization at the witness, and a clocked one-bit receiver achieves 100% on that earlier task. Commuting terminal effects establish a two-bin reduction. They are insufficient to justify iterating the same population model for longer horizons. The verified isolated-state results remain closed. [Driven results and review refinements](../DRIVEN_INSTRUMENT_THEORY.md)

## Three-bin benchmark

The cell receives two private independent fair bits in successive bins. It commits two noisy reports with fixed conditional law and 56.25% early accuracy per bit. A fresh third-bin query selects AND or OR. The decoder receives the public prefix and one final sampled bit, and the learner must work within the one-bit or one-qubit persistent memory budget.

| Reference on the shared public interface | Exact mean final accuracy |
| --- | ---: |
| Public prefix only | 75.00% |
| Copy either raw input | 78.125% |
| Always store AND or always store OR | 87.50% |
| Optimized classical one-bit receiver | **89.0625%** |
| Optimized general one-qubit instrument | **89.0625%** |

The classical receiver keeps the first bit until the second arrives, then selects a Boolean write using the first public report. That causal construction attains the exact upper bound for both families. The qubit proof allows arbitrary conditional code states and binary measurements. It bounds the published pulse subfamily where the fixed prefix is feasible, while pulse-level attainability and quantum logarithmic-loss optimality remain unverified. Classical logarithmic loss also selects the same prefix-dependent write at this calibration. [Causal specification and proofs](../LEARNING_THEORY.md)

## What learning contributed

For a fixed public law, improving decisions over a public-only decoder is equivalent to ordinary intact task-risk minimization. With Bayes logarithmic loss the increment is conditional mutual information. Subtracting the public decoder's per-episode reward gives a score-function baseline under stated conditioning assumptions. This is an existing control-variate mechanism. Averaging over the binary write when both returns are known is an established expected policy gradient. These identities apply to stochastic transition kernels and to quantum instruments with accessible model scores. Actual quantum hardware access to these scores remains a separate issue. [Stochastic computation graph credit assignment](https://proceedings.mlr.press/v89/weber19a.html) · [Expected policy gradients](https://www.jmlr.org/papers/v21/18-012.html)

Eight matched seeds trained the second write on 2,048 labelled episodes per run using the same fixed readout, learning rate and tapes. Each seed had 4,096 held-out sampled trajectories. The first write and readout allocation were fixed so this checks learning the second write. The bit and diagonal qubit realizations have identical trajectory laws in this check.

| Estimator | Exact accuracy after 512 updates | Final held-out accuracy | Initial gradient variance | Final gradient variance |
| --- | ---: | ---: | ---: | ---: |
| Raw task-loss score | 84.14% | 88.18% | 0.15817 | 0.00648 |
| Public-only reward baseline | 84.80% | 88.25% | 0.06052 | 0.00531 |
| Expected score over the binary write | 84.90% | 88.12% | 0.02927 | 0.00014 |

All three are within one point of the exact oracle in population accuracy. Their held-out sampled write correctness is 98.28–98.49%. The public baseline reduces variance versus raw scores and the established expected score reduces it further. The curves cross at the measured budgets, so this check supports no sample-efficiency or task-performance ranking. It does not test first-bin credit, learned routing, or hardware cost. [Script](../scripts/verify_phase03.py) · [Reproducible evidence](../evidence/phase03.json)

## Decision

The task requires competing writes, but the exact causal policy and standard sample-based methods already solve the specified comparison. The new mathematics is a benchmark certificate. It supplies neither a distinct learning objective nor a validated quantum-specific credit mechanism. A new study would need a specific failure of these baseline methods and a justified access or resource constraint. No further model or learning algorithm was initiated. The Phase 03 proof and small learning check received internal verification and await any separate scientific review.

**EXISTING METHODS SUFFICIENT — NO NOVEL LEARNING CONTRIBUTION**

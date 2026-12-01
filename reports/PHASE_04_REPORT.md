# Phase 04 — Recurrent learning diagnosis

**30 November 2026 · Exploratory decision gate**

The supervisor accepted the Phase 03 verdict and closed the three-bin learning-mechanism question. Phase 04 tested the published SQSN cell in a two-cell reciprocal network. A balanced two-token sender order must be compared with an independent cue delivered only to the receiver at the decision bin. The sampled terminal spike is the only decision. The forward-link cut gives exactly 50% expected accuracy. The trained classical stochastic control reaches 84.48%, showing that the temporal task is learnable under this logical interface. [Task contract, model and gradient reference](../RECURRENT_LEARNING_DIAGNOSIS.md)

## Held-out sampled-spike results

Each entry is the mean of three exploratory seeds with 3,072 held-out trajectories per seed and policy. The delays are two and three bins from the sender's final input. Exact methods enumerate the trained model. The sampled methods both use 10,240 training trajectories per run, with an additional model-score privilege for REINFORCE.

| Family and delay | Untrained | Exact reward | Exact marginal likelihood | Model-score REINFORCE | Shot-only SPSA |
| --- | ---: | ---: | ---: | ---: | ---: |
| Coherent, 2 | 50.16% | 58.32% | 55.02% | 55.74% | 50.90% |
| Coherent, 3 | 50.01% | 54.11% | 50.71% | 52.29% | 49.63% |
| Dephased, 2 | 50.50% | 57.66% | 54.95% | 57.07% | 50.54% |
| Dephased, 3 | 49.45% | 51.89% | 50.40% | 50.84% | 49.53% |
| Classical, 2 | 49.77% | 77.86% | 84.48% | 84.44% | 75.00% |
| Classical, 3 | 50.50% | 80.82% | 80.39% | 79.89% | 57.25% |

The coherent exact-reward gain occurs in actual decisions. Its probability diagnostic rises from **56.84% to 61.70%** at delay 2 and from **53.08% to 56.61%** at delay 3. The diagnosis does not count a shrinking probability-to-spike gap as success. The probability threshold and polarity were fitted on separate trajectories. The probability diagnostic can improve more than sampled decisions, as with coherent marginal likelihood at delay 3. It remains a privileged readout. [Archived per-seed outcomes](../evidence/phase04_exploratory.jsonl)

## What limits the tested learners

- **Exact dynamics leave useful learning headroom.** At delay 3, coherent exact reward rises from 50.06% to **55.28%** exact expected spike accuracy, and model score reaches **53.40%**. The two advantages are approximately 5.22 and 3.34 points. Exact outperforms model score on all three paired starts, with a 1.88-point mean difference driven mainly by the third. A learned example shows attainable performance. The small number of starts supplies no global capacity ceiling or confirmatory comparison.
- **Shot noise dominates the tested perturbation estimator.** Coherent SPSA finishes at **50.25% and 50.24%** exact expected accuracy, essentially unchanged from initialization. At the initial parameters the exact SPSA variance decomposition assigns more than **99.8%** of its trace covariance to sampled rollouts in each of six seed-by-delay cases. Its finite-perturbation mean still differs from the true gradient by 17–49% in relative norm. This separates the variance problem from another possible source of error. It concerns a fixed perturbation, step and shot budget, and does not predict all perturbation or local methods. [SPSA variance archive](../evidence/phase04_perturbation.jsonl)
- **Known variance reductions help without establishing an efficiency ranking.** At coherent delay 3, raw, centered and terminal-marginalized score variance traces at initialization are **6.349, 3.203 and 0.898**. Per-episode SNRs averaged across seeds are **0.0061, 0.0086 and 0.0163**. Even the last corresponds to about 0.13 for a batch of 64. Exact enumeration checks each estimator's mean against the same gradient. After model-score learning the terminal-marginalized SNR averages 0.0440 at delay 2 and 0.0104 at delay 3. Those are different trained parameters. At initialization the longer-delay coherent SNR is slightly higher than the shorter-delay value, so the pilot supplies no monotone delay law.
- **Memory and communication require separate diagnostics.** For coherent exact reward at delay 2, privileged receiver-state discrimination of the old sign drops from **55.46% to 51.44%** as actual task accuracy rises. It does not establish harmful memory loss. Removing the return edge from the coherent delay-3 exact-trained network reduces exact expected performance from **55.28% to 52.99%**. This frozen-policy intervention shows some use of recurrence. The forward cut remains at chance. Coherent exact reward changes the firing fraction from **50.66% to 52.50%** at delay 2 and **51.55% to 49.54%** at delay 3. Measured bit budgets are unchanged. [Diagnostics and definition of the privileged state score](../RECURRENT_LEARNING_DIAGNOSIS.md)

## Scientific decision

The pilot identifies a concrete weak-signal phenomenon for the tested shot-only implementation and an exact-versus-model-score gap at the longer delay. It leaves unresolved whether established access-matched methods can close either gap. The published local SQS rule uses a different output graph and supervision pattern. This pilot did not test it, compare tuned classical critics or optimize population capacity. The strong classical control establishes task competence and offers no quantum-specific learning claim.

The strongest next test, if authorized, is narrowly to ask whether an established perturbation variance remedy or a compatible local SQS baseline recovers a meaningful fraction of the exact-reward gain at the same measured-episode budget. The exact-gradient path and data-access accounting should remain controls. Another model or learning rule would be premature. Phase 04 ends at this gate with exploratory evidence only.

**PROMISING LIMITATION — TARGETED INVESTIGATION REQUIRED**

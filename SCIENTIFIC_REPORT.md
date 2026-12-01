# Learning and Readout Limits in Stochastic Quantum Spiking Neural Networks

*An Exploratory Investigation of Memory, Classical Equivalence and Temporal Credit Assignment*

Ferrari Pietro · Research programme with substantial Codex contributions · December 2026

## Abstract

A stochastic spiking module can retain information that its binary output cannot express. We studied this distinction through exact finite-memory comparisons, a driven partial-SWAP instrument, a three-bin learning benchmark and small recurrent simulations. The isolated qubit frontiers are attained by Lüders updates. For a driven two-bin witness, a one-bit classical process exactly reproduces the measured quantum law despite a separation from the Lüders reference. On the three-bin task, a causal classical policy attains the same **89.0625%** optimum as the general one-qubit model. In the recurrent task, **73.10%** is a certified native-readout upper bound. An ideal controlled readout exceeds it on a frozen carrier, while the last incoming spike and cue already suffice to attain that carrier’s **88.25%** optimum. The experiments used simulated binary observations, alongside separately reported exact calculations. They identify limitations of particular estimators and readout controls without establishing a new algorithm or a quantum advantage.

## 1. Research question and predecessor

How much task-relevant information does a stochastic system express through its emitted spikes, and how much remains accessible only in private state, earlier messages or unrestricted readout controls? The predecessor compared fitted decoders on fixed width-128 histories. Increasing terminal observation from 16 to 128 modules improved exact-probability decoding by **10.96 percentage points** and spike decoding by **6.30 points**. Their gap widened by **4.66 points** (paired 95% CI **3.83–5.49**), including widening in dephased and classical controls. That finding motivates the distinction between modeled probabilities and actual emitted decisions. This archive uses the predecessor’s gate as a reference and develops separate small benchmarks, proofs and simulations. [Predecessor v1.0.1](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/releases/tag/v1.0.1) · [Programme formulation](reports/PHASE_00_REPORT.md)

Three distinctions control the interpretation. A population Bayes optimum describes the declared observation law. A finite optimizer produces attainable examples and may leave representational headroom. Sampled performance reflects the actual emitted bit, whereas access to modeled emission probabilities, hidden states or counterfactual branches is a separately charged diagnostic or training privilege. Equal logical storage and communication do not equate calibration, gate time, energy or computation.

## 2. Exact finite-memory results

### Isolated two-read memory

A joint writer sees three independent fair signs before the first read. A bit or qubit crosses the write cut. The first spike is public and the later query selects one of the two remaining signs. Write $x=2P_{\rm early}-1$ and let $g$ be twice the mean improvement in late Bayes accuracy over the public-only decoder. Both decoders condition on the declared public context, including any public seed.

| Persistent memory and readout | Exact mean residual frontier |
| --- | --- |
| One classical bit | $g=(1-x)/2$ |
| Two classical bits | $g=1-x/2$ |
| One qubit with tied early and late strengths | $g=(1-x^2)/(2\sqrt{2})$ |
| One qubit with a projective last read | $g=(1-x)/\sqrt{2}$ |

These formulas use the specified fair joint-write interface and optimized calibrations. For fixed effects, an arbitrary outcome-conditioned qubit channel leaves the optimum unchanged. The proof compares signed branch trace norms and attains their joint bound with a Lüders update. At 75% early accuracy, the sharp-late qubit and one-bit classical boundary constructions give 67.68% and 62.50% per late query, each with a 50% public baseline. Two bits give 87.50% there. These are boundary constructions for residual utility, so their absolute accuracies alone do not characterize all early/late policies. The projective bound also covers adaptive continuations on the same isolated memory ending in one binary decision. The independent AI review sharpens the two-bit result and qualifies finite-sample estimation when a public seed is observed. [Proofs](THEORETICAL_RESULTS.md) · [Independent review](reports/PHASE_01R_MATHEMATICAL_REVIEW.md)

### Driven two-bin receiver

With a fixed noisy incoming drive and one stored qubit, the physical partial-SWAP witness attains **70.5407%** late accuracy at **56.25%** early accuracy. At the same early score and centered drive amplitude, a relaxed Lüders reference has a certified late upper bound of **63.671875%**. This implies a joint-law separation for the input-labelled distribution, and the bound need not be tight. A tied one-bit stochastic kernel exactly reproduces the witness law. A receiver with freely chosen classical write and emission rules attains **100%** under the same logical storage and observation budget. The broader two-bin reduction uses a common eigenbasis for terminal effects. Extending the same population recursion to all horizons needs a stronger invariance condition, and the witness can expose coherence after an extra use. [Derivations](DRIVEN_INSTRUMENT_THEORY.md) · [Independent review and tighter bound](reports/PHASE_02R_MATHEMATICAL_REVIEW.md)

### Three-bin competing writes

Two private bits arrive successively and are reported through a fixed noisy public law. A final query asks for AND or OR. The optimized one-bit classical receiver and general one-qubit instrument each attain **57/64 = 89.0625%** mean accuracy. A classical write whose choice of AND or OR depends on the first public report achieves equality. Copying either raw bit reaches **78.125%**. Pulse-level attainment and quantum optimality for logarithmic loss remain open.

Three established estimators trained the second write with a fixed decoder over eight matched starts. The raw score, public-reward baseline and binary action-averaged score produce **88.18%**, **88.25%** and **88.12%** mean held-out sampled accuracy. Initial gradient variance falls from **0.1582** to **0.0605** with the baseline and to **0.0293** with action averaging. Crossing learning curves leave sample-efficiency ordering unresolved. The diagonal quantum realization has the same trajectory law for this check. [Theory and benchmark](LEARNING_THEORY.md) · [Learning report](reports/PHASE_03_REPORT.md)

## 3. Recurrent learning and readout

In the two-cell benchmark the sender receives two tokens in a private order. A fresh cue reaches the receiver at the final bin, and its single sampled spike scores whether the cue matches the sender’s earlier sign. Cutting the forward edge gives 50% expected accuracy. Exact model-based reward optimization improves coherent sampled decisions, but three-seed pilots reach **58.32%** and **54.11%** held-out at delays two and three. The tested sampling-only perturbation estimator remains near chance. [Recurrent pilot](reports/PHASE_04_REPORT.md)

The six-start follow-up compares two SPSA settings, occurrence-wise quantum parameter shifts and two privileged model-score estimators at **10,240 simulated training episodes** per run. At the initial coherent delay-three checkpoints, the mean signal-to-noise ratio is **0.0087** for the unbiased occurrence-shift estimator and **0.1568** with two-bin model averaging. The latter requires access to model derivatives and hypothetical continuations. It does not show a reliable learning-efficiency advantage over one-bin averaging. For the same delay, the two-bin estimator reaches **51.99%** mean held-out sampled accuracy and the separately trained 160-step exact-reward reference reaches **54.92%**. These results concern the tested graph, budgets and estimator settings. [Matched-budget diagnosis](reports/PHASE_04B_REPORT.md)

For a native terminal port with one shared cue-gain sign and the original angle range, the two cue-conditioned effects imply the global upper bound $1/2+\cos(\pi/8)/4\simeq73.10\%$ on the task. The best attained native classical control score is **84.94%** expected accuracy on a separate carrier. A programmed-basis partial-SWAP circuit with no extra persistent memory or pointer reaches **77.31%** on a frozen coherent witness where the archived native readout reaches **64.24%** and terminal-only retuning reaches **64.34%**. The increase requires new local pulse selection and offline calibration. Its device cost remains unmeasured.

The last incoming spike and cue alone attain **88.25%**, the exact conditional-discrimination optimum for this witness. They also attain the optimum on all ten main delay-two coherent carriers, including four fresh initializations. At delay three, using coherence at the terminal cut adds at most **0.57 points** over an optimized population read on the same frozen carrier. One common projective axis per carrier with local classical processing matches the exact contextual optimum in every tested coherent case. These are population scores of single binary outcomes in an ideal model. Results on frozen carriers alone leave the role of upstream coherence unresolved. [Readout derivations and resources](ADAPTIVE_READOUT_THEORY.md) · [Independent-carrier comparison](reports/PHASE_05_REPORT.md)

## 4. Review status and unresolved questions

| Scope | Verification |
| --- | --- |
| Phase 00 formulation | Separate AI review of the proposed mathematical question, causal assumptions and scientific gap. [Review](reports/PHASE_00_MATHEMATICAL_REVIEW.md) |
| Isolated frontiers and their extensions | Independent AI proof review with additional derivations and a finite-sample qualification. [Phase 01R](reports/PHASE_01R_MATHEMATICAL_REVIEW.md) |
| Driven witness, bound and classical reduction | Independent AI proof review; tighter Lüders certificate and extended two-bin analysis. [Phase 02R](reports/PHASE_02R_MATHEMATICAL_REVIEW.md) |
| Three-bin bound, recurrent experiments and terminal readout proofs | Internal analytic, numerical or reproducibility checks. The archived results have no separate scientific review on record. [Phase 03](reports/PHASE_03_REPORT.md) · [Phase 04B](reports/PHASE_04B_REPORT.md) · [Phase 05](reports/PHASE_05_REPORT.md) |

Independent AI review here means a separate AI analysis of the specified scope. Human contributions include direction, decisions and approval of bounded next steps. The archive records no independent human peer review. The full phase-by-phase record identifies who selected tasks, derived proofs, wrote source and carried out checks. [Contribution log](AI_LOG.md) · [Decision record](DECISIONS.md)

The closed questions are specific. Adding a post-outcome channel to the isolated architecture does not move its optimized frontier. The driven witness has a small exact classical representation. The three-bin comparison establishes no need for a new credit estimator. Existing terminal routing resolves the main frozen-carrier case. The results leave open streaming and longer-horizon capacity under other causal constraints, device-level accuracy and cost, and access-matched learning comparisons on other tasks. Exact equivalence to the closest three-bit sequential protocol was not established in the scoped literature search, and the complete published local quantum-spiking training rule was not tested on a compatible task. The archive makes no priority claim. [Literature scope](LITERATURE_REVIEW.md) · [Research gaps](RESEARCH_GAP_MATRIX.md)

## 5. Evidence and reproduction

The repository includes analytic derivations, review reports, generation and verification scripts, and the original synthetic evidence with checksums. The release sanity check validates the archived numbers and runs finite mathematical and computational fixtures without repeating training. Full replay commands are documented separately. [Reproducibility](REPRODUCIBILITY.md)

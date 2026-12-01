# Learning and Readout Limits in Stochastic Quantum Spiking Neural Networks

*An Exploratory Investigation of Memory, Classical Equivalence and Temporal Credit Assignment*

This research archive asks how much information a stochastic spiking module can retain and express when its decisions must use actual binary spikes. It combines exact results for small memory models with exploratory simulations of two recurrent cells. The programme establishes several model-specific bounds and equivalences. The learning comparisons support the use of established methods on the tested benchmarks.

- **Isolated memory.** Exact one-bit, two-bit and one-qubit frontiers quantify the value of private memory beyond the early spike. A Lüders instrument attains the optimized qubit frontier even when more general outcome-conditioned updates are allowed.
- **Driven receiver.** A partial-SWAP qubit instrument exceeds an optimized Lüders bound at a matched operating point. One classical bit reproduces its complete measured law.
- **Competing writes.** A causal classical write and the general qubit receiver share the exact three-bin optimum of **89.0625%**. Three established learning estimators give approximately **88.1–88.3%** held-out sampled accuracy. The runs support a variance comparison but leave learning efficiency unresolved.
- **Recurrent readout.** The native terminal port has a **73.10%** population upper bound under the declared controls. A programmed basis beats it on a frozen carrier, but a Boolean decision using the last incoming spike and cue alone reaches that carrier’s exact **88.25%** optimum.

Start with the [scientific report](SCIENTIFIC_REPORT.md) for the assumptions, numbers, review status and limits. [Reproducibility](REPRODUCIBILITY.md) gives a quick check and phase-by-phase replay commands. The [contribution log](AI_LOG.md) separates human direction, Codex work and independent AI review. The archive establishes neither a new learning algorithm nor hardware or quantum advantage.

This is a follow-up to [*Scalable Quantum Spiking Networks*, v1.0.1](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/releases/tag/v1.0.1). That study measured a gap between probability-based and sampled-spike decoding. The present work uses its instrument as a reference and asks smaller theoretical and computational questions using independently generated synthetic evidence.

| Location | Contents |
| --- | --- |
| [Theory and derivations](THEORETICAL_RESULTS.md) | [Driven instrument](DRIVEN_INSTRUMENT_THEORY.md), [competing writes](LEARNING_THEORY.md), [measurement constraints](MEASUREMENT_CONSTRAINED_LEARNING.md) and [adaptive readout](ADAPTIVE_READOUT_THEORY.md) |
| [reports/](reports/) | Phase reports and separate AI reviews of the isolated and driven proofs |
| [scripts/](scripts/) and [evidence/](evidence/) | Standalone Python and C++ source, synthetic archives and [checksums](SHA256SUMS) |
| [Bibliography](BIBLIOGRAPHY.md) and [citation](CITATION.cff) | Primary literature, programme attribution and citation metadata |

Licensing is specified in the [rights and attribution notice](NOTICE.md).

# Phase 02 — Driven instrument theory

**30 November 2026 · Scientific decision gate**

The supervisor accepted the Phase 01R proof review and authorized its two-bin receiver extension. The isolated-state claim stays closed. This phase asks whether a first input that directly controls the SQSN preparation can leave predictive information in the physical memory update that an optimized Lüders reference cannot recover at the next read.

## Joint-law result

Use the published one-memory SQSN gate with two centered drives, $\gamma=\pi/3$ and $\beta=-\arctan(1/2)$. The first fair source bit chooses the first drive. The receiver emits $S$ and loses access to that input. The second drive is set by a delayed sender spike agreeing with the past input with probability $33/64$. The public decoder sees that spike. It carries new evidence about the first input and, unlike a relay of $S$, is conditionally informative as a message given $S$.

Every first and second outcome is reachable at both input values. At the matched physical effects the Lüders reference leaves the first branch memory in $|0\rangle$ for both past inputs. For any fixed delayed drive, the physical probability of the joint event $S=-,V=+$ rises with the first input, while the marginal probability of $S=-$ falls. A single late effect for that public context cannot reproduce the two opposite contrasts on the Lüders states. This remains impossible when the terminal effect is independently adjustable for each $(S,D)$. The hidden old drive, rather than just the early measurement outcome, indexes the polar update. The same obstruction already occurs with a fair independent incoming spike or a relay of $S$. A sender carrying source evidence is therefore neither necessary for this particular obstruction nor omitted from the primary test. [Joint-law criterion and witness](../DRIVEN_INSTRUMENT_THEORY.md)

## Certified comparison

Score the first input first from $S$ and then from the complete available late history. The public-only score uses $(S,D)$. At the prescribed centered drives all reference choices with the matched early bias have the same public-only score. The optimized reference cap grants arbitrary context-dependent final POVMs, so it applies a fortiori with one shared late calibration.

| Receiver | Early accuracy | Public-only late accuracy | Intact lag-one accuracy |
| --- | ---: | ---: | ---: |
| Physical SQSN witness | 56.25% | 56.25% | **70.5407%** |
| Optimized Lüders reference at the same early bias | 56.25% | 56.25% | **At most 64.0625%** |
| Classical one-bit boundary-dephased SQSN kernel | 56.25% | 56.25% | 70.5407%, with the entire joint law matched |
| Optimized classical stochastic one-bit receiver | 56.25% | 56.25% | **100%** |

The physical receiver beats the relaxed reference by at least **6.4782 percentage points**, both absolutely and incrementally over its public transcript. The strict gain also survives allowing the reference to choose any centered early-drive amplitude, with a looser cap of 69.2402% at the same early bias. The exact physical score follows from a Bayes rule on the two observed bits and the source law. The reference certificate bounds its signed branch trace norms after conditioning on the delayed input. A separately adjustable reference terminal measurement is allowed in the bound. No optimizing fit is used as evidence. [Analytic certificate](../DRIVEN_INSTRUMENT_THEORY.md#4-certified-lag-one-performance-bound-after-reference-optimization) · [Deterministic checks](../scripts/verify_phase02.py)

## Scientific interpretation and remaining obligations

- The driven physical family attains a higher lag-one score at one matched early operating point. It also has a joint law unavailable to the optimized reference. This establishes local headroom relative to a particular update restriction, rather than a full recurrent frontier or a dimensional quantum advantage.
- Diagonal terminal effects let a two-state classical population kernel reproduce the physical law exactly. A stronger one-bit cell can store and later report the first input. The mechanism demonstrated here is causal writing of the past drive into retained memory populations. It survives dephasing before the second bin.
- Enlarging the attainable score at this point, learning to reach it, and improving data efficiency are separate claims. Phase 02 establishes the first relative to Lüders and a temporally distributed accessibility effect. It supplies an attribution benchmark for learning-principle design, with no tested convergence or resource advantage. A quantum-specific learning claim would need a justified new task or constraint, evidence of headroom against both simple physical and optimized classical writes, and an explicit access budget.
- The archived gate, logical storage matching and primary-source connections are recorded in the theory. A future review should verify the sign convention, the causal cut, the centered-drive reference bound and the exact dephased realization. Device costs, full driven frontier, differently centered first drives, and endogenous sender dynamics remain unresolved. The isolated frontiers, their adaptive terminal extension, and the seed-conditioned estimation qualification are consolidated separately. [Verified isolated results](../THEORETICAL_RESULTS.md)

Phase 02 closes the equivalence and matched-point comparison for the tested receiver. The broader programme remains open at the supervisor's next substantive decision. No network implementation or training is part of this result.

**CERTIFIED PERFORMANCE BENEFIT ESTABLISHED**

# Phase 04B — Measurement budget and gradient diagnosis

**30 November 2026 · Exploratory scientific decision gate**

The supervisor accepted the Phase 04 diagnosis and authorized one matched comparison of established estimators. The temporal source, two-cell topology, native pulse family and held-out protocol were retained. The strongest new result is an analytic upper bound on the native terminal instrument. The current architecture can leave information in memory that its terminal cue interaction cannot express in the decision spike. [Methods and proofs](../MEASUREMENT_CONSTRAINED_LEARNING.md)

## Measured-equivalent learning

Each entry is mean held-out sampled accuracy ± sample SD in percentage points across six paired starts. Each sampled trainer used **10,240 complete simulated episodes per run**. Evaluation used the original independent 3,072-trajectory protocol. The two model-score arms use privileged model computation. The shift arm requires individually addressable pulses and recorded local drive values in addition to final measured rewards.

| Family and delay | Narrow SPSA | Wide averaged SPSA | Occurrence shift | One-bin model score | Two-bin model score |
| --- | ---: | ---: | ---: | ---: | ---: |
| Coherent, 2 | 50.30 ± 0.82 | 52.26 ± 3.22 | 50.97 ± 1.38 | 58.93 ± 5.23 | 58.83 ± 5.05 |
| Coherent, 3 | 50.35 ± 0.94 | 50.70 ± 0.79 | 50.89 ± 0.93 | 52.22 ± 2.68 | 51.99 ± 2.09 |
| Classical, 2 | 67.57 ± 12.56 | 77.89 ± 3.96 | — | 81.30 ± 7.85 | 84.05 ± 1.49 |
| Classical, 3 | 60.88 ± 11.87 | 68.99 ± 12.90 | — | 81.05 ± 2.14 | 81.35 ± 2.06 |

At coherent delay 3 the population decision accuracy of two-bin score learning rose from 50.03% to 50.78% after 2,560 episodes and 52.18% after 10,240. Its held-out performance trails the exact-reward 160-step reference by **2.93 points**. A descriptive paired t interval across the six starts is **−4.95 to −0.92 points**. It is a pilot interval, with no multiplicity or confirmation claim. The two-bin and one-bin score arms differed by −0.23 points at the same delay, with a descriptive paired interval of −2.17 to +1.71. Lower variance did not establish a better learning curve. At the same delay, changing both SPSA displacement and direction averaging raised the classical mean by 8.12 points and the coherent mean by only 0.35, with wide paired uncertainty. [Training and resource data](../evidence/phase04b_train.jsonl)

## Gradient diagnosis

At coherent delay 3, exact batch-moment calculations at the shared initialization give the following means across six starts. SNR uses the mean estimator gradient and its noise. Mean alignment is cosine with the true gradient before sampling noise. RMS alignment includes the sampled update's squared norm.

| Estimator | Variance trace | SNR | Relative mean bias | Mean alignment | RMS alignment |
| --- | ---: | ---: | ---: | ---: | ---: |
| Narrow SPSA | 0.9153 | 0.0098 | 34.1% | 0.979 | 0.0097 |
| Wide averaged SPSA | 0.0993 | 0.0054 | 92.9% | 0.596 | 0.0037 |
| Occurrence shift | 2.5515 | 0.0087 | 0 to numerical tolerance | 1.000 | 0.0087 |
| One-bin model score | 0.0125 | 0.1193 | 0 to numerical tolerance | 1.000 | 0.1183 |
| Two-bin model score | 0.0076 | 0.1568 | 0 to numerical tolerance | 1.000 | 0.1544 |

Occurrence shifts preserve the gradient mean for the adaptive quantum trajectory, but leave little useful direction signal per update at this budget. Their initial coherent delay-3 SNR ranges from 0.0034 to 0.0118 across starts. The two-bin model score ranges from 0.0668 to 0.2330. Wide SPSA substantially lowers variance while increasing finite-perturbation bias. The decomposition is estimator- and checkpoint-specific. For coherent delay 3 the mean rollout share of occurrence-shift variance is **95.5%** initially and **90.0%** at the shared 160-step exact-reward checkpoint. The wide-SPSA share moves from **99.96% to 98.70%**. The endpoint gradient is small, so relative biases can become very large even when the absolute bias is modest. The one- and two-bin scores use additional model access and the latter charges four times as many hypothetical terminal prefixes. [Exact moments at three checkpoints](../evidence/phase04b_moments.jsonl)

Both families show weaker exact gradients in the longer task at the six common initializations. The mean coherent norm drops from **0.01794 to 0.01307**, and the classical norm from **0.13905 to 0.08072**. Under the same stochastic observation budget, the classical one-bin score still has **0.400** initialization SNR at delay 3, versus **0.119** for coherent. Per-bin exact derivatives at trained parameters can be much larger than the total tied-parameter derivative because contributions can cancel. These checks support a temporal and signal-scale diagnosis. They do not establish a universal delay law, and the earlier three-seed Phase 04 gradient comparison remains valid for its own seeds. [Temporal decomposition](../evidence/phase04b_temporal.jsonl)

## Exact optimization and a certified architectural limitation

Training longer from the same starts raises coherent expected accuracy from **60.24% to 60.32%** at delay 2 and from **55.20% to 55.24%** at delay 3. At delay 3, alternate-start BFGS reaches **55.48%** on average. The best attained expected scores over the prescribed coherent diagnostics are **64.24% and 56.47%**. At delay 3, exact likelihood lowers the mean terminal marginal NLL from **0.970 to 0.665 nats** relative to 640-step reward training while lowering sampled-channel expected accuracy from **55.24% to 51.57%**. Optimization, initial conditions and objective choice matter, but none of the achieved exact-training scores is a representational ceiling. [Optimizer and objective archive](../evidence/phase04b_arch.jsonl)

**The certified native terminal ceiling is 73.10%.** With the fresh cue entering only the terminal affine drive and the final spike interpreted directly, the two cue-conditioned effects have a common spectral interval of width at most $\cos\gamma$ for their difference across all incoming-bit values. This bounds expected match accuracy by $1/2+\cos(\pi/8)/4$ for the searched native coupling interval, even with arbitrary earlier memory and routing. It also bounds the dephased instrument. The classical control already attains **84.94% and 84.55%** expected accuracy, so better optimization of the native SQSN cannot close the entire gap in this interface. The bound need not be tight.

A free binary head conditioned on cue and the last sender bit can use more of the **same frozen carrier**. At the 640-step reward endpoints the coherent native-to-free change is **60.32% to 78.55%** at delay 2 and **55.24% to 64.74%** at delay 3. On one fixed delay-2 carrier the exact free-head score is **88.25%**, while its native readout attains **64.24%**. This is an analytical relaxation, with no measured claim that such a head has the same device cost. It isolates the native terminal cue interaction as a real bottleneck and leaves open how much upstream memory, optimization and control constraints account for the remaining gap. [Terminal bound and fixed-carrier proof](../MEASUREMENT_CONSTRAINED_LEARNING.md)

## Decision

The weak shot-only gradient persists in the tested established configurations at this budget. That finding alone does not establish an unresolved learning rule problem, and the full published local SQS learner remains untested on a compatible task. The terminal-effect certificate is the stronger explanation of why even optimized native reward training cannot match the classical control.

The strongest next question, if separately authorized, is whether a physically admissible **cue-conditioned terminal readout** can recover the unused information on a frozen carrier under the same one-spike decision budget. Quantify extra control and calibration cost before changing the upstream learner. The study ends here with exploratory runs, an internal proof check, and a narrow architectural result.

**ARCHITECTURAL LIMITATION REQUIRES INVESTIGATION**

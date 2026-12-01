# Research specification

## Programme question and evidence

Can a spiking module improve the usefulness of actual single-shot emissions while retaining local information for a future task, under a shared classical communication constraint?

The immutable SQSN predecessor widened the fitted probability-minus-spike accuracy gap by 4.66 percentage points, paired 95% CI [3.83, 5.49], when terminal observation increased from 16 to 128 on fixed width-128 histories. Widening also occurred in dephased and adaptive classical stochastic controls. It motivates the observation-interface question without deciding a learning, memory or quantum separation claim. [SQSN release](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/releases/tag/v1.0.1)

Phase 01 tests the following narrower question. Can a fixed-effect state update enlarge the exact early-spike versus incremental delayed-accuracy frontier when a single binary port is used twice and the late detector is stronger? This is an ideal finite theory study with a joint write; the predecessor's recurrent architecture is a separate setting.

## Causal interface and resources

| Item | Phase 01 contract |
| --- | --- |
| Input and writer | Three independent fair signs $A,B,C$. Both writers see the same triple in a single joint write before either output. The source is then disconnected. Quantum writes can prepare any one-qubit ensemble. Classical writes can prepare any stochastic one-bit encoding. Mixtures are allowed. |
| Storage and timing | One qubit or one classical bit remains after the write and between reads. $S$ is one public output bit. Then an independent uniform query $j$ reveals whether to guess $B$ or $C$. One bit $V$ is read from the continuing memory, with no surviving private state needed after $V$. No input replay, extra private record or label-dependent control. |
| Context | Source-independent public seed $R$ is available to every stage and each scoring baseline. Early decoder observes $S,R$. Late decoder observes $S,V,j,R$. Public-only decoder observes $S,j,R$. Both classes may use these contexts to their full Bayes value. |
| Early quantum instrument | Qubit effects $E_s=(I+s\eta Z)/2$, $0\le\eta\le1$. Reference update $\sqrt{E_s}\rho\sqrt{E_s}$. The relaxed family allows any qubit channel $\Phi_s$ after that branch, before the query. It adds no source-bearing memory and no new public outcome. |
| Late quantum operation | Two fixed rotations implement Pauli $X$ or $Y$ with the same detector and common late strength $\nu$. No outcome-dependent terminal hardware change. $\Phi_s$ can use $S$ before the query; it cannot choose independent corrections for the two query settings. The classical decoder still has $S$. |
| Calibration | The symmetric comparator ties $\nu=\eta$. The asymmetric model sets $\nu=1$ and selects $\eta$ before evaluation. The proof also covers fixed $0\le\nu\le1$. Both strengths are fixed within a run and across trials at a point. The primary interior optimal asymmetric points have $0<\eta<\nu$. |
| Classical comparator | Any one-bit stochastic transition can jointly emit $S$ and retain a private bit. The late read may access that bit, the public outcome, the query and seed. Classical nondestructive read and full decoder freedom are allowed. The classical policy is not forced to imitate quantum pulse shapes or backaction. |
| Physical resources | Both systems have the same logical storage cardinality, two single-shot bits and the same input, timing and side information. The ideal quantum reference needs one joint state preparation and a fresh pointer preparation, calibrated coupling and binary measurement for each read, plus one fixed cue rotation at the late read. The pointer is reinitialized between reads. Additional feedback gates, ancillary resets, calibration effort, latency, energy and classical computation are platform costs outside the logical equality claim. |

### Motivation for the asymmetric calibration

An early port must emit a bit while a private state still has a job to do. The final port has no later state to protect and can spend a stronger interaction on readout. One ideal circuit realizes both settings with a fresh pointer qubit initialized in $|0\rangle$. For memory eigenvalue $z=\pm1$, rotate the pointer about its $Y$ axis through $\pi/2-z\theta$ and measure pointer $Z$. The probabilities are $(1+s z\sin\theta)/2$ and the conditional memory update has the positive square-root Kraus operator. Select $\sin\theta=\eta$ early and $\sin\theta=\nu$ late; apply the appropriate fixed rotation of the memory first when the late query asks about $X$ or $Y$. This is a dimension-preserving realization with a variable measurement strength, using one pointer outcome per read. Tunable ancilla-mediated partial readouts have experimental precedent. No particular SQSN circuit or hardware calibration was derived or validated in this phase. [Sequential partial measurements](https://arxiv.org/abs/1311.2899) · [Optical sequential random access experiment](https://arxiv.org/html/2001.04885)

Free outcome-specific terminal POVMs would absorb $\Phi_s$ by adjoint pullback. The fixed query pulses forbid this general reparameterization inside the physical family. The [frontier proof](THEORETICAL_RESULTS.md) still shows equality of optimized scores even with a larger, norm-bounded terminal class. This distinguishes an empirically measurable change for fixed writes from a frontier enlargement.

## Estimands and scientific tests

- **Early access.** Use $x=2P_{\rm early}-1$ with the Bayes decoder on $(S,R)$. An early-only optimum leaves no headroom in early accuracy. Compare at a specified $x$ or a suboptimal reference with declared headroom.
- **Late retained utility.** For each query use $g_j=2(P_{{\rm late},j}-P_{{\rm public},j})$ and report both accuracies and the equal-weight mean increment. A valid reset holds only public context fixed and regenerates the late bit, matching the optimal public-only Bayes score. Frozen-decoder reset sensitivity is a separate quantity. Late accuracy floors are independent constraints on any subsequent empirical claim.
- **Attribution.** At fixed early effects and writes, varying the update holds the exact early law fixed. Compare fixed-write effects and then compare families optimized over the same allowed writes. The exact-probability readout is a privileged diagnostic and can reveal a label perfectly at arbitrarily small nonzero spike contrast in the sign construction.
- **Learning.** A quantum–classical separation, a frontier gain from an additional state transformation, and a feasible learning procedure are three independent claims. Evaluation of any eventual learner would need declared labels and observed outcomes, rollout and reset counts, matched access, simple baselines and held-out performance. Phase 01 provides none of that empirical evidence.

## Gate outcome

The calibrated asymmetric read improves the qubit frontier over the symmetric setting and gives a one-qubit versus one-bit result. The allowed state-update family attains precisely the simple Lüders frontier, and the optimized projective-late envelope equals the two endpoint strategies' convex hull. The [Phase 01 report](reports/PHASE_01_REPORT.md) closes the tested update question. Any alternative direction, neural experiment or hardware study needs a new scientific decision.

## Phase 02 driven receiver

The supervisor authorized the Phase 01R extension from commit aa138d1. The isolated score result above remains in force. The authorized extension compares a physical input-dependent partial-SWAP memory update to the Lüders replacement from the same driven pulse family.

- **Causal source and controls.** A fair past sign $A$ sets a centered first drive on a receiver initialized to $|0\rangle$. After it emits $S$, it receives only a delayed spike $D$ as its new drive. The sender law agrees with $A$ with probability $33/64$ and is conditionally independent of $S$ given $A$. The raw first drive cannot be used as a late control. Both drive settings have full support for each past input and early output.
- **Observable law and comparator.** Fit all joint masses of $(A,S,D,V)$ at shared settings. Independent branch fits that need access to $A$ are outside the late interface. The comparison uses one persistent bit or qubit, one incoming edge event, and one binary outcome per bin. The receiver gate uses a fixed memory rotation and partial-SWAP angle across bins. The optimized Lüders bound also permits arbitrary late POVMs with public context $(S,D)$.
- **Decision metrics.** The first score uses $S$, the second uses $(S,D,V)$, and the public baseline uses $(S,D)$. The receiver must improve a late matched-point bound without giving up early performance. Complete-law separation is reported independently of the score. Compare a boundary-dephased exact law and a fully adjustable one-bit stochastic task control.

Phase 02 established non-equivalence and certified a lag-one benefit over the optimized Lüders reference at one operating point. An exactly matching classical realization attributes the effect to driven state writing rather than useful coherence. Further learning work needs a separate decision. [Driven theory](DRIVEN_INSTRUMENT_THEORY.md) · [Phase 02 gate](reports/PHASE_02_REPORT.md)

## Phase 03 competing-write contract

After Phase 02R the supervisor authorized general stochastic spiking learning with quantum instruments kept as a reference. The verified two-bin physical result survives classical reduction and the isolated fixed-effect frontier claim remains closed.

At the first and second deadline a fresh private fair bit arrives and an independent $9/16$-correct report must be committed. Only one private bit or qubit crosses each cut. The sender-side raw input disconnects after its bin. The second write may use the past spike and the new bit. A fresh independent third-bin query selects AND or OR. The terminal decoder sees the public prefix, query and one freshly observed binary output. Shared calibration seeds may coordinate policies if the full noisy-report law holds conditional on each seed. General stochastic kernels and general qubit instruments have the same logical interface, with the published pulse family a physically constrained subfamily when its calibration is feasible.

The exact one-bit and one-qubit accuracy frontiers at this calibration coincide at $57/64$. Neither raw-copy policy attains it. Phase 03 compares fixed task reward, a public-only reward baseline and standard action marginalization at a known readout. It concludes at a scientific gate, with the [proof](LEARNING_THEORY.md) and [report](reports/PHASE_03_REPORT.md).

## Phase 05 terminal readout contract

The Phase 04 and 04B reciprocal task uses one binary output to decide whether a fresh terminal cue $Q$ matches the private sender sign $A$. Freeze every preterminal operation, including sampled recurrence. At the terminal bin, each receiver may use the existing last incoming sender spike $s$, $Q$ and its existing one-bit or one-qubit memory. Calibration may use the known task law or labelled training episodes. Labels and simulated states stay outside the operational head. The scorer observes the emitted decision bit.

Compare the tied native head, an independently calibrated native pulse head, programmed memory bases at the native partial-SWAP angle, and the ideal conditional Helstrom bound and pointer circuit. Account for the added classical pulse selection, optional Euler pulses and projective or bypass settings. Match access with an optimized cue-plus-spike rule, a local classical bit readout, and a fixed measurement with optimized Boolean processing. Score expected single-shot accuracy under the sampled trajectory law.

On the frozen witness, the programmed full basis clears the native 73.10% bound. The standard local cue-plus-spike decision attains the 88.25% full bound on that witness and attains the corresponding full bound on all ten main delay-two coherent carriers. The exact physical construction and comparison do not establish a new learning mechanism. [Theory](ADAPTIVE_READOUT_THEORY.md) · [Phase 05 report](reports/PHASE_05_REPORT.md)

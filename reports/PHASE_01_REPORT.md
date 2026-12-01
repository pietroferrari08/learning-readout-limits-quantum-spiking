# Phase 01 — Mathematical foundations and asymmetric readout

**30 November 2026 · Scientific decision gate**

The supervisor accepted the Phase 00R corrections and authorized bounded theory. The study used the same ideal two-read interface for a one-qubit or one-bit memory and examined a calibrated change from an early weak detector to a final projective read. A stronger final pulse is physically motivated because the final read leaves no further memory task. It uses the same binary port and a fixed query rotation. The [research specification](../RESEARCH_SPEC.md) defines the shots, storage, accessible transcript and controls.

## Exact result

Measure early performance by the Bayes bias $x=2P_{\rm early}-1$. Measure late memory utility by $g$ equal to twice the mean gain in late accuracy over a Bayes decoder given the early spike, query and public context. The public-only reset reproduces that baseline under the no-bypass condition. Optimize the state write separately in each model.

| Comparison | Exact mean residual frontier |
| --- | --- |
| One-bit classical memory | $g=(1-x)/2$ |
| One qubit with optimized equal strengths | $g=(1-x^2)/(2\sqrt2)$ |
| One qubit with projective late read and optimized early strength | $g=(1-x)/\sqrt2$ |

These are population frontiers on $0\le x\le1$, with $x=1$ a closure point if the late read is required to be strictly stronger. The classical controller has full stochastic and decoder freedom within the shared one-bit contract. The asymmetric optimum attains the stronger line with $\eta^2=x$ and a simple Lüders update. At $x=1/2$, each late query is decoded at 67.68% on the sharp-late qubit boundary, with a 50% public baseline. The matched one-bit boundary construction gives 62.50% with the same public baseline. A two-bit classical construction dominates the qubit line.

**Outcome-conditioned state updates do not enlarge either exact qubit frontier.** The upper bound applies at each fixed pair of strengths, even allowing arbitrary outcome-conditioned qubit channels. It follows from a trace-norm bound on each signed branch after subtraction of the public-only bias, and orthogonality of the three source signs. The simple encoding attains it per query. A frozen commuting write can gain from a state rotation, but that example is readout alignment and does not move the optimized boundary. [Derivations, endpoints and feasibility region](../THEORETICAL_RESULTS.md)

## What this resolves

1. **Established ingredients.** Lüders postprocessing, sequential random access codes, standard two-bit random access optima and orthogonal Pauli geometry are prior results. The optimized sharp-late line is exactly the convex hull of perfect early reporting and the standard late-only code. [Primary sources and scope](../BIBLIOGRAPHY.md#targeted-phase-01-verification)
2. **Derived here.** The public-transcript residual score has an exact per-query ellipsoid at fixed calibration. The symmetric no-improvement result extends to stronger late readout, even if the allowed early state update is any channel with the same effects. The possible technical contribution is the conditional-bias proof and its tightness for the declared interface. Priority remains unverified. The closest sequential three-bit paper was verified at publisher-abstract level, which leaves exact protocol equivalence unresolved.
3. **Unresolved questions.** A constrained streaming write, different score, nonideal circuit or longer recurrent process can change the question. Whether update learning helps in any of these is open under this analysis. The controlled joint-write model does not certify a streaming implementation.
4. **Learning implications.** A dimensional quantum–classical separation is established within the model. A frontier improvement from training the state update is ruled out within the same contract. Reaching the boundary from one-shot data under realistic access, calibration and sample budgets is untested. This says nothing about how useful a learner may be for calibrating a device or improving a suboptimal write. Neither goal supplies the proposed new state-update principle on its own.

## Checks and decision

The analytic upper bound and explicit achieving family certify the result. A [deterministic arithmetic and branch-probability check](../scripts/verify_phase01.py) checks the one-bit correlation bound, calibrated endpoints, sign-coded saturation and finite channel fixtures. The checks are separate from the proof and include no parameter search or training. An independent review, if authorized, should check the signed-branch factors, the conditioning of the baseline on the public seed, the full protocol of the closest three-bit paper, and any proposed mapping from the ideal detector to a specific device.

The termination condition is met for the proposed two-read joint-write state-update direction. The stronger measurement raises the symmetric benchmark to the endpoint convex hull. Freedom to choose the post-outcome channel leaves that calibrated frontier unchanged. Any future research would need a separately motivated reformulation and separate authorization.

**NO SUBSTANTIVE RESEARCH GAP IDENTIFIED**

# Research gap matrix

“Established” refers to the cited assumptions and result. “Open here” describes a question that the reviewed sources leave unresolved for the specified architecture. The [bibliography](BIBLIOGRAPHY.md) records primary references and the [literature review](LITERATURE_REVIEW.md) explains the search.

| Topic | Established or partly established | Missing transfer or open here | Closest evidence |
| --- | --- | --- | --- |
| Information-aware classical spikes | Established for stochastic spiking encoders and trained temporal decoders. | Conditional persistent-state cost after the same emitted spike is not a required criterion in those formulations. | VDIB, VOWEL |
| Temporal representations | Past–future bottlenecks, causal-window relevance and directed-information objectives. | Specify deferred retrieval and side information before picking a measure. Benchmarking lag reconstruction establishes retrieval. | PRED, PFIB, VDIB |
| Learning with constrained binary communication | Task-driven learning through stochastic spikes and an external noisy channel, including sparsity. | In a measured recurrent instrument the communicative outcome both controls feedback and leaves residual local memory. Explicitly match the communication interface. | WIRE, SQS |
| Quantum information bottlenecks | Coding theorems, channel optimization, and quantum network training. | Which relevance survives a restricted one-bit observation and a finite causal continuation? Block-coding rates and quantum-state MI do not answer this deployment question. | QPF, QRD, QOP, QALG, QNNIB |
| Quantum spikes and local learning | Already demonstrated with conditional local memory and global learning signals. | Compare objectives at matched training costs and delayed-task floors. Local simulator access and physically available scores differ. | SQS, HQMM |
| Finite-measurement QRC | Finite ensembles, weak/projective trade-offs, optimized strengths, online protocols and replay scaling. | Test task learning with actual committed bits from the continuously used modules and a fixed declared transcript. | REC, WEAK, BACK, FEED, WFEED, AMP, BUF |
| Instruments and memory | Information–disturbance frontiers, optimal sequential RAC instruments, recoverable quantum memory and conditional information diagnostics. | Phase 01 gives an exact null for optimized fixed-effect updates in the two-read model. Recurrent transfer is open and requires a distinct physically motivated constraint. | DIST, RAC, RAC3, LUD, CTRL, LOSS |
| Temporal credit assignment | Score and perturbation learning, eligibility traces and matched local examples. | Efficient estimator of the objective with realistic access to conditional quantum memory. Exact likelihood differentiation is an oracle. | RF, VOWEL, EPROP, SQS, SHIFT |
| Population coding | Task-aligned covariance matters in multiple established observation models. | Determine whether an alignable noise mechanism contributes to learned, fixed-budget spike improvements after controlling mean separation and public history. | POP, REC, SQSN |

## Phase 00 candidate ranking

| Rank | Question and importance | Potential contribution and quantum relevance | Tractability, test and classical alternatives | Falsifiers and main risks |
| --- | --- | --- | --- | --- |
| 1 | Can a learned binary instrument improve early spike decoding while preserving useful private memory for a fresh, later task query, at fixed communication and local storage? Separates what the port communicates from what the local state keeps. | A nontrivial resource-constrained frontier or a reproducible way to improve it in a recurrent interface could contribute. Compare with SQS, BACK, RAC, HQMM, LOSS and CTRL. Coherence relevance is testable. A universal information–disturbance or novelty claim is premature. | Start with one small module, finite preparations, fixed continuations and analytic or convex characterization. Then, if warranted, use a bounded causal write stage. Compare matched effects, reset, dephasing, optimized finite-state stochastic transducers and a stronger classical reference with disclosed memory. | Known joint-measurement or RAC reduction, public shortcut, a flat frontier, delayed incompetence, poor probability readout, or a learned benefit matched by ordinary spike-task training. A positive classical match would remove the coherence-dependent claim while leaving a possible general result. |
| 2 | Can training reliably put task signal in high-reliability directions of sampled populations under fixed bits and event rates? Addresses the SQSN observation more directly. | Likely general to stochastic spiking. A robust task-aligned condition predictive beyond simple sampled risk and REC would be needed. | Tiny exact laws and fixed-history replays can expose mechanisms. Compare VDIB, ordinary spike log loss, square-loss noise-aware fits and adaptive stochastic populations. Extend to closed-loop only after validating attribution. | Accuracy mediated by mean or rate changes, unreliable estimates, limited readout class, or gains fully explained by ordinary task training or existing eigentasks. |
| 3 | Can a measured-outcome or perturbation-based eligibility estimator train the constrained objective with competitive rollout cost? Useful for hardware if the target objective proves valuable. | Algorithmic contribution possible under a proven access and variance claim. Classical score traces, SQS perturbations and quantum-feedback policy gradients are direct baselines. | Tiny exact oracle gives bias and variance checks. Compare full trajectory scores, reward-to-go, truncated tangents, finite perturbations and a classical three-factor analogue. Device feasibility comes later. | Estimator requires privileged conditional states, replay or extra copies, has poor signal-to-noise at modest horizons, or gives no benefit at matched sampling cost. |

## Phase 01 disposition

| Question | Finding | Gate implication |
| --- | --- | --- |
| Does stronger late readout improve the joint-write frontier? | Yes. At the optimum the qubit boundary is the segment between perfect early access and the known late-only two-bit quantum RAC. The one-bit classical line is lower on the declared interval. | An exact dimension-limited comparison. A two-bit classical construction dominates it. |
| Can a trainable post-outcome update add a frontier gain? | No for this model. The bound covers all outcome-conditioned channels at fixed effects. Frozen writes can show changes due to readout alignment. | Close this direction within the tested interface. The conditional-score proof may be technically distinct, but priority is unverified. |
| Can a learning rule approach the frontier with realistic one-shot access? | Unresolved and distinct from both frontier questions. | A separately motivated benchmark and learning-access model would be needed. |
| Which alternatives remain? | A causal streaming write or a population-coding hypothesis changes the scientific question. | Preserve them as options at the human gate. A new question must explain how it escapes the present proof and the relevant prior art. Stage-specific eligibility work remains contingent. |

[Calibrated proofs and limits](THEORETICAL_RESULTS.md) · [Phase 01 gate](reports/PHASE_01_REPORT.md)

## Phase 02 disposition

| Driven question | Certified finding | Remaining gap |
| --- | --- | --- |
| Can the shared late read absorb the physical fixed-effect update? | No at the calibrated witness, even granting arbitrary public-context terminal effects and early pulse optimization at matched early bias. The old drive indexes the polar factor. | Other drive families and full causal process equivalence remain open. Input-output equivalence methods and instrument postprocessing are established. |
| Is this an operational score effect? | Yes. The lag-one witness exceeds a certified upper bound for the optimized centered-drive Lüders reference. | One operating point is certified. The full driven score frontier is unresolved. |
| Does the separation require coherence or more classical state? | The physical law is exactly reproduced by a boundary-dephased one-bit kernel. A separate optimal one-bit cell recovers the past input perfectly. | The finding supplies a classical mechanistic control and establishes no quantum-specific learning target. |
| Does it justify an algorithm? | It provides an attribution benchmark and an example of temporally distributed accessibility. | Learning headroom against simple calibrated writes and strong classical tasks, sample cost, and an appropriate causal objective remain separate requirements. |

[Driven proofs](DRIVEN_INSTRUMENT_THEORY.md) · [Phase 02 gate](reports/PHASE_02_REPORT.md)

## Phase 03 disposition

| Question | Result | Gap assessment |
| --- | --- | --- |
| Does a second private input create a real allocation problem? | Yes. Either raw input retained alone gives $25/32$. The optimal prefix-conditioned Boolean write gives $57/64$. | The task is a small causal functional random-access instance with an exact reference, rather than a new general coding problem. |
| Can the qubit expand the accuracy frontier? | No within the calibrated logical interface. An exact two-query qubit bound meets the diagonal classical construction. | A pulse-only SQSN attainment or a quantum logarithmic-loss result is unverified. Neither is required for the accuracy decision. |
| Does an information objective add new optimization? | A fixed-prefix utility gain is ordinary task-risk minimization. For Bayes log loss it is the conditional information identity. | There is no distinct gradient arising from the objective alone. |
| Does public reward subtraction improve credit assignment? | It is a valid control variate in the factored benchmark and lowers initial variance versus raw scores. Standard action marginalization lowers variance further. | The matched finite check supports no learning-efficiency ranking or novel update. General recurrent hardware access remains unestablished. |

[Phase 03 learning theory](LEARNING_THEORY.md) · [Decision package](reports/PHASE_03_REPORT.md)

## Phase 04 disposition

| Question | Exploratory finding | Remaining gap |
| --- | --- | --- |
| Can known training improve the recurrent sampled channel? | Exact coherent reward improves held-out spikes to 58.32% and 54.11% at delays two and three. Trained classical stochastic receivers reach 84.48% and 80.82% under exact marginal likelihood and exact reward respectively. | Finite exact-gradient starts provide attained examples. Global capacity and generalization across graphs are open. |
| Does the tested shot-only method lack usable credit? | Coherent SPSA remains near chance at 64 terminal trials per update. Exact decomposition at initialization attributes over 99.8% of its variance to sampled rollouts. | One unretuned global perturbation schedule. A conventional variance remedy or compatible published local rule could resolve the gap. |
| Does stronger access solve the problem? | Model-based terminal averaging lowers variance and improves sampled accuracy. At longer delay it trails exact reward by 1.88 points in population mean. | The methods use distinct computational access. No evidence yet that the gap persists across stronger established estimators or independently controlled delays. |
| Does this establish a new learning mechanism? | None was designed or validated. Coherent, dephased and classical controls are all part of the diagnosis. | Promote no algorithm until a specific access-matched limitation survives the strongest established baselines. |

[Diagnosis](RECURRENT_LEARNING_DIAGNOSIS.md) · [Phase 04 decision](reports/PHASE_04_REPORT.md)

## Phase 04B disposition

| Question | Result | Remaining gap |
| --- | --- | --- |
| Can established measured estimators recover the exact-gradient gain at the chosen budget? | Coherent occurrence shift is unbiased for the recurrent task. It and both SPSA settings remain weak at 10,240 episodes. Privileged suffix averaging reduces variance while leaving a longer-delay performance gap. | Other access-matched methods and budgets remain open. The complete published local SQS method was not tested on a compatible task. |
| Does longer exact optimization remove the classical separation? | Longer runs, an alternate objective and controlled BFGS restarts leave a large gap. | Achieved optima are lower bounds on capacity. |
| Can optimization alone close the gap in this interface? | The native terminal effect gives a certified 73.10% ceiling, below attained classical performance. Free heads show strictly better use of fixed carriers. | A cue-conditioned terminal measurement may recover useful signal. Its logical and physical access must be specified and verified. |

[Phase 04B diagnosis](MEASUREMENT_CONSTRAINED_LEARNING.md) · [Scientific decision](reports/PHASE_04B_REPORT.md)

## Phase 05 disposition

| Question | Finding | Remaining gap |
| --- | --- | --- |
| Is the relaxed frozen-carrier score physically attainable? | Yes in the ideal gate model. The original pointer and programmed full basis with native-range partial SWAP reach 77.31% on the 64.24% witness, beyond the 73.10% native bound. Contextual projective or deterministic branches attain the relaxation. | Hardware timing and calibration costs were not tested. Terminal-only native retuning attains 64.34%, without a tight native supremum certificate. |
| Does the leading benefit require quantum memory readout? | The last-spike and cue rule attains 88.25% on the witness and equals Helstrom on all ten main delay-two coherent carriers. | The quantum gain over a terminal $Z$ read is at most 0.57 points at delay three and could depend on the prefix. Upstream coherence necessity is unresolved. |
| Are noncommuting contextual measurements necessary? | Every tested coherent carrier attains Helstrom with one fixed projective axis and classical keep, invert or ignore. | Both blocks would need to be strictly indefinite and noncollinear for a gap here. No tested carrier meets that criterion. |
| Is there a readout or learning contribution beyond existing methods? | The SQSN-specific comparison isolates the cue-processing restriction. Bayes routing, basis programming and conditional binary discrimination already supply the operative mechanisms. | Close this readout problem. Reopening learning would require a separately justified residual bottleneck under matched controls. |

[Phase 05 theory](ADAPTIVE_READOUT_THEORY.md) · [Scientific decision](reports/PHASE_05_REPORT.md)

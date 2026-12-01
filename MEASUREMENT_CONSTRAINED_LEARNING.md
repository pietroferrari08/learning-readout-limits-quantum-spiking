# Phase 04B — Measurement-constrained recurrent learning

## Questions and scope

Phase 04 identified a weak sampled training signal under its tested budget. Phase 04B keeps the two-cell reciprocal benchmark, source schedule, native gates, logical memory budget, labelled terminal spike and held-out evaluator. The sender's sign $A$ is encoded as two complementary inputs. The receiver gets the independent cue $Q$ only in the final bin. Its sole scored bit should equal $\mathbf1\{A=Q\}$. The lengths 4 and 5 correspond to two and three steps from the last sender input to the decision. The receiver can use its private state and the last incoming bit. The external scorer has the final spike. The forward-link cut is exactly chance. [Phase 04 contract](RECURRENT_LEARNING_DIAGNOSIS.md)

The Phase 04 archives remain unchanged. The new measured-equivalent comparisons use six starts, seeds 0–5, both delays, and coherent plus classical families. The exact optimizer investigation also retains the dephased pulse control. The controlled classical cell is the Phase 04 input-gated stochastic GLM. Its readout family is more flexible than the native quantum gate in this task. The logical resource match does not equate gate costs, parameter effects or device overhead.

## Existing estimators and what they observe

| Estimator | Training signal | Access and limitations |
| --- | --- | --- |
| Narrow SPSA | One Rademacher direction, two reward evaluations per input pair, displacement .18. | Needs final measured reward, ability to set all parameters and reset. Four equally represented input cases remove additional source-count variance. This reruns the narrow configuration with the new stratification. |
| Wide averaged SPSA | Average four independent Rademacher directions with displacement .54, fewer shots per direction at the same total budget. | Same measured signal and parameter access. This tests one fixed stronger configuration. The two design changes are bundled, so the training difference cannot identify their separate effects. |
| Occurrence-wise parameter shift | Sample one gate occurrence per paired evaluation. Shift that occurrence only, retaining later feedback. Apply the ordinary parameter-shift factor and chain rule for the selected pulse. | Needs labelled terminal spikes, observed local drive history, and individually addressable pulses at both shift angles. It uses no state or counterfactual probabilities. The excursions may fall outside the native training interval. Real hardware must support those excursions and the dynamic shift. |
| One- or two-bin Rao–Blackwell score | Sample the prefix under the current policy. Average remaining measured actions in the model, and differentiate the prefix likelihood and suffix reward. | Needs measured prefix histories, exact conditional branch states and model derivatives plus counterfactual suffix branches. Comparable shot budget, additional privileged computation. |
| Exact reward and exact terminal marginal likelihood | Enumerate the whole recurrent distribution and differentiate it. | Privileged controls for the operational objective and objective choice. Exponential history costs preclude equating them with measured trainers. |

The pilot uses no new credit rule. Likelihood ratios accumulate along the actual trajectory, with a delayed reward as the global signal. E-prop and stochastic graph credit-assignment methods motivate separating eligibility access, baselines and counterfactual evaluation. They supply no general formula for obtaining a conditional-state score from a single physical spike history. The originating SQS paper combines local zeroth-order estimates and output-sequence likelihood under a distinct graph of supervised outputs. Its complete local learning rule remains outside this comparison. [SQS local learning](https://arxiv.org/html/2506.21324v3) · [SPSA implementation](https://www.jhuapl.edu/spsa/PDF-SPSA/Spall_Implementation_of_the_Simultaneous.PDF) · [Expected policy gradients](https://www.jmlr.org/papers/v21/18-012.html) · [Stochastic graph credit assignment](https://proceedings.mlr.press/v89/weber19a.html) · [E-prop](https://doi.org/10.1038/s41467-020-17236-y)

### Applicability of the shift and the model score

Condition on all observations through the bin before the selected gate. The prefix distribution is unchanged by shifting that occurrence. For each fixed prefix the final expected reward is a linear functional of the state immediately after the gate: sum every subsequent outcome-conditioned branch, with its original controller, against its terminal reward. Consequently the single-occurrence Fourier identity applies even though later controls use the new measured histories. Shifting the tied parameter at every bin as if it were one occurrence would not give this estimator.

For the pointer $R_x(\varphi)$ and memory $R_y(\beta)$ use shifts $\pm\pi/2$ and coefficient $1/2$. The partial SWAP $\exp(-i\gamma\,\mathrm{SWAP})$ has generator spectrum $\{-1,+1\}$, so use $\pm\pi/4$ and coefficient 1. The chain slope of $\varphi(h)$ with respect to the parameter vector depends on local input and previous incoming spike. Evaluate it separately on each shifted trial's observed prefix. Both prefixes have the same unshifted distribution, so using the constant reward baseline $1/2$ in the two signed estimates cancels in expectation. For $L=3(2T-1)$ gate slots, uniform selection and multiplication by $L$ recover the sum of individual occurrences. The classical GLM does not use this quantum gate rule. The code checks the shift mean against the exact recurrent gradient in the coherent and dephased models. [Parameter-shift rules](https://arxiv.org/abs/1811.11184) · [Frequency and shared occurrences](https://quantum-journal.org/papers/q-2022-03-30-677/)

For a recorded prefix $H$, let $w_\theta(H)$ be its likelihood and $a_\theta(H)$ the exact conditional probability of a correct final decision. The conditional reward score used by both models is
$$
(a_\theta(H)-1/2)\nabla_\theta\log w_\theta(H)+\nabla_\theta a_\theta(H).
$$
The two-bin variant integrates the joint preterminal actions and final action. It is a conditional expectation of the terminal-only estimator under the same model and reduces its covariance. It evaluates four terminal prefixes per measured episode instead of one. It does not require physical replay or state measurement in this simulation. An actual model mismatch could add bias. These identities hold conditional on each exogenous input case, so the stratified sample remains unbiased.

## Matched resource accounting and estimator moments

All measured-equivalent arms consume 64 complete episodes per update for 160 Adam updates, with identical .05 learning rate and moments. The source is stratified over the four $(A,Q)$ cases. The paired methods allocate eight pairs per source case. The model-score methods allocate 16 independent episodes per case. For the model arms the suffix measurements are still charged, even when withheld from gradient use. The constant baseline needs zero extra trials. SPSA and occurrence-shift estimates use all plus/minus trials within the 64. Training consumes 10,240 episode executions per arm, equivalent to 71,680 or 92,160 measured output bits at lengths 4 or 5. There were no physical hardware runs.

| Method | Setting evaluations per update | Training model suffix leaves per update |
| --- | ---: | ---: |
| Narrow SPSA | 2 | 0 |
| Wide SPSA | 8 | 0 |
| Occurrence shift | 64 scheduled shift settings, including repeats | 0 |
| One-bin score | 1 base setting | 64 |
| Two-bin score | 1 base setting | 256 |

For measured estimators the simulator internally uses branch probabilities to generate Born samples. Only observed spike and control records are returned to those estimators. The setting count is a controller workload proxy and not a measured pulse-program load count. The classical model's hidden draw or marginalization is a separate computational cost. Evaluation retains the original 768-episode probability-probe fit and independent 3,072-trajectory held-out score for each final arm. The latter uses one committed spike, with reused per-seed evaluation tapes across arms. The former is a privileged diagnostic. Neither stream feeds training. Exact expectation checkpoints every 2,560 measured episodes have zero measurement charge and use the full known law. They are computational diagnostics. The separate exact optimizer experiments enumerate $4\cdot4^{T-1}$ terminal prefixes per objective-gradient evaluation. Each epoch and line-search evaluation is recorded, without a conversion to hardware shots.

Moment calculations hold all estimators at the same parameters: initialization and after 80 and 160 updates of the exact-reward path for each seed. They are not estimates at the separate sampled trainers' final parameters. Exact finite enumeration yields gradient mean, absolute and relative bias, trace variance, SNR $\|\mathbb E\hat g\|/\sqrt{\operatorname{tr}\operatorname{Var}(\hat g)}$, and cosine of the estimator mean with the exact task gradient. For a direction metric sensitive to variance, use
$$
\frac{\mathbb E[\hat g\cdot g]}{\|g\|\sqrt{\mathbb E\|\hat g\|^2}}
=\cos(\mathbb E\hat g,g)\;\frac{\mathrm{SNR}}{\sqrt{1+\mathrm{SNR}^2}} .
$$
This is an RMS-normalized directional moment, not the mean of sample cosines. For SPSA we sum over antipodal sign patterns. The law of total variance partitions shot variance given a direction and variation of the finite-difference conditional means across directions. For occurrence shift, conditional shot moments follow from $(R-1/2)^2=1/4$, independent paired measurements given input and slot, and the exact prefix probabilities. The other component is slot allocation variance. Input proportions are fixed in these batch calculations. Score variances are over sampled prefixes with fixed model and source strata. Across-seed summaries retain separate runs rather than pooling all gradients into one common vector.

## Exact optimization, time and the terminal readout

Compare the inherited 160-step exact-reward Adam path with 640 steps from the same start, an exact 640-step marginal-likelihood path, BFGS on reward from the same start, and one fixed BFGS restart per seed. BFGS uses Armijo line search, at most 120 iterations and 640 evaluations, with no held-out-based optimizer choice. The restart seed offset preserves the unit-angle sign pattern. These diagnostic passes separate some local optimization and objective effects but offer no global parameter-search certificate.

For fixed parameters, differentiate the gates at one bin at a time while propagating that tangent through later fixed gates along each history. The sum of the bin contribution vectors must equal the exact tied gradient. Their norms do not generally add, and later-bin norms can be large at a small total gradient. Initialization comparisons keep a common parameter vector across lengths. Endpoints across lengths are independently trained.

### A uniform bound from the native terminal effect

The wider classical advantage cannot be removed solely by a stronger optimizer while keeping this terminal interface. Let \(c=\cos^2\gamma\), \(\lambda=\cos\gamma\sin\gamma\), and use memory-frame observables $X',Z'$ after the fixed $\beta$ rotation. The final effect is
$$
E_+(h)=\tfrac12[(1-c\cos\varphi(h)) I+\lambda\sin\varphi(h) X'-(1-c)Z'].
$$
The preterminal memory and last sender bit are independent of the fresh $Q$ conditional on $A$. At a fixed incoming bit, the native cue affects only $h=b+gQ+ws$. If $g\ge0$, its two angles satisfy $0\le u\le v\le\pi$, in order from $Q=-$ to $Q=+$. The eigenvalues of $E_+(h_+)-E_+(h_-)$ are
$$
\tfrac12[F_\pm(u)-F_\pm(v)],\qquad
F_\pm(\phi)=c\cos\phi\pm\lambda\sin\phi .
$$
Put $r=\sqrt{c^2+\lambda^2}=\cos\gamma$. On $[0,\pi]$, either function can drop by at most $c+r$ in forward order and increase by at most $r-c$. For $F_+$ the increasing segment runs from $c$ to $r$ before the maximum. For $F_-$ the increasing segment runs from $-r$ to $-c$ after the minimum. The decreases are bounded by the full range. Thus the eigenvalues for every incoming bit are in $[(c-r)/2,(c+r)/2]$. For $g<0$ the interval is reflected for all bits. Any state expectation and any history mixture stays in that common interval of width $r$.

Denote the cue-induced probability difference conditional on $A=a$ by $d_a$. The terminal match accuracy is $1/2+(d_+-d_-)/4$. For **any** upstream memory preparation and spike routing independent of the unrevealed cue,
$$
P_{\rm native}\le\tfrac12+\tfrac14 r
\le \tfrac12+\tfrac14\cos(\pi/8)=0.7309698831\ldots .
$$
This is a certified upper bound for the native effect and affine cue drive with one fixed cue-gain sign across histories. It is not claimed tight. It also bounds boundary-dephased execution. It does not apply to a decoder given $Q$ externally, a cue-dependent memory rotation or an unrestricted controlled terminal instrument. It is distinct from every exact-reward optimizer result in this study.

### Free-head diagnosis at fixed carriers

A stronger head need not recover information absent from the carrier. To locate that limit, freeze the trained preterminal circuit. Let $\rho_{a,s}$ be its receiver memory averaged over histories starting with $A=a$, weighted by the probability of the last incoming bit $s$. An arbitrary binary effect for each $(Q,s)$ can implement Helstrom discrimination of $A$, relabelled by $Q$, and emit that decision. The exact optimal free-head score at the frozen carrier is
$$
P_{\rm free}=\tfrac12+\tfrac14\sum_s\|\rho_{+,s}-\rho_{-,s}\|_1 .
$$
Use the same expression with diagonal states for classical populations. This head spends the same output bit and is a relaxation of available controls. It is not evidence of implementability at equal physical cost. The gap $P_{\rm free}-P_{\rm native}$ certifies unused decision information at that carrier. It does not bound what a differently trained upstream network could retain.

## Reproduction and evidence

Use C++17 and Python's standard library, from the repository root:

~~~sh
c++ -O3 -std=c++17 -Wall -Wextra -pedantic scripts/recurrent_phase04b.cpp -o /tmp/iaqsnn-phase04b
/tmp/iaqsnn-phase04b check
/tmp/iaqsnn-phase04b train > evidence/phase04b_train.jsonl
/tmp/iaqsnn-phase04b moments > evidence/phase04b_moments.jsonl
/tmp/iaqsnn-phase04b arch > evidence/phase04b_arch.jsonl
/tmp/iaqsnn-phase04b temporal > evidence/phase04b_temporal.jsonl
python3 scripts/summarize_phase04b.py
~~~

The four archives contain 108 training rows, 324 common-checkpoint moment rows, 180 exact-optimizer rows and 48 temporal rows. Architecture codes 0–4 are reward Adam 160, reward Adam 640, marginal likelihood Adam 640, reward BFGS, and reward BFGS from the fixed alternate start. Family codes carry over from Phase 04. The archived settings and times are reproducible in structure with Apple clang 21; timings depend on hardware and parallel activity. Summed recorded times in this run were about 1.8 seconds for the sampled training loops, 20 seconds for the exact moment diagnostics and 7.9 seconds for the exact optimizer loops, excluding separately uninstrumented output evaluations and temporal checks. The [decision report](reports/PHASE_04B_REPORT.md) states which conclusions are exact and which are exploratory.

# Phase 04 — Recurrent SQSN learning bottleneck diagnosis

## 1. Empirical motivation and direct precedents

The published SQSN study used frozen recurrent instruments and trained decoders. Its fixed-history intervention widened the probability-minus-spike accuracy gap by 4.66 percentage points while both accuracies increased. The widening also appeared in dephased and adaptive classical stochastic comparators. That result motivates training on actual spikes. It does not establish a learning bottleneck. Phase 04 preserves the published instrument and switches to a bounded recurrent training probe. [SQSN v1.0.1 scientific report](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/blob/v1.0.1/SCIENTIFIC_REPORT.md)

| Existing method | Applicability and access | Role here |
| --- | --- | --- |
| Chen, Rajendran and Simeone, SQS likelihood and local zeroth-order learning | Their likelihood marginalizes hidden spike histories. Their tractable bound uses supervised output sequences, sampled global feedback and local estimates using SPSA or circuit shifts. Output neurons have no outgoing edges in their factorization. Our receiver participates in recurrence before its terminal decision, and only the final spike is labelled. | Direct precedent for terminal likelihood and a measured perturbation baseline. Applying their local supervised rule verbatim would change the output graph or impose intermediate targets. This phase does not compare their complete rule. |
| Exact marginal likelihood and expected sampled reward | Summing short recurrent histories gives the terminal Bernoulli law. Forward differentiation captures same-branch state derivatives and dependence on all earlier sampled transitions. This needs the model and has exponential history cost. | Strong reference with both marginal log likelihood and the operational expected correctness objective. |
| REINFORCE, eligibility scores and expected policy gradients | Each unit's observed path score is local in its input and output history with a known differentiable instrument. A delayed labelled reward is broadcast. Removing a baseline and integrating a binary final action are established variance reductions. The exact state and observable score needed here are simulator information. | Train the centered terminal-marginalized score. Compare raw, centered and terminal-marginalized variances at the same parameters. |
| E-prop and stochastic local credits | Eligibility traces can keep temporal derivatives local, but e-prop's usual voltage dynamics, spike derivatives and feedback approximations do not directly give a score for a conditional quantum branch. An eligibility implementation of the known local score is meaningful here. | Use the exact score trace where possible. Learning a critic or testing a hardware eligibility approximation is outside this pilot. |
| Simultaneous perturbation | Two perturbed settings can be scored with terminal spikes and labels. A pulse controller needs parameter access, fresh resets and repeated episodes, with independent measurement noise. | One global two-sided SPSA direction per update, applied to the same operational task. It is a simple shot-only comparator with a fixed step and perturbation, rather than the local SQS training scheme. |

The methods are established. Their model and label assumptions matter more than their names in this comparison. In particular, a shift of a gate occurrence need not yield the exact score of a shared parameter across many conditional recurrent uses with a single measured trajectory. [SQS paper, §§IV-A–F](https://arxiv.org/html/2506.21324v3) · [REINFORCE](https://doi.org/10.1007/BF00992696) · [Expected policy gradients](https://www.jmlr.org/papers/v21/18-012.html) · [E-prop](https://doi.org/10.1038/s41467-020-17236-y) · [Stochastic graph credit assignment](https://proceedings.mlr.press/v89/weber19a.html) · [Spall's SPSA](https://www.jhuapl.edu/spsa/pdf-spsa/spall_tac92.pdf) · [Parameter shifts](https://arxiv.org/abs/1811.11184)

## 2. Task and controls

Two one-memory cells communicate in both directions with a one-bin delay. Independent fair signs $A,Q$ determine the episode. The sender receives $A,-A$ in bins 0 and 1 and zero otherwise. The receiver has no external input before bin $T-1$, when it sees $Q$. The sole scored bit $V$ is the receiver spike in that final bin and the target is $Y=\mathbf 1\{A=Q\}$. The four causal inputs are uniform. $T=4,5$ give two and three bin steps from the last sender input to the decision. Both signs individually are independent of the label. Each sender order has the same signed sum, absolute sum and token counts. The decoder receives only $V$ with a fixed interpretation. It sees neither the inputs nor internal histories. A stored order bit and a late comparison can solve the task in principle. The complementary tokens intentionally represent a single delayed sign rather than two independent past operands.

The forward-edge cut analytically forces chance: the receiver then depends only on its cue and private randomness. Its recurrent partner has no other route to send $A$. For the two-way-topology check, separately cut the receiver-to-sender edge after training and re-evaluate all histories. These are closed-loop interventions with frozen weights. They do not train a best one-way receiver. Learning on this benchmark is informative only if the architecture has a within-family training gain and an independently competitive classical control can solve the task above chance.

### Matched families

- **Coherent SQSN.** Start each local qubit at $|0\rangle$. Use the published prepared-pointer rotation, memory $R_y(\beta)$, partial SWAP and sampled pointer bit. Pass the normalized conditional state into the next bin. Only spikes traverse the links.
- **Boundary-dephased SQSN.** Use the same gates, parameter bounds and input topology. Carry the two basis populations under $T_s[j,k]=|K_s[j,k]|^2$, the exact population realization of dephasing after each committed measurement. Feedback continues from the resulting actual spikes.
- **Stochastic classical control.** Keep a persistent binary hidden state per unit. For sign $m$ of the old state use independent conditional Bernoulli draws for new memory and emission with logits $2h+\mu m$ and $2h+\nu m(1+2x)$, respectively. The input-gated emission makes this a strong multiplicative comparator for a late match decision. It has the same five parameters per unit and the same visible bits. This is a deliberately competitive stochastic GLM, outside the published quantum pulse family and outside its original additive adaptive-stochastic comparator.
- **Untrained controls.** Score the same initialized parameters before any update, separately paired by family, seed and delay.

Drive $h=b+gx+ws_{\mathrm{neighbor},t-1}$ uses the actual previous raw bit. Both previous bits start at zero. Bound $|b|<1$, $|g|<1.8$, $|w|<1.5$ via smooth tanh coordinates. For C and D, fix the sign of $\beta$ from the shared seed, and bound its magnitude and $\gamma$ to $[\pi/8,3\pi/8]$ as in the source gate. The two persistent-state control coefficients of the GLM are bounded in magnitude by four. Parameters are constant over bins. The sender is not read in the terminal bin because that result cannot affect $V$. Each architecture allocates two width-one spike links and measures $2(T-1)+1$ outcome ports per episode. Of the $2(T-1)$ nominal link slots only the forward link is relevant at the last transition. The mean firing fraction counts all measured output ports. It does not measure device traffic or energy. Matching the dimension of a persistent register, the directed bits and parameter counts does not match gate, reset, control or computation cost. The strong classical emission uses two logical draws per cell-bin if memory and emission are both needed.

## 3. Matched pilot and reference calculations

Start with seed 0, all three families and both lengths, 80 exact-reward updates. The gate check evaluates the earlier published-cell witness and its exact dephased reproduction. Centered differences check both exact gradients. At $T=4$, the feasibility run reaches 58.53% coherent, 54.92% dephased and 64.59% classical expected spike accuracy. At $T=5$ it reaches 54.90%, 52.94% and 82.38%, respectively. These results and the forward-cut result justified the single exploratory comparison. No extra length or hyperparameter grid was used. [Feasibility evidence](evidence/phase04_feasibility.jsonl)

Use seeds 0, 1 and 2 in the exploratory comparison, with paired initial values within each family and four trainers per $T$. All trainers take 160 Adam updates with learning rate .05, standard moments (.9, .999), and no stopping based on the outcome.

| Trainer | Objective and step budget |
| --- | --- |
| Exact reward | Exact gradient of $\mathbb E[\mathbf1\{V=Y\}]$, averaging the four source cases and all preterminal spike histories. |
| Exact marginal likelihood | Exact gradient of $\mathbb E_{A,Q}[\log \Pr(V=Y\mid A,Q)]$. This differs from the accuracy objective. Both operate on the marginal sampled-output channel. |
| Model-score REINFORCE | 64 episodes per update. Use the centered eligibility score and integrate the terminal binary choice. Intermediate spikes are sampled and fed back without relaxation. |
| Sampled SPSA | 32 matched input cases at each of two perturbed settings per update, with independent measurement noise across signs of the perturbation. Use one direction and perturbation magnitude .18 in the unconstrained coordinates. Only final correctness feeds the update. |

Each exact gradient visits $4\cdot4^{T-1}$ terminal history prefixes at each update. Branch enumeration shares intermediate prefix work. The sampled trainers use 10,240 training rollouts per run. In SPSA this is 5,120 independent input draws reused once at each perturbation sign. Model-score training draws 10,240 separate inputs. Four possible cases cover the input law, but label exposure and shot counts are separate budgets. Exact enumeration is a model-computation budget, with no fictitious conversion to rollouts or hardware cost. Model-score training uses extra state and derivative access even at the same number of sampled paths as SPSA. All schedules and seeds are fixed within the pilot. One diagnostic correction separated source and measurement random streams before archiving. The stored runs use separate training streams and one fresh diagnostic stream. The held-out trials draw independent noise on the same four supported inputs. They do not test input generalization.

At each checkpoint record exact expected success for the trained policy. Held-out scoring uses 3,072 sampled trajectories per seed and arm. Exact conditional terminal $p$ is used only for a privileged one-dimensional threshold diagnostic. Fit threshold and polarity on a separate 768 trajectories with labelled $Y$ for every pre- or post-training evaluation, then score on the same held-out paths as the binary decision. The exact receiver-memory diagnostic averages states over observed histories immediately before the terminal query and reports optimal binary discrimination of $A$ from that state alone. Use qubit trace distance or classical total variation. It measures a private-state property, distinct from the useful signal in messages and from one-shot decoder accuracy.

For a preterminal history $h$, define $w_\theta(h)$ as its mass and $a_\theta(h)$ as conditional terminal correctness. Product local unnormalized branch masses give $w_\theta$ even under reciprocal feedback, because the history fixes each incoming bit. The centered terminal-marginalized score is
$$
(a_\theta(h)-1/2)\nabla\log w_\theta(h)+\nabla a_\theta(h).
$$
It is the conditional expectation of the centered score of the complete sequence. Local branch scores can be accumulated as temporal eligibilities with a global terminal loss. The model must still provide their likelihood derivative. Exact enumeration verifies that all three diagnostic score means equal the true gradient and measures trace covariance. Per-episode SNR is $\|\mathbb E g\|/\sqrt{\operatorname{tr}\operatorname{Var}(g)}$. Independent batches multiply it by $\sqrt{64}$.

For the coherent SPSA initialization, enumerate the 512 antipodal direction pairs and use exact output means at both perturbed settings. With $n=32$, direction $\Delta$, and $D=R_+-R_-$ from a shared input and independent measurement noise, conditional shot variance contributes
$$
\operatorname{tr}\operatorname{Var}(\hat g\mid\Delta)
=\frac{10}{4(0.18)^2n}\operatorname{Var}(D\mid\Delta).
$$
Compute the latter from conditional Bernoulli variances and variation of the pair-mean difference over the four inputs. The law of total variance gives the direction-only residual plus this rollout term. This isolates the sampled component without training another policy or assuming an unbiased finite perturbation.

## 4. Interpretation and limits

The benchmark distinguishes achievable improvement from weak learning at a specified budget. Exact reward optimization produces a constructive lower bound on what the chosen parametrization can learn. Neither exact gradients nor a finite set of starts certify global representational capacity. Comparison with the more flexible classical interaction also cannot isolate a quantum-specific fault. Short and long delays use independently trained policies. Comparing their gradients after training conflates delay with learned parameter location. This is an exploratory diagnosis of one graph and one source under one small optimizer schedule.

The observed problem is a low-SNR operational training signal. It is most pronounced for the tested shot-only perturbations and persists at the longer delay even with a model-based variance reduction. Waiting for a new rule would skip the available alternatives. First establish whether conventional remedies, particularly more informative local reward or the published local training rule under a compatible graph and label contract, close the gap at a declared cost. No result here establishes a novelty claim against those methods. The [decision report](reports/PHASE_04_REPORT.md) states its narrower next question.

## Reproduce

From the repository root, with a C++17 compiler:

~~~sh
c++ -O3 -std=c++17 -Wall -Wextra -pedantic scripts/recurrent_phase04.cpp -o /tmp/iaqsnn-phase04
/tmp/iaqsnn-phase04 check
/tmp/iaqsnn-phase04 feasibility
/tmp/iaqsnn-phase04 explore
/tmp/iaqsnn-phase04 perturbation
~~~

Family codes 0, 1, 2 denote coherent, dephased and classical. Method codes 0, 1, 2, 3 denote exact reward, marginal likelihood, model score and sampled SPSA. Checkpoint indices represent updates 0, 40, 80, 120 and 160 in exploration. Variance traces are in order raw, centered, terminal-marginalized. The final unconstrained parameter vectors are archived. On Apple clang 21 with arm64, summed training-loop time was about 1.1 seconds, excluding setup and diagnostics. Timings are illustrative and recorded separately per row. [Exploratory archive](evidence/phase04_exploratory.jsonl) · [SPSA decomposition](evidence/phase04_perturbation.jsonl)

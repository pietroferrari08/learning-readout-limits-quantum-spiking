# Phase 03 — Learning with competing stochastic memory writes

This phase studies the three-bin task proposed by the [Phase 02R review](reports/PHASE_02R_MATHEMATICAL_REVIEW.md). The isolated update null remains closed. The new task adds a second private input before the final query, without relaxing the fixed sampled communication contract. The resulting comparison concerns a single stochastic spiking cell, with classical and quantum instruments as alternative implementations.

## 1. Causal task and resource contract

| Bin | Locally available before the write or read | Required output and retention |
| --- | --- | --- |
| 1 | Private fair bit $A$, fixed initial memory, bin role and public seed $R$ | Emit $S_1$ and retain one private bit or one qubit. |
| 2 | New private fair bit $B$, independent of $A$, retained state, $S_1$, bin role and $R$ | Emit $S_2$ and retain one bit or qubit. Raw $A$ is disconnected. |
| 3 | The retained state, public $C=(S_1,S_2)$, fresh fair query $J$ and $R$ | Emit one sampled bit $V$. The decoder can use $C,J,R,V$. No raw input is available. |

The target is $Y_0=A\land B$ or $Y_1=A\lor B$, according to $J=0$ or 1. The query is drawn independently after the second write. Each prefix bit must remain a noisy report of the corresponding private input. Conditional on $(A,B,R)$ the two reports are independent and each has correctness $p=9/16$. The report noise is independent of the public seed, which may coordinate encoders and decoders but cannot disclose the report errors. The prefix law is a hard constraint and both first deadlines matter. The decoder can report either early bit based on its committed report, achieving $p$ for that bit.

A clocked local classical cell uses an outcome-labelled stochastic transition $K_{t,\theta}(s,m'\mid m,u,c)$ with one persistent binary state. The qubit analog is an outcome-labelled completely positive instrument, with trace-preserving sum, one persistent qubit and disposable ancillas. Public bits can be routed back as listed in the table. There are no extra private histories, future labels, entangled assistants, hidden seeds surviving across cuts, repeated preparations or exact-probability channels. The two-bin published pulse family is a physically motivated subfamily if it can meet the prefix law. Its tied multi-bin calibration is not asserted here. The general quantum reference allows all one-qubit instruments satisfying the contract. It includes an exact diagonal implementation of the classical writes, with projective $Z$ readout. Equal logical dimension and bandwidth leave latency, resets, pulse access and computation as separate budgets.

One attainable prefix-preserving factorization samples each report from a fixed affine Bernoulli channel of that bin's input, then applies a conditional write. For example, $\mathcal I_{t,s}=p_t(s\mid u)\Phi_{t,s,u,c,\theta}$ for a conditional CPTP write. This can be implemented with a sampled pointer and a clocked write, and it also defines a classical factorization. The upper bounds allow any correlations of the private state with public outcomes consistent with the required prefix law. The labelled trainer can calculate $Y_J$ after the episode from the logged task, then send a reward or loss. It does not supply labels or a replay of $A$ as a receiver input.

## 2. Exact accuracy references

Condition on $C=c,R=r$. Since the prefix law is fixed, the posterior is a product over $A,B$, each matching its report with probability $p$. Only three answer pairs matter, $(0,0),(0,1),(1,1)$, for inputs $00$, $01/10$, $11$. Denote their conditional probabilities by $a,m,b$. Within the mixed class, averaging the private state or its distribution preserves all scored conditional probabilities. The four prefix values are uniform. Their weights are

| Prefix | $256a$ | $256m$ | $256b$ |
| --- | ---: | ---: | ---: |
| 00 | 81 | 126 | 49 |
| 11 | 49 | 126 | 81 |
| 01 or 10 | 63 | 130 | 63 |

A public-only decoder guesses 0 for AND and 1 for OR at all prefixes. Its mean accuracy is $3/4$. Copying either raw input yields $25/32$ with the optimal readout. For each query one raw value determines the answer with probability $1/2$ and otherwise the best estimate of the other bit uses its noisy report with accuracy $p$. The old-bit copy is causal by ignoring $B$ on the second write. The new-bit copy overwrites the first bit. Both fall strictly below the optimum.

### Classical one-bit optimum

For an upper bound grant the writer access to the full pair and the prefix at the storage cut. A deterministic final reconstruction has two codewords in the answer square. Even a stochastic encoder has positive Hamming error for every class left without an exact codeword. The lowest possible mean number of coordinate errors is at least $\min(a,m,b)$ per input, since at least one class is omitted. Two codewords achieve equality by merging the least likely class into an adjacent one. Here $m$ is largest. With a fair query the best conditional accuracy is $1-\min(a,b)/2$.

The upper bound is achievable causally. Store $A$ at bin 1. At bin 2 access it through memory and write OR when $S_1=0$, otherwise AND. If reports disagree, dropping either extreme has equal cost, so using $S_1$ alone suffices for the write. At bin 3 emit the stored bit. Use it for the matching query and use the public guess for the other. This yields
$$
P^*_{\rm bit}=1-\frac{49+63}{4\cdot256}=\frac{57}{64}=89.0625\%.
$$
The same accuracy applies per query by bit-flip and query symmetry. This is 14.0625 points above the public baseline. A fixed AND write reaches $7/8$, as does a fixed OR write. With two persistent classical bits the receiver may retain both labels and get unit accuracy. Thus the task tests a limited storage allocation, even though the optimal one-bit policy is explicit.

### General one-qubit optimum

At a fixed prefix let $\rho_a,\rho_m,\rho_b$ be the conditional qubit states for the three answer classes, with Bloch vectors $\boldsymbol r_i$. Grant arbitrary such states for the upper bound. For each query the bias of the optimal decision is the trace norm of the signed ensemble. Set $\boldsymbol u=b\boldsymbol r_b-a\boldsymbol r_a$, $\boldsymbol v=m\boldsymbol r_m$, and use $\|tI+\boldsymbol w\cdot\boldsymbol\sigma\|_1/2=\max(|t|,\|\boldsymbol w\|)$. The two bias terms are
$$
\max(1-2b,\|\boldsymbol u-\boldsymbol v\|),
\qquad
\max(1-2a,\|\boldsymbol u+\boldsymbol v\|).
$$
Both constants are nonnegative here. Their sum is the maximum over the four choices of terms. If one decision uses a constant, the other norm is at most $a+b+m=1$. If both decisions use measured signs, the norm sum is at most $2\sqrt{(a+b)^2+m^2}$ by the parallelogram identity and Cauchy–Schwarz. The bound is attainable for that choice by antipodal extremes and a perpendicular middle state. Both constants together have sum $2m$ and cannot beat the one-constant option. The latter is attainable by encoding one Boolean function in two orthogonal states and guessing the other publicly. The unrestricted optimum conditional accuracy is therefore
$$
P^*_{\rm qubit}(c)
=\tfrac12+\tfrac12\max\{1-\min(a,b),\sqrt{(a+b)^2+m^2}\}.
$$
The quantum term loses on every prefix. In units of $1/256$ the squares of the classical candidates are $207^2$ or $193^2$, and the quantum candidate square is $126^2+130^2=32776$. The diagonal causal policy attains the first term. Thus $P^*_{\rm qubit}=57/64$ even when all recurrent qubit instruments are allowed and the conditional code states are relaxed. If both queries require rank-one projective signed reads with the measured sign used for the decision, the best accuracy is about 85.36%. Calibration randomization cannot change the bound because it holds at each seed. The result gives a certified upper bound for pulse-only SQSN members that satisfy the contract, without proving their reachability or a quantum hardware optimum. Bisecting the conditional state geometry is standard binary quantum discrimination. The exact posterior calculation and causal attaining policy pertain to this benchmark. [Biased random access codes](https://arxiv.org/abs/2302.08494) · [Boolean-function random access](https://quantum-journal.org/papers/q-2021-03-07-402/)

## 3. Objective and information allocation

Use the expected loss of decisions on the committed samples. For accuracy, $\ell(Y,\hat Y)=\mathbf1\{Y\ne\hat Y\}$; minimizing this loss maximizes operational accuracy. Write $L_\theta$ for expected late loss, and $L_0$ for the optimal public-only loss. Because the prefix law is fixed, optimizing $L_0-L_\theta$ is exactly the same training objective as minimizing $L_\theta$. A class-dependent cost or unequal query weights would define another task. A useful guard for variable-prefix designs is to constrain both the public law or risk and absolute intact performance, so the increment cannot improve through a weaker public channel.

With logarithmic loss, the Bayes increment is
$$
H(Y_J\mid C,J,R)-H(Y_J\mid C,J,R,V)=I(Y_J;V\mid C,J,R).
$$
The first entropy is fixed by the public law, so maximizing the information increment is equivalent to minimizing Bayes logarithmic risk on the actual sampled channel. With a finite trained probabilistic decoder $q_\psi$ the expected log loss adds the expected KL error of its posterior to the conditional entropy. An auxiliary term estimating information about the raw $A$ or $B$ in the private state would privilege copying, while the tasks depend on a Boolean function chosen after the write. Information and 0–1 utility are distinct scores even when an optimum happens to coincide.

**Exact classical log-loss check.** For a fixed prefix, observing the stored bit gives a lower bound on every later log loss by data processing, and emitting the bit attains that bound. Given the three grouped classes and a known seed, conditional entropy is concave in the stochastic encoding, so a minimum is attained at a deterministic encoding. Write $F(u,v)=(u+v)h_2(u/(u+v))$. The possible nontrivial partitions have mean log losses $F(a,m)/2$ for AND, $F(b,m)/2$ for OR, and $F(a,b)$ for parity. In the parity partition the extremes remain ambiguous for *both* queries. The function $F$ is increasing in each argument. Parity is strictly worse at all prefixes, since $F(a,b)\ge2\min(a,b)>(m+\min(a,b))/2$. The same prefix-dependent attaining partition minimizes both losses, giving about 0.318 bits of late log loss, compared with about 0.489 bits for parity. This does not optimize quantum log loss and does not identify logarithmic and accuracy optima in other laws.

The memory dimension, prefix law and message count are hard constraints here. The expected number of prefix spikes is fixed. If terminal firing, reset, or control cost matters in another contract, append a term $\lambda(\mathbb E c(\tau)-B)$ or enforce a hard budget. The same score applies to sampled costs. Penalizing memory entropy alone would confuse physical dimension, write coding and task utility. No resource multiplier is needed to solve the fixed task.

## 4. Common gradient and its access requirements

For fixed exogenous source, let $G_t$ be the sum of costs downstream of draw $t$. In a fully observed classical trajectory use $e_t=\nabla_\theta\log K_{t,\theta}(S_t,M_t\mid M_{t-1},U_t,C_{<t})$. For quantum trajectories use the score of the actually observed binary instrument branch conditioned on the recorded inputs and past outcomes. For differentiable supports, the standard score identity is
$$
\nabla_\theta L
=\mathbb E\!\left[\nabla_\theta \ell_{\rm explicit}
                   +\sum_t e_t(G_t-b_t)\right].
$$
The explicit derivative covers a differentiable loss or decoder that shares parameters. A baseline evaluated before draw $t$ with no dependence on its action has zero expected score product. With delayed terminal feedback the untruncated eligibility is $\sum_t e_t$. Discounted traces, surrogate neuronal derivatives and truncated propagation require a different objective or a bias analysis. A broadcast labelled reward can multiply a local trace. A local gradient still needs a valid local score, and the reward may need global task information.

If the classical learner sees only emitted spikes, marginalize hidden transitions or estimate the corresponding posterior conditional score. The exact observed likelihood score is the conditional expectation of the complete-data score given observations, by differentiation under the sum. Taking it reduces variance for a reward measurable in the observations. For a quantum model form $\tilde\rho_t=\mathcal I_{\theta,s_t}(\rho_{t-1})$, $p_t=\operatorname{tr}\tilde\rho_t$, and $\rho_t=\tilde\rho_t/p_t$. The score is $\operatorname{tr}(\partial_\theta\tilde\rho_t)/p_t$, with
$$
\partial_\theta\tilde\rho_t=(\partial_\theta\mathcal I_{\theta,s_t})(\rho_{t-1})
 +\mathcal I_{\theta,s_t}(\partial_\theta\rho_{t-1}),
\quad
\partial_\theta\rho_t=(\partial_\theta\tilde\rho_t-\rho_t\,\partial_\theta p_t)/p_t .
$$
A known differentiable simulator can compute these terms. A hardware spike stream by itself supplies neither conditional states nor likelihood derivatives. If using perturbations, parameter shifts, replays, repeated resets or model estimators, account for their access and sample costs. No exact state or hidden Kraus outcome enters the decoder.

### Public baseline as a testable credit-assignment candidate

Subtract the public decoder's sampled reward on the same labelled episode. With a factored exogenous prefix and query, condition on $A,B,C,J,R$ first. The public reward is then a constant relative to the latent trajectory scores, so subtracting it leaves the expected gradient unchanged. It can remove reward variation when the private bit cannot affect a decision. For a coupled prefix whose law is only enforced globally, the full feasible trajectory score still has zero product in expectation with a public-only reward. That does not license dropping arbitrary per-bin terms or treating a future endogenous prefix outcome as a pre-action baseline. Even in the factored case variance reduction is not guaranteed relative to a fitted critic or expected gradient. With known counterfactual returns $r(0),r(1)$ for a binary write, averaging over that action gives the established expected score $p_\theta(1-p_\theta)[r(1)-r(0)]$ for a Bernoulli logit. It uses the same single labelled episode in this special case because the fixed terminal classifier supplies both predictions, without replaying the device.

These are ordinary likelihood-ratio, baseline and conditional-expectation identities. Stochastic spiking work already uses local traces and global learning signals, and directed variational bottleneck work already trains codes through sampled spikes. E-prop gives recurrent credit approximations under specific structural assumptions. Existing quantum spiking training uses hardware-oriented local perturbations, under a distinct access model. The contextual score comparison here applies those ideas to competing writes under a fixed observable law. Neither the information identity nor this control variate supplies a new update rule. [REINFORCE](https://doi.org/10.1007/BF00992696) · [Stochastic computation graphs](https://arxiv.org/abs/1506.05254) · [Critics and baselines](https://proceedings.mlr.press/v89/weber19a.html) · [Expected policy gradients](https://www.jmlr.org/papers/v21/18-012.html) · [Directed bottleneck SNNs](https://arxiv.org/abs/2106.01177) · [VOWEL](https://arxiv.org/abs/2004.09416) · [E-prop](https://doi.org/10.1038/s41467-020-17236-y) · [Local quantum spiking](https://arxiv.org/html/2506.21324v3)

## 5. Minimal matched learning check

Fix $M_1=A$ and the optimal readout's public branch. At bin 2 learn a Bernoulli logit for each of the eight contexts $(M_1,B,S_1)$. At bin 3 emit this stored bit as $V$. The fixed decoder uses $V$ for OR when $S_1=0$ and for AND when $S_1=1$. For the other query it uses the public guess. The architecture therefore includes the public allocation choice, while the logits must learn the eight truth-table entries. This tests a single delayed write, with no learned first-bin credit, no hardware likelihood access and no capacity search. The diagonal quantum implementation prepares $\operatorname{diag}(1-p_\theta,p_\theta)$ for the write and reads $Z$. Its conditional output law and gradients coincide with the classical bit, so duplicating stochastic runs would only repeat the same calculation. The general quantum optimum and the nonconstant-read reference are certified above.

For a write context $h=(M_1,B,S_1)$, let $y_h$ be the Boolean value the active query requires and $p_h$ the sigmoid of its logit $\theta_h$. Exactly half the queries are active. The inactive decoder contributes $25/64$ to the unconditional accuracy. Therefore
$$
\operatorname{Acc}(\theta)
=\frac{25}{64}+\frac12\sum_h P(h)P_\theta(V=y_h\mid h),\qquad
\partial_{\theta_h}\operatorname{Acc}
=\frac12 P(h)(2y_h-1)p_h(1-p_h).
$$
The direct expected task gradient already has the correct sign on every finite logit. This gives an analytic check on the estimator target and policy convergence direction.

[The script](scripts/verify_phase03.py) uses eight fixed seeds, 2,048 labelled episodes per run, one update per episode, learning rate 0.5 and matched random tapes, with 4,096 held-out sampled episodes per seed. It compares raw task-loss REINFORCE, the public reward baseline, and action-marginalized expected score using the same labels and fixed readout. The latter uses two inexpensive payoff evaluations per update. Its gradient variance drops through standard conditional expectation. No hyperparameter sweep, extra rollouts or exact-probability decoder appears. Exact checkpoint accuracy separately averages the sampled trajectory law, and gradient variance is the trace of the single-episode gradient covariance evaluated by enumeration. The held-out decoder receives actual sampled $V$. Memory retention measures whether $V$ equals the Boolean value assigned to the stored role. The [evidence](evidence/phase03.json) records the finite metrics and configuration.

The public baseline lowers initial gradient variance from 0.1582 to 0.0605. The expected score attains 0.0293 and also has the lowest terminal variance. Average final held-out accuracy is 88.18%, 88.25%, and 88.12%, respectively. All three learned policies come within one percentage point of the exact population oracle under the specified readout. Learning curves cross at the sampled budgets, and the small terminal differences support no learning-efficiency ranking. No independent validation of the Phase 03 proof or hardware access claim has occurred. The observed variance changes and solved small task supply a calibrated benchmark for existing methods.

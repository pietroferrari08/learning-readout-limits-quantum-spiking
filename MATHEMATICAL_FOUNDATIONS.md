# Mathematical foundations

General recurrent formulation with verified isolated-readout bounds and the driven two-bin comparison. Logs are base 2. All information quantities refer to a specified source, intervention, model and decoder interface.

## 1. One continuing trajectory

Let $X_{1:T}$ be an external input episode drawn from a fixed task law. A target $Y_t$ may be a past symbol or a function of past symbols. A later target $U=g(X_{\le t},J)$ can be specified by a query $J$ first made available after bin $t$. Let $C_t$ denote public side information available to the particular decoder, such as time and disclosed inputs or earlier spikes. Let $H_t$ be the full classical routing history up to, but excluding, the current spike. The input drive $u_{it}=f_{\theta,i}(X_t,H_t)$ is computable from authorized inputs and local incoming messages. If task inputs depend on earlier emitted spikes, specify their causal source kernel and keep it fixed across arms. The preliminary exact case uses exogenous inputs.

Module $i$ has a persistent local state $\rho_{it}$ conditioned on its actual past inputs and outcomes. Its binary instrument consists of completely positive maps $\mathcal I_{\theta,i,s}^{u}$ with trace-preserving sum. State and probability are always evaluated just before the bin's outcome:

$$
p_{it}=\operatorname{tr}\mathcal I_{\theta,i,1}^{u_{it}}(\rho_{it}),\qquad
S_{it}\sim\operatorname{Bernoulli}(p_{it}),\qquad
\rho_{i,t+1}=
\frac{\mathcal I_{\theta,i,S_{it}}^{u_{it}}(\rho_{it})}
{\operatorname{tr}\mathcal I_{\theta,i,S_{it}}^{u_{it}}(\rho_{it})}.
$$

Zero-probability branches require no conditional state. Assume product initialization, local instruments with no common unrecorded randomness, classical-only intermodule links and simultaneous bins with routing delayed by at least one bin. Given the full pre-bin context $F_t=(X_{\le t},H_t)$, the joint outcome kernel is the product of local Bernoulli kernels. $P_t$ denotes the vector of exact probabilities for the observed modules. A decoder sees the committed bits $S_t$ from those same modules; other modules may influence the public past. End-of-window mask changes can be evaluated on fixed histories. Recurrent parameter changes generally require regenerating the trajectory law.

A classical control replaces the conditional density matrix and CP maps by hidden states and a joint stochastic kernel $K_\theta(s,m'|m,u)$. A finite hidden-state control counts the underlying persistent states and any classifier-visible history or feedback. A real-valued simulator belief vector may represent the distribution over hidden states; if it is instead directly available as persistent online memory, count its precision and read/write access separately. Complete dephasing at fixed bin boundaries reduces the relevant quantum instrument to a nonnegative kernel in the chosen basis. Adaptive classical stochastic models with additional state are separate controls.

## 2. The observation channel and its limits

### Matched terminal comparison

If the observed bits have the same independent Bernoulli kernel given $P_t$ at every $F_t$, then $Y_t\to P_t\to S_t$ is a Markov chain conditional on pre-emission decoder context $C_t$ when $Y_t,C_t$ provide no extra information about the current random draw given $F_t$. In particular, use past-derived targets with matched side information. Then

$$
I(Y_t;P_t\mid C_t)-I(Y_t;S_t\mid C_t)=I(Y_t;P_t\mid S_t,C_t)\ge0.
$$

The exact-$p$ decoder can simulate the spike channel and attain its Bayes risk or better. This ordering applies to optimal decoders under the stated interface. Fitted finite-sample decoders, different hypothesis classes, and inequivalent conditioning can change empirical ordering. With shared hidden randomness or entangled outcomes, marginals may fail to determine the population kernel. Use the full conditional kernel if required. An entire vector of probability histories evaluated along realized trajectories can depend on past sampled spikes. The terminal Markov argument gives no chain on those full trajectories.

### Conditional sampling covariance

For observed modules and fixed pre-bin context, $\operatorname{Cov}(S_t\mid F_t)=D_t=\operatorname{diag}(p_{it}(1-p_{it}))$. For a fixed linear score $w^\top S_t$ the conditional score variance is $w^\top D_t w$. At fixed $F_t$, the average of $K$ independent replay draws divides this variance by $K$. It cannot replace a single continuing feedback trajectory. The total covariance at fixed $C_t$ has separate components:

$$
\operatorname{Cov}(S_t\mid C_t)=
\mathbb E[D_t\mid C_t]+\operatorname{Cov}(P_t\mid C_t).
$$

Conditioning on class and context yields the corresponding within-class formula. Conditional independence permits class-conditioned population correlations after the history mixture. A learned $w$ changes which noise matters. For a fixed intercept $b$ and weight $w$, square loss on a scalar target obeys $\mathbb E[(Y-b-w^\top S)^2]=\mathbb E[(Y-b-w^\top P)^2]+\mathbb E[w^\top D w]$ under the terminal assumptions above. This supplies a classical noise-aware regression baseline and shows why a variance-only penalty is degenerate. For classification, projected noise is a diagnostic, with no general identity for accuracy, information or temporal memory. [REC and POP](BIBLIOGRAPHY.md)

### Quantities to report separately

| Quantity | Operational meaning |
| --- | --- |
| $I(Y;S\mid C)$ | Shannon information about a defined target in the observable spikes beyond the disclosed context. Use exact probabilities for tiny known laws. |
| Test log loss and accuracy | Performance of a specified trained decoder. Conditional entropy equals the log loss of the true posterior. Bayes accuracy uses its largest mass. Finite decoders may change either measure without identifying the underlying information. |
| Predictive information | $I(X_{\rm past};X_{\rm future})$ of the source. Lag reconstruction measures past retrieval. Forecasting a chosen future target measures a task-specific part of prediction. |
| Accessible information | Supremum of the label–outcome mutual information over a specified class of measurements of a given quantum ensemble. The Holevo quantity $\chi=S_{\rm vN}(\sum_y\pi_y\rho_y)-\sum_y\pi_y S_{\rm vN}(\rho_y)$ upper-bounds accessible information. The allowed continuation can be much more restricted than this supremum. |
| Channel capacity | Rate or supremum over admissible source/input laws and codes for a defined channel and resource model. A recurrent feedback process needs its own causality and block-use assumptions. A binary port bounds the marginal entropy by one bit per bin. |
| Finite-sample estimation | Error around population quantities from finite draws and fit data. Distinct from intrinsic conditional sampling noise in a single execution. Plug-in high-dimensional spike-pattern estimates can be badly biased. |

## 3. Local memory given the actual spike

The effect $E_s=\mathcal I_s^\dagger(I)$ fixes the probability $\operatorname{tr}(E_s\rho)$. The instrument also fixes the post-outcome state. Holding effects fixed on the same pre-bin states controls the immediate output law while testing different state updates. It does not match future emission laws after feedback. With a fixed context-specific instrument $Q\to S Q'$ at the test bin, where $Q,Q'$ are the chosen pre- and post-instrument memory and $C$ fixes the applied map, data processing and the chain rule give

$$
I(U;S\mid C)+I(U;Q'\mid S,C)=I(U;SQ'\mid C)\le I(U;Q\mid C).
$$

This is a classical-quantum mutual-information bound. For a single-module cut exclude other label-bearing inputs and undisclosed controllers at that cut, or include them explicitly in the conditioning or incoming system. A delayed product or controlled continuation must have the same no-bypass property before applying further data processing. The inequality allows information to move into the public outcome. It does not estimate how much task utility survives an actual downstream readout.

**Operational memory test.** At a declared cut after the early spike, preserve the same public history, early spike, and cue assignment. Continue the intact branch and a branch with the tested memory replaced by a fixed or context-only reference state, policy and resource accounting held fixed. Condition the replacement only on allowed public variables. Future spikes and subsequent recurrent conditions are regenerated under matched continuation laws; copying realized downstream spikes would block the effect of interest. Use the optimal public-only Bayes decoder as the population reference. The reset reproduces this value when all paths beyond the preserved context are conditionally independent of the source after replacement. In finite data, fit public-only and intact decoders separately on matched independent fit data and evaluate both out of sample. A frozen intact decoder tested under reset gives a distinct sensitivity measure. Also require absolute delayed-task competence and selected late-query competence. A reset contrast by itself can increase through a weaker reset branch. An effect on the delayed task under a valid intervention supports a role for retained local state. A basis dephasing comparison and independent resource-matched stochastic controls are needed to argue for a coherence-dependent mechanism within tested models.

### Analytic check with matched effects

Take independent uniform binary signs $y,u\in\{-1,+1\}$ with qubit state
$\rho_{y,u}=(I+auX+byZ)/2$, $a,b>0$, $a^2+b^2\le1$. Here $X,Z$ are Pauli operators. Both instruments have effects $E_s=(I+s\eta Z)/2$, $s=\pm1$, $0\le\eta\le1$. The first uses the Lüders update $\sqrt{E_s}\rho\sqrt{E_s}$, the second uses $\operatorname{tr}(E_s\rho)\tau$ with fixed $\tau$. Both give $\Pr(S=y)=(1+\eta b)/2$ and identical exact-$p$ signals. Averaging the first instrument's branches preserves the $X$ Bloch component with multiplier $\sqrt{1-\eta^2}$. One subsequent $X$ measurement guesses $u$ with probability $(1+a\sqrt{1-\eta^2})/2$. The fixed-state replacement has delayed accuracy $1/2$ even given $S$, because $U$ is independent of $S$ here. These are analytic examples with fixed encoding and no computation at the delayed stage. They show why the same spike law cannot certify the same memory. They furnish neither a novel quantum bound nor a quantum separation.

**Reduction to avoid.** For a fixed ensemble and one known final binary query with POVM $N_{v|s}$, the joint law of early and late outcomes is generated by a single POVM $M_{s,v}=\mathcal I_s^\dagger(N_{v|s})$. With unconstrained instruments and a two-state memory, measuring this POVM early, emitting $s$ and retaining $v$ in orthogonal states reproduces the law. A fresh query from at least two alternatives after the cut and a declared causal memory budget are the proposed first defenses against this reduction. A delayed choice alone still permits trivial strategies on some sources. Compare explicit classical models and examine the relationship to sequential random access codes. [RAC and DIST](BIBLIOGRAPHY.md)

**Fixed-effect reduction with unrestricted continuation.** For any instrument with effects $E_s$, write each Kraus operator $K_{s,k}=(K_{s,k}E_s^{-1/2})\sqrt{E_s}$ using the inverse on the support. The first factor defines a channel on that support because $\sum_k K_{s,k}^\dagger K_{s,k}=E_s$. Extend it trace-preservingly off the support. Thus the update is a Lüders branch followed by an outcome-dependent channel $\Phi_s$. When the next stage may access $s$ and implement any final POVM, replacing $N_{v|s,j}$ with $\Phi_s^\dagger(N_{v|s,j})$ absorbs the update for each query $j$. Their joint observed laws agree. A learnable advantage at fixed effects therefore needs a constrained continuation, such as shared hardware operations, a restricted controller or recurring tied maps. Quote any bound with the admissible continuation and compare against sequential compatibility results. [JOINT and RAC](BIBLIOGRAPHY.md)

### Exact two-readout calibration and scope of convex optimization

For independent fair signs $A,B,C$, read one public bit $S$ for $A$ and then a single bit $V$ for a delayed query selecting $B$ or $C$. Let $x$ be early Bayes bias and $g$ twice the average increment in late accuracy over the Bayes decoder with public context alone. The exact one-bit classical frontier is $g=(1-x)/2$. For a one-qubit write, early $Z$ strength $\eta>0$ and late orthogonal Pauli read strength $\nu$, the exact frontier at fixed calibration is $\nu\sqrt{(1-\eta^2)(1-x^2/\eta^2)/2}$ for $0\le x\le\eta$. Optimizing the tied calibration gives $(1-x^2)/(2\sqrt2)$; optimizing the early calibration at $\nu=1$ gives $(1-x)/\sqrt2$. Both optima already use the Lüders reference. The exact two-bit classical mean frontier is $1-x/2$. The same qubit upper bound permits arbitrary outcome-conditioned early channels and uses a norm cap on the continuation. With cap one it also applies to an adaptive tree started from the isolated branch and ending in a single binary decision. A fresh source-bearing drive and a separately committed intermediate decision require their own causal analysis. This exact result assumes a joint writer, the public transcript, independent delayed cue and no extra persistent memory or source bypass. Endpoint constructions, the classical resource sensitivity and the proof are in [theoretical results](THEORETICAL_RESULTS.md).

For a known finite preparation ensemble, declared context and fixed finite list of continuation POVMs, the joint probabilities are linear functions of the early instrument's Choi operators. The Choi positivity and trace constraints define a convex feasible set. Fixing $E_s$ imposes fixed transposed partial traces in the input-first convention. Maximizing a linear success functional subject to linear competence constraints can then be posed as a small semidefinite programme. It provides a frontier for those fixed preparations, continuations and admissible maps. Hardware circuit restrictions, a co-optimized continuation, tied instruments across time, conditional mutual information and learned decoders generally leave this linear programme. This remains a tractability route for other finite models. Phase 01 used analytic upper bounds and attaining constructions.

### Driven joint laws and hidden first controls

For the driven SQSN cell write its unnormalized first branches as $B_{a,s}$ indexed by past drive $a$ and emitted bit $s$. Given a delayed-input kernel $p(d\mid a,s)$ the final effect $F_d$ gives joint mass $p(a)p(d\mid a,s)\operatorname{tr}(F_d B_{a,s})$ for a late 1. Matching the early law reduces operational equivalence to fitting these branch masses with one admissible shared second-bin parameter choice. A branch polar factor can depend on the old drive. If that drive has been disconnected, folding the factor into a setting-dependent POVM generally asks for information unavailable at the second bin. Public context must contain the incoming delayed spike if the decoder uses it, and any reset must preserve its conditional law. A spike forwarded from the cell's own public record is different from a sender's noisy old-source observation.

The [driven calculation](DRIVEN_INSTRUMENT_THEORY.md) gives a calibrated non-equivalence and certifies higher lag-one utility than the optimized, centered-drive Lüders replacement, even with arbitrary context-dependent final POVMs for the reference. The independent Phase 02R reveal-flag bound improves the reference ceiling from 64.0625% to 63.671875%. Commuting terminal effects give an exact two-bin one-bit population realization. An optimized clocked one-bit cell solves the lag task perfectly. A separate all-horizon diagonal-algebra condition is needed to iterate the population argument. The separation therefore attributes the certified benefit to past-input state writing within the specified instrument comparison.

## 4. Learning objectives and controls

Sampled-spike log loss is a candidate for a separately scoped learning study. The Phase 01 estimand is residual Bayes accuracy. For decoder $q_\phi$,

$$
\mathcal L_{\rm spike}=\mathbb E[-\log_2 q_\phi(Y\mid S,C)]
=H(Y\mid S,C)+\mathbb E D_{\rm KL}(p(Y\mid S,C)\,\|\,q_\phi(Y\mid S,C)).
$$

Relative to a known $H(Y\mid C)$ this gives a variational lower bound on $I(Y;S\mid C)$, tight at the true conditional law. With matched fitted context-only and spike decoders, improvement in log loss is a predictive score contrast. Without knowing or bounding the uncertainty in the context entropy it need not be a mutual-information bound. Evaluate the gap as a secondary diagnostic. A probability-observer risk is a privileged diagnostic under the same source and public context. In the finite sign construction an arbitrarily small nonzero probability contrast identifies the early sign exactly.

For a concrete population-level specification, let $R_s,R_p$ be the early spike and probability log risks, and $R_d,R_{\rm reset}$ the late intact and reset risks. Superscript $0$ denotes the declared reference. Let $\mathcal B(\theta)\preceq B$ represent the resource contract and let $\delta_s,\varepsilon_p,\kappa_d,\kappa_m$ denote a minimum early gain, allowed probability degradation, late risk ceiling and minimum reset contrast. A prospective success set is
$$
R_s^0-R_s\ge\delta_s,\qquad
R_p-R_p^0\le\varepsilon_p,\qquad
R_d\le\kappa_d,\qquad
R_{\rm reset}-R_d\ge\kappa_m,\qquad
\mathcal B(\theta)\preceq B.
$$
Apply the delayed ceiling to each declared query as appropriate and include a delayed noninferiority margin if the reference's performance is already high. In a later experiment, sampling uncertainty must support each required inequality. The spike objective is deployment-facing. The probability guard and reset branch could use offline diagnostics with explicitly accounted access.

Any prospective improvement in immediate spike risk needs a competent baseline with headroom at the declared operating point. The globally optimized early-only risk is a bound for the same admissible family. Changing a fixed-effect state update with the same write leaves early Bayes risk invariant. Constrain degradation of the diagnostic probability risk and absolute delayed risk by predeclared tolerances. Require a meaningful intact-versus-reset contribution and set operating-point resource limits. Compare with frozen dynamics/readout-only, matched-effect state updates where possible, dephased dynamics, and competitive classical stochastic controls trained with the same objectives. Noninferiority margins for probability and late performance must be set from scientific tolerances and uncertainty before outcome inspection. Evaluate public-only, rate-only and current-input decoders. Use a held-out task law or prospective independent draws with calibrated uncertainty in any later test.

| Candidate | Estimation and derivative | Locality and resource trade-off |
| --- | --- | --- |
| Sampled-spike task log loss plus delayed and resource constraints | Direct evaluation on trajectories. Exact enumeration in the first small model. A score or trajectory perturbation is needed for sampled encoder updates. | Decoder or teacher supplies losses. Decoder inference sees only declared bits and context. Paired memory diagnostics and privileged $p$ audits can be development-only. |
| Directed variational bottleneck | Discount or causal windows for genuinely time-indexed targets. A causal KL to a fixed reference spike prior can upper-bound coding complexity under suitable entropy expansion. The prior controls the penalty and may mix sparsity with compression. | Factorized priors can make terms local in the model. Exact probabilities or sampled score estimates add access or variance costs. Include only if beating task loss at a matched physical budget. |
| Direct Shannon or conditional information | Exact for tiny finite laws. Exact conditional tables or a cross-fitted bounded model become costly or unreliable for large populations and histories. Differentiation is feasible inside simple exact laws. | Global ensemble quantity. Avoid a neural MI estimator as a primary result until checked against exact cases and uncertainty. |
| Signal-aligned population noise | Use a fixed or cross-fitted direction and audit both separation and variance. A multi-shot replay estimates conditional noise only on a fixed history. | May be a diagnostic or privileged simulator auxiliary. A hardware estimate requires extra repetitions. Rate matching and a simple square-loss baseline are essential. |
| Quantum entropy or state fidelity regularizer | Exact small-state diagnostics or costlier state access. Differentiability can be ill-conditioned near rank changes. Fidelity depends on the initial ensemble and reference state. | Could reward preserving task-irrelevant states. Tomography, copies or entropy routines use extra resources. Operational delayed competence takes priority. |

### Temporal gradient and resource accounting

With a smooth finite-horizon instrument law and fixed support in a parameter neighborhood, write the realized trajectory probability given exogenous inputs as a product of conditional probabilities. For loss $\ell_\theta$ along a sampled path $\tau$,

$$
\nabla_\theta \mathbb E[\ell_\theta]
=\mathbb E\left[\nabla_\theta\ell_\theta+
\ell_\theta\sum_{t,i}(\ln 2)\,\nabla_\theta\log_2 p_\theta(s_{it}\mid F_t)\right].
$$

Here $p_\theta(s_{it}\mid F_t)$ is the full conditional mass for the sampled value and the factor $\ln 2$ converts the score to natural-log units. The path is held fixed inside each derivative, including the dependence through earlier conditional state updates. A reward-to-go or valid pre-outcome baseline can reduce variance for each score term. At a simulator with known maps, each module can in principle propagate a local state tangent under the fixed path plus access broadcast loss; this is not a directly measured hardware signal. Conditional normalization requires a quotient derivative, and shared angles across multiple time steps generally require occurrence-wise shifts or an independently justified generalized rule. Detaching state, truncating the score or borrowing a surrogate eligibility trace changes the estimator and needs a bias check against an exact oracle. Perturbation-based learning can rely on physical rollouts, with corresponding trajectory and variance cost. [RF, EPROP, SQS and SHIFT](BIBLIOGRAPHY.md)

The budget is a vector. Report bits and expected spike events per episode, topology and fan-in/out, persistent states and classical precision, independent trajectories and repeats, measurements, resets, gate counts or depth, delay and decoder context. Report separate training, deployment and privileged diagnostic costs. Fixed width or one bit per module does not equal matched total communication if width, bin count or routing differ. No general energy equivalence or scalability follows from these definitions.


## 5. Competing writes with a fixed sampled prefix

In Phase 03 two independent private bits arrive in successive bins, each committed report has a fixed noisy-copy law, and a third-bin query selects AND or OR. A causal bit or qubit must compete for the same private memory. The exact optimal mean accuracy is $57/64$ for both general families. Copying either raw input attains only $25/32$. This is a finite benchmark and pulse-only SQSN attainment is unverified. [Proof and resource contract](LEARNING_THEORY.md)

Under a fixed prefix the public-only Bayes risk is constant in the parameters. Its improvement is equivalent to optimizing intact risk. With Bayes log loss the improvement is conditional mutual information, while with accuracy it is the corresponding decision value. A public reward subtraction can act as a score-function baseline when its access and conditional independence are justified. An expected-gradient estimator can sum over the latent write when both downstream losses are computable under the same observed labels. Those operations fall under standard stochastic gradient and conditional-expectation results. [Learning theory and matched check](LEARNING_THEORY.md)

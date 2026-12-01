# Phase 02R — Focused mathematical and scientific review

**Reviewed commit** `09093e4375614549ed10345aec6ba22e19fe0338` · 30 November 2026

The driven SQSN reaches **70.5407%** lag-one accuracy at **56.25%** early accuracy. The published **64.0625%** ceiling holds over the optimized Lüders reference. A short independent argument below tightens it to **63.671875%**. The device writes the old drive into the populations of its continuing memory. A single classical bit reproduces the entire measured law, and a classical receiver with freely chosen write and read rules reaches **100%** under the same logical budget. I recommend direction **C**, with the SQSN retained as an exactly solvable control. The research question that survives is how a stochastic spiking cell should use its limited memory when successive inputs compete for it.

## 1. What is matched

| Resource or observation | Contract used in the calculation |
| --- | --- |
| Input | A fair sign $A$ sets the first drive $aH$. After $S$ is committed, an external source supplies $D$ with $P(d\mid a,s)=(1+\kappa ad)/2$, $\kappa=1/32$. Its noise is independent of receiver randomness conditional on $A$. Both past inputs remain possible at every $(s,d)$. |
| Decisions | The physical memory starts in computational basis state 0. The early decoder sees $S$, the late decoder sees $(S,D,V)$, and the public-only decoder sees $(S,D)$. All three use Bayes decisions. The physical second gate takes $dH$ and the continuing memory. It has no replay of $aH$ or feedback from $S$. |
| Calibration | Both physical bins reuse $\gamma=\pi/3$ and $\beta=-\arctan(1/2)$, within the allowed pulse intervals. The nominal reference may choose its own tied angles at the same early **score**. Only the fixed-effect comparison additionally matches the early conditional law. |
| Budget | One persistent bit or qubit, one incoming delayed bit, one committed output per bin, and a fresh pointer or local sampling randomness. The source's memory is outside the receiver. The upper bound grants the reference any source-independent initial qubit and a binary POVM for each $(s,d)$. The classical task optimum grants freely chosen operations at the two deadlines. |

Matching storage and messages does not match gate counts, parameter tying, control logic, precision, resets, energy or latency. The reference receives extra terminal control in the proof, so this relaxation strengthens the separation. The external source assumption matters. A calibration seed may be independent of $A$ but disclose the sender's noise. For example, knowing the flip in the channel $D=A\times\mathrm{flip}$ would reveal $A$ at the second deadline. Public calibration mixtures require the stated source kernel **conditional on the seed**, with the seed also available to the scoring baselines. [Phase 02 contract and effects](../DRIVEN_INSTRUMENT_THEORY.md) · [Reported results](PHASE_02_REPORT.md)

## 2. Independent calculation of the physical law

Write $k=1/2$, $c=\cos^2\gamma=1/4$, $x=ck=1/8$, $r=3\sqrt5/8$. Sign $+$ denotes pointer state 1. Contracting the rotated pointer with the partial SWAP gives the effect $E_+(a)=[(1+ax)I-rZ]/2$ at this calibration. In particular $p_s(a)=P(S=s\mid a)=[1+s(ax-r)]/2$. The early bias $2P^*-1$ is $x$. The signed mass for the public context $(s,d)$ is $[sx+\kappa d\sum_a p_s(a)]/4$. Its sign is $s$ because $2\kappa<x$. Thus the early and public-only late accuracies are both **$9/16=56.25\%$**. The noisy cue changes posterior odds even though it never changes the public decision.

One can compute every late mass using only the first branch's population in state 0. Set $u=\cos(\beta/2)$, $w=\sin(\beta/2)$, $\alpha_a=\sqrt{(1-ak)/2}$ and $\eta_a=\sqrt{(1+ak)/2}$. Reading the state-0 amplitudes off the partial SWAP gives the unnormalized populations

$$
n_-(a)=\alpha_a^2 u^2,\qquad
n_+(a)=(\cos\gamma\,\eta_a u+\sin\gamma\,\alpha_a w)^2 .
$$

Applying the diagonal terminal effect to the two populations $n_s(a),p_s(a)-n_s(a)$ gives the complete source-weighted law

$$
P(a,s,d,v)=\frac{1+\kappa ad}{8}
\left[(1+v(dx+r))p_s(a)-2vr\,n_s(a)\right].
$$

All sixteen cells are positive. The smallest eigenvalue of either binary effect over the two drives is $(7-3\sqrt5)/16>0$, and both source-channel weights are positive. As a check on the Bayes decisions, let $L=P(+,s,d,v)-P(-,s,d,v)$. Substitution in the displayed formula gives $L>0.005$ for $s=+$, $L>0.06$ for $(s,v)=(-,+)$, and $L<-0.09$ for $(s,v)=(-,-)$, for either $d$. These loose inequalities also follow by bounding $2.23606<\sqrt5<2.23607$ after expanding the squares. Thus the decoder guesses $+$ on $S=+$ and guesses $V$ on $S=-$. Summing its signed correct-minus-incorrect mass gives

$$
b_{\rm P}=\frac{x}{2}-\frac{rx}{2}+rk u^2+\frac{\kappa x(1+r)}2
=\frac{32+9\sqrt5}{128}+\frac{1+r}{512}.
$$

Consequently $(1+b_{\rm P})/2=0.705407199884\ldots$, a gain of **14.2907 percentage points** over the public transcript. I also evaluated the population formula directly and ran the archived tensor-amplitude verifier once. They agree. Its sixteen-cell equality check tests the whole distribution at the witness. Its three sample Lüders calibrations check algebra at selected points. The uniform certificate comes from the following proof. [Verification script](../scripts/verify_phase02.py)

## 3. Why optimization cannot remove the separation

For any allowed centered early calibration the two $+$ effects differ by $ckI$, since the sine of the pointer angle is the same at opposite drives. Fair priors therefore fix $x=ck$ for every initial qubit. At the prescribed amplitude, matching $x$ fixes $c=1/4$ while leaving $\beta$ free. The public decision calculation above applies throughout, since it uses only the contrast and the bound $\sum_a p_s(a)\le2$.

Let $B_{as}=\sqrt{E_s(a)}\rho\sqrt{E_s(a)}$, $\Delta_s=B_{+s}-B_{-s}$ and $\Sigma_s=B_{+s}+B_{-s}$. In the common eigenbasis of the early effects their axis length obeys $r_{\rm ax}^2=(1-c)(1-ck^2)$. For a pure initial state with entries $w_0,1-w_0$ on the diagonal and $z$ off diagonal, the square roots multiply each diagonal difference by $sck$. The off-diagonal multiplier is the difference of the two square roots of effect determinants. Since $(1\pm ck)^2-r_{\rm ax}^2=c(1\pm k)^2$, that multiplier is $sk\sqrt c$. The resulting signed matrix has trace $sck$ and determinant $-k^2c(1-c)w_0(1-w_0)$. Hence

$$
\|\Delta_s\|_1=k\sqrt{c^2+4c(1-c)w_0(1-w_0)}\le k\sqrt c .
$$

Convexity covers mixed initial states. With the noisy message, the signed operator at context $(s,d)$ is $(\Delta_s+\kappa d\Sigma_s)/4$. The bias obtainable from any final measurement is bounded by the sum of these trace norms. The triangle inequality and $\sum_s\operatorname{tr}\Sigma_s=2$ give $b_{\rm L}\le k\sqrt c+\kappa=9/32$. This verifies the published **$41/64=64.0625\%$ upper bound** and its **6.4782-point** minimum gap.

**The published bound is strictly loose at this cue strength.** Generate the same cue by an independent coin that sets $D=A$ with probability $\kappa$ and otherwise draws a fair independent $D$. Give the coin to the late decoder and controller. On the reveal branch the bias is at most one. On the independent branch it is at most $\tfrac12\sum_s\|\Delta_s\|_1\le1/4$, even with a separate final measurement at every context. Discarding the coin recovers the original experiment. Thus $b_{\rm L}\le(1-\kappa)/4+\kappa=35/128$, or **$P^*_{\rm L}\le163/256=63.671875\%$**. This improves the guaranteed gap to **6.8688 points**. Neither calculation computes the exact noisy-cue supremum.

There are two ways to see the joint-law obstruction.

- **Identical effects and physical initial state.** Every normalized Lüders branch stays in $|0\rangle$. At fixed $d$, the conditional difference between the two past inputs for the event $(S=-,V=+)$ must then be $-xP(V=+\mid -,d)\le0$. The physical population formula gives $(16-d+9\sqrt5)/128>0$ for that same difference conditional on $A,D$. Both histories reach the same context.
- **Reoptimized early and late operations.** Equality of $P(A,S,D,V)$ would force both Bayes accuracies to agree. Its early marginal puts the reference at $x=1/8$, and the late accuracy exceeds a bound valid for every reference there. This proof concerns the input-labelled law. Equality of the output marginal after discarding $A$ is a different test.

Changing the centered drive amplitude leaves the published weaker argument intact because $k\sqrt c=\sqrt{kx}\le\sqrt x$, giving a late cap of **69.2402%**. For mixtures one conditions on an independent public calibration seed and uses concavity at the mean early bias. A free offset or independent input-conditioned memory rotations change the early effect or update family. In particular, at full-rank matched effects the polar unitary of $K_s(a)$ can be applied just after the Lüders update if the controller receives $a$ at that time and that extra gate is allowed. This reproduces the physical instrument exactly. At the late deadline a controller seeing only $(s,d)$ cannot generally absorb those different unitaries into one measurement. The restriction that matters is on the allowed input-dependent **write**.

## 4. What the classical bit represents

The partial SWAP transfers information from the prepared pointer into the memory before the pointer is discarded. The measured $S$ selects a branch and changes its weight. In the matched Lüders arm this selection changes only the weight of the initial eigenstate. In the physical arm even the normalized populations within a fixed $s$ depend on $a$. For instance $n_-(a)/p_-(a)=u^2(1-ak)/(1+r-ax)$ differs at the two inputs. The terminal $Z$-sensitive read detects this difference. Measurement backaction describes the physical conditional update, but conditioning on the recorded spike alone cannot account for the private memory. The current input $D$ modulates the read and gives the decoder a weak external cue. Setting $\kappa=0$ in the physical formula already leaves the strict separation.

**Exact tied classical kernel at the witness.** Use $T_s(h)_{ij}=|\langle i|K_s(h)|j\rangle|^2$ and initialize the classical bit at 0. The completeness relation makes the joint draw of $(s,i)$ stochastic in each input column. Its first state weights are precisely $n_s,p_s-n_s$. The second-step emission probability from $i$ is $\sum_jT_v(dH)_{ji}=\langle i|E_v(d)|i\rangle$. Diagonality of $E_v(d)$ proves equality of *every* joint cell. The same kernel is used twice with the same drives and no second-bin access to $S$. The quantum branches can contain coherence, but dephasing at the inter-bin boundary leaves all observations invariant.

**A larger two-bin family.** Whenever all terminal qubit effects share a basis $\{|i\rangle\}$, any first instrument and fixed initial state admit a one-bit realization. Draw $(s,i)$ at the first drive with probability $\langle i|B^{\rm P}_{as}|i\rangle$. At the second drive emit $v$ with probability $\langle i|E_v(d)|i\rangle$. The sum over $i$ is the Born law. For *every* tied centered binary-drive calibration in Phase 02, $E_+(+H)-E_+(-H)=ckI$, so the terminal effects commute. This construction covers the whole such two-bin family, allowing separate classical write and read kernels. A diagonal initial state in the shared basis also permits the modulus-squared kernel at both steps. The witness satisfies this stronger condition in the computational basis.

**The horizon matters.** An all-horizon sufficient condition for the same population construction is that each branch map $\Phi_{s,h}$ obey $\mathcal D\Phi_{s,h}=\mathcal D\Phi_{s,h}\mathcal D$ for dephasing $\mathcal D$ in one fixed basis. Equivalently, each adjoint maps diagonal observables into that diagonal algebra. Induction then propagates only the populations. Diagonal one-step effects establish this condition only for the observable $I$.

In fact the witness itself can detect inter-bin coherence after one extra use. Let $P_0=|0\rangle\langle0|$. The pointer-0 branch has $K_-^\dagger P_0K_-=\alpha_a^2 R_y(\beta)^\dagger P_0R_y(\beta)$, with a nonzero real off-diagonal entry. For a third-bin effect $F=\lambda_1 I+(\lambda_0-\lambda_1)P_0$ with $\lambda_0\ne\lambda_1$, the two-bin continuation $K_-^\dagger F K_-$ therefore has a nonzero real off-diagonal entry, since $E_-$ is diagonal. A reachable first pointer-0 branch has amplitudes $e^{-i\gamma}\alpha_a u$ and $\cos\gamma\,\alpha_a w-\sin\gamma\,\eta_a u$. Their cross product has nonzero real part. Dephasing that first branch changes the probability of the continuation. This is a counterexample to iterating the witness's computational-basis dephasing argument. A different classical two-state realization could still fit a three-bin law. Ruling out every such realization would require an observable-law bound over the allowed classical kernels.

**The optimized classical receiver.** At the first deadline draw $S$ from $p_s(a)$ and set the private bit to $a$. At the second emit that bit. This matches the physical early and public laws, attains unit late accuracy, and needs neither a copy of $S$ nor a late label-bearing control. The stored bit itself carries the label. The construction uses the known bin role to distinguish writing from reading. If a classical comparator instead requires one clock-free kernel with identical input alphabet, deterministic reset, fresh local randomness and no $S$ feedback, that particular 100% claim cannot hold at the same *full* early law. Its reset row must emit both outcomes at either drive. At any ambiguous $(s,d)$, perfect discrimination requires deterministic opposite late outputs, so neither past input could have written the reset state. Both would then occupy the sole remaining state. This counterexample to a stronger resource claim leaves the tied classical reproduction at 70.5407% intact.

## 5. Learning question and next phase

At the fixed drives and early score, $\gamma$ is already fixed on its allowed interval. The tied rotation $\beta$ is a genuine trainable parameter. It changes both writing and readout, and the full early law may change at fixed early accuracy. Drive gains could trade off against coupling only if the amplitude were freed and $ck=x$ remained enforced. Untied rotations, recurrent edge weights or sender parameters would define a larger model. The corresponding classical parameters are the joint write/emission probabilities and the conditional read probabilities. Training only a decoder leaves the memory dynamics fixed.

For known laws the physical objective is a sum of absolute differences of sixteen smooth joint masses. After fixing $\gamma$, one can optimize the remaining angle directly over its allowed intervals, handling changes of Bayes decision at zeros of those differences. The classical optimum above is available by inspection. For sampled labelled episodes, ordinary likelihood or score-function gradients can optimize a decoder loss or expected task reward under their respective access assumptions. With a differentiable simulator one can sum over hidden states. A rule using hidden transition scores on hardware would need a way to obtain those scores from the permitted observations. Matching an entire process by likelihood and maximizing its constrained task accuracy are different objectives. Established work already treats stochastic-unit reward gradients, directed-information objectives for spike trains, and local learning in quantum spiking neurons. These methods supply optimization baselines. None of the Phase 02 inequalities gives a convergence rate, sample advantage, local credit signal or improvement over those baselines. [Williams](https://doi.org/10.1007/BF00992696) · [Skatchkovsky, Simeone and Jang](https://proceedings.neurips.cc/paper_files/paper/2021/hash/8da57fac3313174128cc5f13328d4573-Abstract.html) · [Chen, Rajendran and Simeone](https://arxiv.org/abs/2506.21324)

A concrete learning target already has a standard interpretation. With public prefix $C$ and target $Y$, the reduction in optimal log loss from observing the last spike $V$ is $H(Y\mid C)-H(Y\mid C,V)=I(Y;V\mid C)$. The Phase 02 increment measures the corresponding reduction in optimal **classification error**, which can stay zero even when a cue changes posterior odds. A learning comparison should fix the prefix law or its decoding requirements and report absolute late performance alongside the increment. Otherwise degrading the public predictor can increase the measured increment.

**Smallest temporal extension under one fresh binary symbol per bin.** Two bins suffice to write and read one private sign. Delaying the same read again still permits perfect copying. Three bins allow two successive private innovations and a query disclosed only after the second write. For a concrete design, give independent fair bits $A,B$ privately in bins 1 and 2, then a public fair query $J$ asking for either $A\land B$ or $A\lor B$ in bin 3. Each of the first two bins must emit a spike. Fix their joint conditional law to independent noisy reports of the respective bits, each correct with probability $9/16$. The final decoder sees both spikes, the query and one final emission. With shared calibration randomness impose the prefix law conditional on that seed. The second symbol here is a new private observation. Making $B$ public, as Phase 02 makes $D$ public, would let copying $A$ solve both queries.

Every public prefix leaves all four input pairs possible. Their query-answer pairs take three distinct values, so one private bit and the prefix cannot answer both queries perfectly. Simply retaining either raw input gives $(1+9/16)/2=25/32$ with the best decoder. Half the time that bit determines the answer and otherwise the other noisy report is needed. A recurrent classical write that stores $A$ and then $A\land B$ already reaches at least $7/8$, answering AND exactly and always guessing one for OR. This establishes both a real second-write decision and a strong fixed-policy baseline. It also shows why an extra bin alone confers little originality. This example is a proposed analytic control, with a changed source and an extra deadline.

| Direction | Scientific judgment |
| --- | --- |
| A · SQSN learning principle | The witness separates two update families. Its optimal classical solution and one-dimensional physical calibration give little leverage for a new learning rule. |
| B · Coherence theory | The three-use calculation gives a concrete dephasing test. A coherence-specific resource claim still needs a three-use task or law separating the coherent cell from **all** comparably controlled one-bit receivers. This remains a distinct theory question. |
| **C · General stochastic spiking learning** | **Recommended.** Keep actual emitted spikes, a public-only comparator and a private memory budget. Competing sequential writes make these constraints relevant for both classical cells and quantum instruments. |
| D · Close | Close the two-bin witness as a standalone learning benchmark. The competing-write example supplies a bounded question worth resolving before deciding whether to close the broader programme. |

The next proof obligation for C is to characterize the classical attainable early/late trade-off for a specified sequential source and fixed public interface, including simple accumulating policies and the optimal constrained receiver. Then identify what a learner with only labelled spike histories must estimate, at what cost, and which standard objective or optimizer fails to meet the proposed criterion. A claim of improved learning needs a measurable difference under that access budget. If ordinary constrained risk minimization or a fixed policy exhausts the proposed contribution, the learning claim should close. This review establishes neither priority nor a learning advantage.

**REFORMULATE AS GENERAL STOCHASTIC SPIKING LEARNING**

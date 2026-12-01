# Driven SQSN instrument and two-bin output-law equivalence

## 1. Causal contract

The receiver is one ideal SQSN cell, with one memory qubit initialized to $\rho_0=|0\rangle\langle0|$ on every episode. The fair past sign $A\in\{-1,+1\}$ is available at the first bin as the centered drive $h_1=AH$, where $H=\operatorname{atanh}(1/3)=(\ln 2)/2$. It is unavailable as a control in the second bin. The first bin emits one committed bit $S$. A different input port then supplies one delayed spike $D\in\{-1,+1\}$ with
$$
\Pr(D=d\mid A=a,S=s)=(1+\kappa ad)/2,\qquad \kappa=1/32.
$$
This is a prescribed law of a sender's noisy one-bit observation of $A$. Both values are reachable for every past input and receiver outcome. The spike's marginal is fair, but it is source-bearing: its correlation with $A$ is $\kappa$. The sender is outside the receiver memory cut. No additional sender state is available to either receiver. The receiver uses $h_2=dH$, implemented from a tonic offset $-H$ and one edge of effective strength $2H$ on $(d+1)/2$. The second bin commits one output bit $V$. No self-loop enters its hardware drive.

The past source is identical across arms, including the timing and noise of $D$. The classical decoder sees $S$ early, and $(S,D,V)$ for lag-one recovery of $A$. The second-bin public comparator sees $(S,D)$. A reset preserving those inputs and reinitializing memory independently of the hidden past realizes the corresponding public-only Bayes value. Absolute accuracies are population Bayes accuracies. Use the early bias $x=2P^*_{\rm early}-1$ and late bias $b=2P^*_{\rm late}-1$. Twice the increment over the public score is $b-b_{\rm pub}$. The first task and its deadline remain in force when optimizing the second.

The physical operations are those of the archived one-memory SQSN cell. The two bin controls share one pair $(\beta,\gamma)$ with $|\beta|,\gamma\in[\pi/8,3\pi/8]$ and one fresh pointer and measurement per bin. The input port drives are fixed in the primary comparison. The reference uses the positive square root of each first-bin effect as its first update, and can choose its own allowed pulse angles at the matched early bias. The nominal late read is the same tied SQSN family. The proof additionally gives the reference a separately adjustable, arbitrary binary POVM for each $(S,D)$, and even allows a different source-independent initial qubit. The witness therefore cannot result from an impoverished late fitting rule. The mathematical comparison charges one persistent receiver qubit or one classical bit, two committed output bits, and one incoming bit, with no replay, privately retained outcomes, copies or additional label-bearing controller. Gates, pointer resets, control complexity, precision, calibration, latency and energy are not matched by this logical budget. The predecessor's quantum gate family is used here with analytically chosen effective drives and angles. This is not a claim about the random graph and gain combination of a published run. [Archived SQSN cell and guide](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/blob/v1.0.1/THEORY_GUIDE.md) · [Instrument implementation](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/blob/v1.0.1/sqsn/reservoir.py)

## 2. Physical effects and a shared-parameter equivalence test

Write the ancilla first, $R_k(t)=e^{-it\sigma_k/2}$, and
$$
\varphi(h)=\frac{\pi}{2}(1+\tanh h),\qquad
U(h)=(\cos\gamma\,I-i\sin\gamma\,\mathrm{SWAP})[R_x(\varphi(h))\otimes R_y(\beta)] .
$$
A fresh ancilla starts in $|0\rangle$. The memory Kraus operator for sign $s$ is $K_s(h)=\langle (s+1)/2|_aU(h)|0\rangle_a$. Thus sign $+$ is ancilla outcome 1. Define $c=\cos^2\gamma$, $q=1-c$, $\ell=\sqrt{cq}$ and $R=R_y(\beta)$. Contracting the four basis amplitudes gives
$$
E_+(h)=K_+(h)^\dagger K_+(h)
=\tfrac12\big[(1-c\cos\varphi)I+R^\dagger(\ell\sin\varphi\,X-qZ)R\big],\qquad
E_-=I-E_+ .
$$
For example, with memory amplitudes $(u,v)$ after $R$, the outcome-1 amplitudes are $-i(\cos\gamma\sin(\varphi/2)u+\sin\gamma\cos(\varphi/2)v)$ and $-i e^{-i\gamma}\sin(\varphi/2)v$. Their squared modulus sum gives this effect. At the centered drives $\pm H$ write $k=1/2$ so that $\cos\varphi(aH)=-ak$ and $\sin\varphi(aH)=\sqrt{1-k^2}$. The early effects then have a common axis,
$$
E_s(aH)=\tfrac12[(1+s a ck)I+s\,\boldsymbol b\cdot\boldsymbol\sigma],\qquad
b_x=\ell\sqrt{1-k^2}\cos\beta+q\sin\beta,\quad
b_z=\ell\sqrt{1-k^2}\sin\beta-q\cos\beta,\quad b_y=0 .
$$
In particular the two input-conditioned early output probabilities differ by $ck$, independent of $\beta$ and the source-independent initial state. Fairness of $A$ makes the early Bayes bias $x=ck$.

For a specified physical early calibration set $B^{\rm P}_{as}=K_s(aH)\rho_0K_s(aH)^\dagger$, $B^{\rm L}_{as}=\sqrt{E_s(aH)}\rho_0\sqrt{E_s(aH)}$ and let $F_d$ be the physical terminal effect for $V=+$. With the same early effects and same delayed-input kernel, equality of the entire law of $(A,S,D,V)$ holds **if and only if** there is a single admissible terminal parameter choice $\vartheta$ such that
$$
\operatorname{tr}\big(F'_\vartheta(s,d) B^{\rm L}_{as}\big)
=\operatorname{tr}\big(F_d B^{\rm P}_{as}\big)
$$
for all $(a,s,d)$ where the past input has positive prior, the branch has positive mass, and the delayed input has positive conditional probability. The other output follows by complementation. If early effects also vary in the reference, its early observed probabilities must first agree. The criterion then uses its actual unnormalized Lüders branches. This describes equality for the prescribed inputs, including their correlations, beyond the unconditional output marginal.

Polar decomposition gives $B^{\rm P}_{as}=U_{as} B^{\rm L}_{as}U_{as}^\dagger$, with a unitary extension on the effect's null space if needed. Per-history absorption is available through $U_{as}^\dagger F_dU_{as}$ if that history can control the terminal measurement. To share an effect at an accessible context $(s,d)$, the candidate must agree with each pullback in its expectation on the corresponding $B^{\rm L}_{as}$. For the enlarged context-wise family, this is a linear feasibility test with $0\le F'\le I$. Identical normalized reference states at a context force identical conditional late probabilities. More generally, every linear relation among the reference branches at one context must give the same relation among the target joint masses. A common polar transform within each available context suffices when the resulting effects are admissible. For instance, a common $Y$ rotation of the private state can be absorbed by shifting a separately adjustable terminal $\beta$ if the shifted setting is allowed. The nominal tied SQSN family further couples the terminal effects: they share the same pulse parameters and their difference at these drives is the scalar $ckI$. Independent context-wise solutions alone are insufficient for that family.

New delayed inputs may refine the context, affect all conditional weights, or split histories if the old drive is revealed exactly. Independent noise or feedback computed from $S$ alone carries no new evidence of $A$ once $S$ is given. In the main noisy-sender example, even conditioning on both $S$ and $D$ leaves both old inputs possible. They need one terminal rule despite different physical input-dependent polar factors. This is the key obstruction below.

## 3. Explicit non-equivalence at matched effects

Take
$$
\gamma=\pi/3,\qquad \beta=-\arctan(1/2),\qquad c=1/4,\quad q=3/4,\quad \boldsymbol b=(0,0,-r),\quad r=3\sqrt5/8 .
$$
These pulse angles are in the predecessor's supported intervals and are reused in the second bin. At both first drives and both late drives, the effects are diagonal. The first marginal is
$$
\Pr(S=+\mid A=a)=(1+a/8-r)/2 .
$$
The least early probability is $(7-3\sqrt5)/16>0$. The same eigenvalue bounds give full support to each early and terminal binary law, so all sixteen tuples $(a,s,d,v)$ are reachable. With the identical initial state and the matched Lüders update, every normalized first memory is $|0\rangle$. A terminal effect even in the relaxed family can only select one $V$ distribution per $(s,d)$.

Here is an exact joint-law witness. Set $\Delta_s^{\rm P}=B^{\rm P}_{+s}-B^{\rm P}_{-s}$, using subscripts $+s,-s$ for the two past inputs at fixed outcome. The two prepared ancilla states have density difference $-kZ$. Before the partial SWAP the memory ket is $(\cos(\beta/2),\sin(\beta/2))$. Applying the SWAP blocks to ancilla basis states separately gives
$$
\begin{aligned}
\operatorname{tr}\Delta_s^{\rm P}&=sck,\\
\operatorname{tr}(X\Delta_s^{\rm P})&=ksc\sin\beta,\qquad
\operatorname{tr}(Z\Delta_s^{\rm P})=k(s\cos\beta-q).
\end{aligned}
$$
Only these observables enter the terminal effect. For example, at outcome $s=-$, the two basis-ancilla branch kets, up to individual global phases, are $(e^{-i\gamma}\cos(\beta/2),\cos\gamma\sin(\beta/2))$ for ancilla 0 and $(0,-i\sin\gamma\cos(\beta/2))$ for ancilla 1. Subtract their outer products in order 1 minus 0 and multiply by $k$. At $s=+$ the kets are $(-i\sin\gamma\sin(\beta/2),0)$ and $(\cos\gamma\cos(\beta/2),e^{-i\gamma}\sin(\beta/2))$ in order 0, 1. This yields the stated traces.

The signed late moment is
$$
m_{s,d}=\operatorname{tr}[(2F_d-I)\Delta_s^{\rm P}]
=\frac{k}{32}\,[s(d-24)+9\sqrt5] .
$$
For fixed $d$, the event $(S=-,V=+)$ is **more** likely under $A=+$ than $A=-$. Its conditional difference is
$$
\Pr(-,+\mid A=+,D=d)-\Pr(-,+\mid A=-,D=d)
=\frac{-1/8+m_{-,d}}{2}=\frac{16-d+9\sqrt5}{128}>0 .
$$
The difference for $S=-$ alone is $-1/8$. The matched Lüders reference must multiply the latter difference by one late conditional probability, giving a nonpositive number. Both past histories have full support for each $d$. No terminal setting can repair this difference, even if a different effect is permitted for every $(s,d)$. Exact recovery of the old input by the second controller would remove this particular context collision but would also directly reveal the task label.

## 4. Certified lag-one performance bound after reference optimization

The matched-effect witness alone could be a poorly calibrated Lüders benchmark. The following bound allows the Lüders family to optimize its **early** calibration at the same early bias, and gives it unrestricted terminal POVMs. Keep the centered first drives and write $x=ck$. In the eigenbasis of the common early effect axis let the initial pure ket have diagonal probabilities $w,1-w$ and off-diagonal entry $z$ in its density matrix, with $|z|^2=w(1-w)$. The invariant axis norm is $r_{\rm ax}^2=q(1-ck^2)$. Since
$$
(1\pm ck)^2-r_{\rm ax}^2=c(1\pm k)^2 ,
$$
the signed Lüders branch in that eigenbasis has the closed form
$$
\Delta_s^{\rm L}
=s k\begin{pmatrix}
 c w & \sqrt c\,z\\
 \sqrt c\,\bar z & c(1-w)
\end{pmatrix}.
$$
Its trace is $sck$ and its determinant is $-k^2c(1-c)w(1-w)$. Summing the magnitudes of its two eigenvalues gives
$$
\|\Delta_s^{\rm L}\|_1
=k\sqrt{c^2+4c(1-c)w(1-w)}\le k\sqrt c .
$$
Convexity extends the bound to mixed source-independent initial states. Thus the proof includes any $\beta$, every $\gamma$ attaining the early bias with the prescribed centered drives, and any admissible reference late calibration. With $\kappa=0$ the bound on late bias in the enlarged terminal family is attained by a transverse axis $w=1/2$ and a signed-branch Helstrom decision. At this $c,k$ the required positive $\beta=\pi/2-\arctan(1/2)$ belongs to the published pulse interval. Attainment in the physically tied late reference is unnecessary for the upper-bound comparison.

For the main source, define $\Sigma_s^{\rm L}=B^{\rm L}_{+s}+B^{\rm L}_{-s}$. At a public branch $(s,d)$ the unnormalized signed operator for discriminating $A$ is $(\Delta_s^{\rm L}+\kappa d\,\Sigma_s^{\rm L})/4$. For any terminal POVM, the sum of the absolute signed probabilities is bounded by the operator's trace norm. By the triangle inequality and $\sum_s\operatorname{tr}\Sigma_s^{\rm L}=2$,
$$
b_{\rm L}\le \frac14\sum_{s,d}\|\Delta_s^{\rm L}+\kappa d\Sigma_s^{\rm L}\|_1
\le k\sqrt c+\kappa .
$$
This is a certified upper bound, without a claim of equality at $\kappa>0$. It includes access to $D$ even though $D$ contains evidence about $A$. At $x=1/8$ and $k=1/2$, it yields $b_{\rm L}\le9/32$, or $P^*_{\rm late,L}\le41/64=64.0625\%$. Even allowing the reference to choose any centered first amplitude, $k\sqrt c=\sqrt{kx}\le\sqrt{x}$. The resulting weaker late accuracy cap is about $69.2402\%$ at the same early bias. For a public calibration mixture, condition on its source-independent seed and use concavity of the square root to bound the mean. A freely shifted center of the first waveform or independent input-conditioned early rotations would change the certificate and are outside this symmetric-drive model.

**Phase 02R refinement.** Independently sample a flag that, with probability $\kappa$, sets $D=A$, and otherwise sets $D$ to a fair independent sign. Hide the flag to obtain the original noisy-cue law. Revealing it can only raise the optimized late score. The revealed-source case has bias at most one. The independent case has bias at most $k\sqrt c$. Therefore
$$
b_{\rm L}\le (1-\kappa)k\sqrt c+\kappa=35/128,\qquad
P^*_{\rm late,L}\le 163/256=63.671875\%.
$$
This tightens the guaranteed physical advantage to 6.8688 points at the prescribed drives. It is an upper bound, with exact noisy-cue optimality unresolved. Public seed mixtures require the entire source-cue kernel given the seed to be preserved, since access to its noise could reveal $A$. [Phase 02R certificate](reports/PHASE_02R_MATHEMATICAL_REVIEW.md)

The first output alone has Bayes accuracy $9/16$. The incoming spike does not improve the public Bayes score at this operating point. At fixed angles the signed mass at $(s,d)$, up to the common factor $1/4$, is $sx+\kappa d\,\operatorname{tr}\Sigma_s$. Since $\operatorname{tr}\Sigma_s\le2$ and $2\kappa<x$, its sign is $s$ throughout. Any public calibration mixture still has public score at least its early score.

### Attaining physical witness

At the pulse calibration of Section 3, guess $A=+$ whenever $S=+$ and otherwise guess $A=V$. For $\kappa=0$ this is Bayes for each $d$: $|m_{+,d}|<x$ and $m_{-,d}>x$. The bias for fixed $d$ is $(32-d+9\sqrt5)/128$. The same decisions are Bayes for $\kappa=1/32$. To check, let $\Sigma_{s,v,d}$ be the sum of the two conditional joint masses for $(S,V)$ at fixed $d$. The signed perturbation before the shared factor $1/4$ is $\kappa d\Sigma_{s,v,d}$. At $s=+$ the smallest unperturbed magnitude is greater than $1/128$, since $|m_{+,d}|<7/64$. There $\Sigma_{s,v,d}\le1-r<1/4$, so the perturbation is smaller than $1/128$. At $s=-$ the unperturbed magnitudes exceed $33/128$, while the perturbation is at most $2\kappa$. All decision signs persist.

Under the rule above, increasing the late drive from $-H$ to $H$ raises the mean decision by $2ck$ on the $S=-$ branch and leaves the $S=+$ decision unchanged. Using $\sum_a\Pr(S=-\mid A=a)=1+r$ gives the exact physical bias
$$
b_{\rm P}=\frac{32+9\sqrt5}{128}+\frac{\kappa ck(1+r)}{2}
=\frac{32+9\sqrt5}{128}+\frac{1+r}{512}.
$$
The physical late accuracy is $70.5407\%$ and its improvement over public-only is $14.2907$ percentage points. The optimized reference's improvement over public-only is at most $7.8125$ points at the common drives. The certified late accuracy advantage is at least $6.4782$ points. Even the relaxed first-amplitude cap is strictly below the physical witness, since $b_{\rm P}>25/64>\sqrt{1/8}+1/32$. The strict optimized separation also forbids reproduction of the entire law by changing early or late calibration within these classes. Neither bound is a numerical fit.

## 5. Record-only feedback, classical controls and attribution

- **Record-only feedback.** If $D=S$ on the one delayed input, it reveals no evidence beyond the public early spike. The same calibrated device and rule give physical bias $(33+9\sqrt5)/128$. The reference cap is $k\sqrt c=1/4$, because the terminal control is now a function of $S$. With $D$ independent of the source and fair, the physical bias is $(32+9\sqrt5)/128$ and the same cap applies. These comparisons use the same late drive alphabet, or its reachable subset. The noisy source-bearing input is a meaningful extra information path, but is unnecessary for this obstruction. The source-bearing **first** drive supplies the past label to the physical write. This also explains why the isolated Phase 01 result remains valid: its early polar channel can depend on the public outcome, while here it depends on an old input no longer available to the late controller.
- **Exact matched classical realization.** For the witness both terminal effects are computational-basis diagonal. A classical two-state transition with $T_s[i,j]=|\langle i|K_s|j\rangle|^2$ reproduces the first emitted bit and the first retained populations starting from basis state 0. Using the same kernel at the second drive exactly reproduces the complete two-bin observed law. This is the published boundary-dephased control. It needs one persistent bit, the same edge and timing, and no self-access to $S$ at the second bin. The effect is population writing, so it cannot certify useful coherence.
- **Optimized classical task control.** A fully adjustable one-bit stochastic cell can store $A$ on the first drive and emit $S$ with the exact physical first conditional probabilities, then emit $V=A$. This obeys the same persistent-memory, delayed-input and output budgets and ignores $D$ internally. It gives 100% late accuracy and is optimal. Both controls are causally comparable and are separate from any quantum gate or energy equivalence claim.

**Scope of the classical reduction.** Every pair of centered terminal-drive effects in this calibration family commutes because their difference is scalar. In their common basis, any first instrument admits a one-bit two-bin realization by drawing the first outcome and one basis index from the joint conditional populations, then reading only that index. This allows separate clocked write and read rules. At the witness the input is diagonal in the shared computational basis, so the same modulus-squared kernel realizes both bins. The unit-accuracy task control also uses the clock. A stricter identical clock-free two-state kernel with deterministic reset and the same full early law need not attain it, since its reset row's two nontrivial output laws cannot furnish the deterministic opposite late readouts.

An all-horizon sufficient condition for iterating the population model is $\mathcal D\Phi_{s,h}=\mathcal D\Phi_{s,h}\mathcal D$ at every branch and drive, where $\mathcal D$ dephases in the same basis. Diagonal single-step effects verify this only for the scalar trace. The review gave a three-use counterexample at this witness to the population iteration. The observable $K_-^\dagger|0\rangle\langle0|K_-$ has a nonzero off-diagonal term, so a following unequal diagonal read can detect the reachable earlier coherence. That counterexample concerns this dephased kernel. An alternative one-bit process could still fit the longer joint law. [Phase 02R classical representations and horizon](reports/PHASE_02R_MATHEMATICAL_REVIEW.md)

## 6. Relation to prior theory and learning

Trace-ordered joint probabilities and adjoint pullbacks are standard tools for instruments and quantum Mealy equivalence. State transfer through partial SWAP is an established collision mechanism. The specific calculation here compares a shared driven SQSN pulse family to its Lüders replacement at matched early access. It provides a finite calibrated obstruction, a certified optimized-reference bound and a strictly classical realization of the physical witness. Priority for this combination is unverified. [Reitzner and Bouda on Lüders postprocessing](https://link.springer.com/article/10.1007/s11128-024-04468-w) · [Wang, Liu and Ying on input-output equivalence](https://arxiv.org/abs/1901.02173) · [Monràs and Winter on stochastic realizations](https://arxiv.org/abs/1412.3634) · [Ziman et al. on partial SWAP](https://arxiv.org/abs/quant-ph/0110164) · [Chen, Rajendran and Simeone on local quantum spiking](https://arxiv.org/html/2506.21324v3)

This demonstrates a larger attainable lag-one score at one matched early operating point relative to the defined Lüders reference. It does not characterize the full driven frontier. A learner could approach an existing accessible write or reduce calibration cost, but the certificate gives no convergence, sample or computational efficiency result. Temporally distributed accessibility changed even when the early law was matched. In this fixture a simple classical population mechanism and an optimized classical bit explain or exceed the benefit. It supplies a useful causal control for a subsequent learning-principle study. A quantum-specific learning objective would need independently motivated constraints under which optimized classical and simple fixed physical writes leave meaningful headroom. Endogenous sender dynamics, asymmetric first controls, additional time objectives and realistic costs require separate analysis.

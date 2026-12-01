# Isolated-readout theoretical results

The comparison uses two binary reads of a single continuing memory. It is an exact population calculation for joint writes. The [research specification](RESEARCH_SPEC.md) fixes the causal and physical interface. Section 2 reconstructs the Phase 00R classical result. Sections 3–5 give the Phase 01 proof for independently calibrated strengths, including the symmetric null as a special case. Section 6 records its relation to known results. The [independent mathematical review](reports/PHASE_01R_MATHEMATICAL_REVIEW.md) verified these claims and supplied the extensions consolidated here. The [driven model](DRIVEN_INSTRUMENT_THEORY.md) uses a different causal contract.

## 1. Scores and main results

The source signs $A,B,C$ are independent and fair. $S$ is the committed early spike for guessing $A$. After $S$, an independent query $j$ asks for $D_j=B$ or $C$ with equal probability. $V$ is the sole late readout bit. All observers may use source-independent public randomness $R$. Let $P_{\rm early}$ be Bayes accuracy from $(S,R)$, $P_{{\rm late},j}$ from $(S,V,R)$, and $P_{{\rm public},j}$ from $(S,R)$ for the same known query. Define
$$
x=2P_{\rm early}-1,\qquad
g_j=2(P_{{\rm late},j}-P_{{\rm public},j}),\qquad
g=(g_B+g_C)/2 .
$$
A public-only reset replaces private memory and regenerates the late bit. It has the public Bayes value because its new bit is conditionally independent of the source given $(S,R,j)$. A decoder frozen from intact trials need not attain that value. Fixed early effects and a fixed write ensemble fix $x$. An early improvement therefore requires changing the write or effects, or improving a suboptimal decoder. The exact probability observer is a privileged diagnostic outside the resource contract.

| Family | Exact maximum of $g$ at early bias $x$ |
| --- | --- |
| Optimized one-bit classical memory | $(1-x)/2$, $0\le x\le1$ |
| Optimized two-bit classical memory | $1-x/2$, $0\le x\le1$ |
| One qubit, fixed early strength $\eta>0$ and common late strength $\nu$ | $\nu\sqrt{(1-\eta^2)(1-x^2/\eta^2)/2}$, $0\le x\le\eta$ |
| One qubit, tied strengths $\nu=\eta$, optimize shared strength | $(1-x^2)/(2\sqrt2)$, $\eta^2=(1+x^2)/2$ |
| One qubit, calibrated projective late read $\nu=1$, optimize early strength | $(1-x)/\sqrt2$, $\eta^2=x$ |

The quantum bounds allow every outcome-conditioned qubit channel between the reads and are attained with the Lüders instrument alone. The displayed scores are biased units. A change of $g$ by 0.1 corresponds to five percentage points of incremental late accuracy.

## 2. Exact classical frontiers

The writer may use any stochastic encoder of one persistent bit $M$. The early transition may jointly produce $S$ and a new private bit, and the late transition may know $S,j,R$ and return any binary function or stochastic read of that state. Condition on $R=r$. For a fair sign $D$ and any binary observation $H$, its Bayes success bias is $|\mathbb E[DH\mid r]|$. This follows by summing the two absolute signed masses and using $\mathbb E[D\mid r]=0$.

Set $d=|\mathbb E[S\mid M=+1,r]-\mathbb E[S\mid M=-1,r]|/2$. Because $S$ is conditionally independent of the source given $(M,r)$, the bias of $S$ about any sign is $d$ times the bias of $M$. In particular $x_r\le d$. For the two late signs the mean bias in $M$ obeys
$$
\ell_r=\tfrac12\bigl(|\mathbb E[BM\mid r]|+|\mathbb E[CM\mid r]|\bigr)
\le \tfrac12\mathbb E[|B+C|\mid r]=\tfrac12.
$$
The inequality follows by choosing signs of the correlations and using $|M|=1$ and independence of the two fair labels. The full late observation cannot be more informative about either source sign than $M$ under the causal cut. Its mean bias is at most $\ell_r$, whereas the public bias is $d\ell_r$. Consequently $x_r+2g_r\le d+2(1-d)\ell_r\le1$. Averaging over $R$ gives the necessity claim.

The complete classical region for the nonnegative scores is $x+g_B+g_C\le1$. To attain a point use a public selector with probabilities $(x,g_B,g_C,1-x-g_B-g_C)$. In the first mode write and emit $A$, then emit an irrelevant fair bit. In the next two modes write the selected late sign, make $S$ independent and read the bit as $V$. The last mode emits independent fair bits. Each late query has public accuracy $1/2$ and intact accuracy $(1+g_j)/2$. Splitting the late budget equally gives the mean frontier with equal query performance and balanced ports. The public selector is available to the baseline decoder. This attaining construction depends on having that selector.

**Exact two-bit mean frontier.** In a public fraction $x$ of trials store $A$ and one uniformly chosen late sign and emit $A$. Otherwise store $B,C$ and emit an independent fair bit. Read the queried sign when stored, and otherwise guess independently. Both queries give $P_{{\rm public},j}=1/2$ and incremental bias $1-x/2$.

Conversely, a two-bit cut offers at most four states $M$. Condition on the public seed and assign each memory state its three coordinatewise optimal guesses. These are at most four reconstruction triples. At least four of the eight equiprobable inputs have Hamming distance at least one from every reconstruction, regardless of any writer randomization. Therefore the mean total number of wrong signs is at least $1/2$, equivalently $b_A(M)+b_B(M)+b_C(M)\le2$. By data processing the early and intact late biases are bounded by the corresponding cut biases. Subtracting nonnegative public biases and averaging over any public seed gives $x+2g\le2$. The construction saturates it. At $x=1/2$ it attains $87.50\%$ intact for each query, against public accuracy $50\%$. It strictly dominates the sharp-late qubit throughout this task's range.

The frontier scores the *increment* over public accuracy. A single bit storing and reporting $\operatorname{majority}(A,B,C)$ reaches 75% early and 75% absolute late accuracy with $g=0$. It is already public. Comparisons of the absolute late accuracies of frontier constructions require their stated public baselines.

## 3. Quantum upper bound with any fixed-effect state update

Write a preparation as $\rho=(I+\boldsymbol r\cdot\boldsymbol\sigma)/2$ with $\|\boldsymbol r\|\le1$. Use $E_s=(I+s\eta Z)/2$ and $K_s=\sqrt{E_s}$. Every instrument with these effects has branches $\Phi_s(K_s\rho K_s)$ for CPTP maps $\Phi_s$. For a general Kraus operator $L_{s,k}$, factor it as $(L_{s,k}E_s^{-1/2})K_s$ on the effect support. The new operators are trace preserving there. A measure-and-prepare completion on its orthogonal complement extends the map. The channel may depend on $s$ and public calibration data before the query. The allowed physical terminal observables are fixed to $\nu X$ and $\nu Y$. Their pullbacks through $\Phi_s$ satisfy $\|O_{s,j}\|_\infty\le\nu$. This follows from positivity and unitality of the adjoint. The proof below allows any Hermitian $O_{s,j}$ with that norm cap, including independently chosen ones as a relaxation.

Condition on the public seed. Set $\boldsymbol m_D=\mathbb E[D\boldsymbol r]$ for each fair sign $D$, $k=\sqrt{1-\eta^2}$ and $B_{s,D}=K_s(\boldsymbol m_D\cdot\boldsymbol\sigma/2)K_s$. Direct multiplication gives
$$
B_{s,D}=\tfrac14\bigl[s\eta m_{D,z}I+k(m_{D,x}X+m_{D,y}Y)+m_{D,z}Z\bigr].
$$
Let $t_{s,D}=\operatorname{tr}B_{s,D}$ and $l_{s,D}=\operatorname{tr}(O_{s,j}B_{s,D})$. The signed joint masses for $(S,V)=(s,v)$ are $(t_{s,D}+v l_{s,D})/2$. Summing their absolute values gives an intact bias of $\sum_s\max(|t_{s,D}|,|l_{s,D}|)$, since $(|t+l|+|t-l|)/2=\max(|t|,|l|)$. The public bias is $\sum_s|t_{s,D}|$. Therefore
$$
g_j=\sum_s\bigl(|l_{s,D}|-|t_{s,D}|\bigr)_+,\qquad D=D_j .
$$
No normalized conditional state is needed, including when one branch has zero probability.

The eigenvalues of $B_{s,D}$ are $(s\eta m_{D,z}\pm\sqrt{k^2\|\boldsymbol m_D\|^2+\eta^2m_{D,z}^2})/4$. Hence its trace norm is half the radical and $|t_{s,D}|=\eta|m_{D,z}|/2$. Trace–operator norm duality and the triangle inequality give
$$
\begin{aligned}
2(|l_{s,D}|-|t_{s,D}|)
&\le \nu\sqrt{k^2\|\boldsymbol m_D\|^2+\eta^2m_{D,z}^2}-\eta|m_{D,z}|\\
&\le \nu k\|\boldsymbol m_D\|-(1-\nu)\eta|m_{D,z}|\\
&\le \nu k\|\boldsymbol m_D\| .
\end{aligned}
$$
The final upper bound is nonnegative, so it also bounds twice the positive part. Summing the two branches gives $g_j\le\nu k\|\boldsymbol m_{D_j}\|$. The source signs are orthonormal functions under the source law. Bessel's inequality applied to each Bloch component gives $\sum_{D=A,B,C}\|\boldsymbol m_D\|^2\le\mathbb E\|\boldsymbol r\|^2\le1$. Since $x=\eta|m_{A,z}|$, we obtain
$$
\left(\frac{x}{\eta}\right)^2+
\left(\frac{g_B}{\nu k}\right)^2+
\left(\frac{g_C}{\nu k}\right)^2\le1 .
$$
This is stated for positive denominators. If $\eta=0$, $x=0$ and the early term is dropped. If $\nu k=0$, both increments vanish. The region in the nonnegative orthant is convex, so the same bound holds after averaging conditional Bayes scores over a public seed at fixed calibration. The proof uses only the terminal norm cap, so a predetermined alternative late strength for each axis would scale the corresponding term by its own $\nu_j$. The primary experiment in algebra uses one common late setting.

## 4. Exact feasibility, calibration and separation

Every point in this ellipsoid is attainable with the simple write
$$
\boldsymbol r = \frac{g_B}{\nu k}\,B\,\hat{\boldsymbol x}
+\frac{g_C}{\nu k}\,C\,\hat{\boldsymbol y}
+\frac{x}{\eta}\,A\,\hat{\boldsymbol z},
$$
with zero-denominator coordinates handled as above. Use $\Phi_s$ equal to the identity. Write $r_j=r_x$ or $r_y$ according to the query. The complete law is
$$
p(s,v\mid A,B,C,j)=\tfrac14(1+s\eta r_z+v\nu k r_j).
$$
Both ports are marginally balanced. $S$ is independent of the two late labels. $V$ alone attains the intact Bayes value given the query, so $P_{{\rm public},j}=1/2$ and $P_{{\rm late},j}=(1+g_j)/2$ for this construction. The mean frontier takes $g_B=g_C$. The theorem characterizes $(x,g_B,g_C)$. Additional requirements on absolute late accuracy above the attained values would define a different frontier.

- **Fixed strengths.** A necessary and sufficient condition is the ellipsoid with $0\le\eta,\nu\le1$ and $g_j\ge0$. For $\eta=0$ the late mean optimum is $\nu/\sqrt2$ at $x=0$. At $\eta=1$ each early branch is rank one and the residual late score vanishes. At $\nu=0$ the last bit is fair. With equal strengths fixed, take $\nu=\eta$. Optimizing then maximizes $(1-\eta^2)(\eta^2-x^2)$ at $\eta^2=(1+x^2)/2$. This recovers the symmetric frontier and its null for arbitrary updates. It exceeds the one-bit classical boundary only for $\sqrt2-1<x<1$.
- **Projective terminal read.** At fixed $\nu=1$ and tunable early strength, put $u=\eta^2$. The squared mean objective is proportional to $(1-u)(1-x^2/u)=1+x^2-u-x^2/u$, maximized at $u=x$ and evaluated by continuity at $x=0$. For $0<x<1$ the optimizing early read is strictly weaker than the late read. The $x=1$ endpoint belongs to the closure of the strictly asymmetric class and to the class allowing equal strengths. A restricted interval of allowed $u$ uses the feasible value nearest to $x$ after clipping to the interval intersected with $[x^2,1]$. For any fixed calibrated $\nu$, use the same rule and multiply the optimum by $\nu$. If late strength must be at least early strength, also intersect with $[0,\nu^2]$. A strict endpoint may give a supremum. Because the sharp-late envelope is a line and the tied envelope is concave, public mixing across whole calibration modes does not raise either optimized envelope.
- **Quantum–classical comparison.** The sharp-late qubit has $g=(1-x)/\sqrt2>(1-x)/2$ for $x<1$. For example at $x=1/2$ each query has late success $1/2+1/(4\sqrt2)$ with a public baseline of $1/2$. The exact one-bit classical frontier at that operating point has late success $5/8$ when attained with the same public baseline. For a fixed pair of strengths and $\eta>0$, the strict separation condition is $2\nu^2(1-\eta^2)(1-x^2/\eta^2)>(1-x)^2$ on the feasible interval. With freely tunable early strength at fixed $\nu$, the unconstrained optimized envelope is $\nu(1-x)/\sqrt2$ and beats the one-bit line exactly when $\nu>1/\sqrt2$ and $x<1$. The comparison allows full stochastic classical transitions and equal logical storage cardinality, timing and outputs. It makes no hardware cost or learning-efficiency claim.

## 5. Attribution and limits of the null

**Fixed-write improvement can occur.** Freeze a commuting write with $r_z=aA+b(B+C)$ and $a,b>0$, $a+2b\le1$. The simple Lüders baseline with the fixed $X,Y$ terminal axes has zero incremental late score. Rotate $Z$ after the early read onto $(X+Y)/\sqrt2$ using the same unitary in both branches. For each query the public bias is $\eta b$ and the intact bias is $\max(\eta b,\nu b/\sqrt2)$. The gain is strictly positive if $\nu>\sqrt2\,\eta$. This comparison holds the early law and write fixed and works even for a commuting ensemble. It illustrates readout alignment. The effect does not require an outcome-conditioned gate, and it vanishes as a frontier claim once each family may optimize its write. The theorem does not preclude useful updates for an externally fixed or causal write family.

**Free final measurement is a different issue.** Letting each final POVM depend arbitrarily on $s,j$ reproduces all fixed-effect first-stage channels by taking the adjoint pullback. With the declared common hardware and fixed query controls that reparameterization need not be admissible. The norm proof nevertheless establishes equality of optimized scores even for the enlarged class with the same readout contrast. Thus a change observed with frozen operations and a benefit on the optimized frontier are different claims. With one known final binary query a single joint POVM can sample both answers early. With arbitrary source access after the first read, the no-bypass bound also fails.

**Adaptive isolated continuation.** Fix the early outcome, public seed and independent query. If all subsequent operations start only from this memory and fresh source-independent ancillas, the complete tree of later measurements and feedback defines a POVM $\{F_h\}$ on the early branch input, where $h$ is a future record. Pulling back the identity along each leaf gives its effect, and the effects sum to $I$. Any final binary decision $d(h)$ has signed observable $\sum_h d(h)F_h$ between $-I$ and $I$. Choosing the Bayes decision for this context preserves the record's decision accuracy. The sharp-late proof with $\nu=1$ therefore bounds this entire adaptive continuation. It does not bound it by a weaker single-read $\nu<1$ or characterize jointly committed intermediate outputs. An independent later control can be included if it adds no information about the requested target. A later source-bearing input or a channel indexed by an unavailable old **early drive** needs a different reduction. No extra source copy or source-bearing ancillary system is allowed in the isolated result.

**Other isolated calibrations verified in Phase 01R.** Unequal independent query weights $w,1-w$ change the factor $1/\sqrt2$ for the maximal weighted residual at fixed $x$ to $\sqrt{w^2+(1-w)^2}$, by supporting the same per-query ellipse. A biased first effect pair $E_s=[(1+sh)I+s\eta Z]/2$ with $|h|+\eta\le1$ cannot improve the optimal sharp-late line. Its signed branch trace is unchanged by $h$ for a fair label. The determinant bound replaces $k$ on branch $s$ by $\sqrt{(1+sh)^2-\eta^2}$. Concavity of $z\mapsto\sqrt{z^2-\eta^2}$ makes the mean branch factor no larger than $\sqrt{1-\eta^2}$. Unbiased effects attain the existing bound. [Independent verification and assumptions](reports/PHASE_01R_MATHEMATICAL_REVIEW.md)

**Transfer conditions.** Three orthogonal source characters, independent query timing, a joint unconstrained write, one continuing finite-dimensional memory, two reads, qubit effects with the stated sharpness, and residual Bayes accuracy are substantive assumptions. The proof can survive more permissive late measurement choices within the norm cap. It neither models recurrent updates nor optimizes a conditional log-loss or information objective. A staging constraint, different loss, hardware noise or a richer task can change the question. None was introduced after seeing this null.

## 6. Literature relationship and scientific decision

- The one-bit late-only bias $1/2$ and the qubit late-only bias $1/\sqrt2$ are the standard two-bit random access results. At fixed calibrations the achievable ellipsoid is the weighted orthogonal Pauli geometry applied to the attenuated observables. The optimized sharp-late frontier is exactly the segment between perfect early access and the ordinary late-only code. The weak-read interior strategy realizes the same score boundary without per-run switching between endpoint strategies. [Biased random access codes](https://journals.aps.org/pra/abstract/10.1103/PhysRevA.108.042608) · [General random access bounds](https://quantum-journal.org/papers/q-2025-02-25-1643/) · [Joint measurement of three qubit observables](https://arxiv.org/abs/1312.6470)
- Sequential $2\to1$ codes already give early/late trade-offs and instrument tests. Mohan et al. average over the earlier result for the late observer. Pang et al. treat the unsharp sequential $3\to1$ case. The publisher abstract verifies topic overlap; the full protocol was unavailable for checking exact equivalence. The adjoint reduction is standard instrument theory. The Phase 01 contribution is the conditional Bayes-increment bound and its saturation for this specified public-transcript score with independently calibrated strengths. Priority for the bound is unverified. [Mohan et al.](https://arxiv.org/html/1905.06726v2) · [Pang et al.](https://opg.optica.org/col/abstract.cfm?uri=col-19-11-112701) · [Lüders postprocessing](https://link.springer.com/article/10.1007/s11128-024-04468-w)

The one-qubit model can beat the one-bit classical comparator. State-update optimization cannot improve the already optimized quantum boundary for this contract. Whether a hardware-constrained learner can approach that boundary from limited observations is untested. Learning a write, calibrating a detector or improving sample efficiency could still matter in another study, but those goals require a separate question, a specified observation budget, and a simple calibrated reference with headroom. This phase found no substantive research gap for advancing the proposed learned state-update direction.

**What can be estimated without a memory oracle.** For a fixed policy and known target signs, joint signed masses use only labels, queries and committed output bits. For a fixed public seed, or if decoding excludes a public seed, the ten signed means give the following union bound. If every required stratum contains at least $n$ independent trials, the probability any coordinate differs by more than $\epsilon$ is at most $20e^{-n\epsilon^2/2}$, conditional on counts. The resulting errors are at most $2\epsilon$ in $x$ and $8\epsilon$ in each $g_j$.

With seed-dependent decoding, take absolute signed masses and compute scores within each seed mode *before* averaging. For example, a fair public sign $R$ and $S=RA$ give exact early bias one with access to $R$ and pooled bias zero. With $K$ known finite public modes of known weights and adequate independent counts in every required mode/query stratum, the union bound becomes $20K e^{-n\epsilon^2/2}$ and the same score-error bounds follow after weighting. Unknown weights add an estimation term. Arbitrary continuous public context needs additional assumptions. This scores a fixed policy. It yields neither gradients of hidden states nor an efficient policy search. [Phase 01R finite-sample qualification](reports/PHASE_01R_MATHEMATICAL_REVIEW.md)

# Adaptive terminal readout for a frozen SQSN carrier

## Causal interface

The Phase 04B task uses two reciprocally connected spiking cells. A fair private sign $A$ arrives at the sender as $A,-A$ in bins 0 and 1, then the sender drive vanishes. The receiver's fresh fair cue $Q$, independent of $A$ and of the preterminal trajectory, arrives at the terminal bin. There are $T=4$ or $5$ bins, corresponding to delays two or three after the second sender drive. The receiver has one persistent qubit (one persistent bit in the population or classical implementation) and the last incoming sender spike $s\in\{0,1\}$, which is already delivered over the native edge. Each cell uses a fresh pointer for its quantum emission. The unchanged prefix emits one outcome per cell and bin. The task scores only the terminal receiver spike $V$ against $1\{A=Q\}$. The scorer uses the target for evaluation. The receiver gets neither the label $A$ nor an additional trajectory or probability readout. [Phase 04B interface and certificate](MEASUREMENT_CONSTRAINED_LEARNING.md)

Freeze all gates before the terminal bin, including the recurrent routing. Write $\rho_{a,s}$ for the subnormalized memory averaged over prefixes with $S=s$, conditional on $A=a$. Thus $\operatorname{tr}\rho_{a,s}=P(S=s\mid A=a)$ and $\sum_s\operatorname{tr}\rho_{a,s}=1$. Set
$$
\Delta_s=\rho_{+,s}-\rho_{-,s}=(\tau_s I+\boldsymbol d_s\cdot\boldsymbol\sigma)/2 .
$$
For any terminal effect $E_{q,s}$ for spike 1, $P(A=a,Q=q,S=s,V=1)=\operatorname{tr}(E_{q,s}\rho_{a,s})/4$. Replace $E_{q,s}$ by $I-E_{q,s}$ for spike 0. Summing the correct joint masses gives
$$
P_{\rm score}=\tfrac12+\tfrac14\sum_s\operatorname{tr}[(E_{+,s}-E_{-,s})\Delta_s]. \tag{1}
$$
This is the expected accuracy of one actual binary outcome. Repeated measurements and thresholds on exact probabilities play no role in the operational score.

## Pointer instrument

Use the existing two-qubit gate $U_\gamma=\exp(-i\gamma\,\mathrm{SWAP})$. Prepare the pointer $|p\rangle=R_x(\varphi)|0\rangle$ and rotate the memory by $W$ before applying $U_\gamma$. Let $c=\cos^2\gamma$, $k=\sin^2\gamma$ and $\lambda=\sin\gamma\cos\gamma$. Projecting the pointer onto $|v\rangle$ gives
$$
K_v=(\cos\gamma\,\langle v|p\rangle I-i\sin\gamma\,|p\rangle\langle v|)W,
\qquad
\mathcal I_v(\rho)=K_v\rho K_v^\dagger .
$$
The single Kraus representation is completely positive on every joint extension. The pointer basis resolves the identity and $U_\gamma$, $W$ are unitary, so $\sum_vK_v^\dagger K_v=I$. Direct multiplication at $v=1$ gives the effect
$$
E_1=\tfrac12 W^\dagger\big[(1-c\cos\varphi)I+\lambda\sin\varphi\,X-kZ\big]W,
\qquad E_0=I-E_1. \tag{2}
$$
These operations define an instrument for each supplied pair $(q,s)$, and the choice of pair uses only the native input wire and the fresh cue. The postmeasurement memory is discarded after the decision. In the boundary-dephased model, dephasing after $K_v$ leaves its trace unchanged, and the preterminal populations give diagonal $\rho_{a,s}$.

### Native readout and terminal-only optimization

The native head fixes $W=R_y(\beta)$ and $\gamma$ across all contexts, $|\beta|,\gamma\in(\pi/8,3\pi/8)$ with a fixed seed-specific sign for $\beta$. Its pointer angle is $\varphi_{q,s}=\tfrac\pi2[1+\tanh(b+gq+ws)]$ with $|b|<1$, $|g|<1.8$, $|w|<1.5$. [Phase 04B proof](MEASUREMENT_CONSTRAINED_LEARNING.md) gives the global native upper bound $P\le\tfrac12+\cos(\pi/8)/4=0.7309698831\ldots$ for any cue-independent prefix. The estimate is an upper bound whose tightness remains open. Giving the native head independent terminal-only calibration preserves its local pulse restrictions while relaxing weight tying to earlier bins.

For fixed $(b,g,w)$, define
$$
A_0=\sum_s\tau_s(\cos\varphi_{-,s}-\cos\varphi_{+,s}),\qquad
(B_x,B_z)=\sum_s(d_{s,x},d_{s,z})(\sin\varphi_{+,s}-\sin\varphi_{-,s}).
$$
Equation (1) becomes $\tfrac12+[c A_0+\lambda(B_x\cos\beta+B_z\sin\beta)]/8$. Maximize the plane projection in $\beta$ by testing the endpoints of its closed signed interval and any in-range maximizing angle. If $B_*$ denotes the maximum, optimize $\gamma$ by maximizing $A_0\cos 2\gamma+B_*\sin 2\gamma$ on the doubled interval. Because $\lambda>0$, the order of these two eliminations loses no generality. This leaves a three-variable compact supremum after taking the closure. The archived numerical retuning uses a deterministic $13^3$ grid and the eight best starts for coordinate refinement, with near-endpoint finite settings. Its scores are achievable lower bounds on the native supremum. The global analytic certificate is the upper bound used in the scientific comparison.

### Programmable partial-SWAP bases

Choose $\varphi=\pi/2$ and the fixed interior coupling $\gamma_\star=3\pi/8-\pi/100$. At this operating point (2) is unbiased, with
$$
E_1=\tfrac12[I+\eta W^\dagger(\cos\gamma_\star X-\sin\gamma_\star Z)W],\qquad
\eta=\sin\gamma_\star .
$$
A programmable $W_{q,s}$ can map the unit observable in parentheses to $q\boldsymbol n_s\cdot\boldsymbol\sigma$. A single programmable $R_y$ suffices for any $XZ$ axis. Full orientation uses one arbitrary one-qubit rotation, or at most three elementary axis rotations. By maximizing (1), these two families attain exactly
$$
P_{XZ}=\tfrac12+\tfrac\eta4\sum_s\sqrt{d_{s,x}^2+d_{s,z}^2},\qquad
P_{XYZ}=\tfrac12+\tfrac\eta4\sum_s\|\boldsymbol d_s\|.
$$
For a basis controlled only by $Q$, replace each sum of norms by the corresponding norm of the sum of block vectors. If a projected vector vanishes the choice of axis is immaterial. With the basis aligned optimally at each $\gamma$ and $\varphi=\pi/2$, the scores increase monotonically with $\gamma$ and have their native-range supremum at $3\pi/8$. The $XYZ$ intervention at the chosen interior angle beats the native certificate exactly when $\eta\sum_s\|\boldsymbol d_s\|>\cos(\pi/8)$. The same criterion with projected vectors holds for the real-plane family. The sequence changes the terminal gate controls, keeping the native partial-SWAP coupling range and two-qubit interaction. For each $s$ the two cue settings give opposite orientations of a single axis. A controller allowed to invert the raw shot can equivalently place the cue dependence in that local Boolean step.

### Implementing the conditional Helstrom rule

For each block the maximum in (1) is $\|\Delta_s\|_1=\max(|\tau_s|,\|\boldsymbol d_s\|)$. Indeed $-I\le E_{+,s}-E_{-,s}\le I$ and equality is attained by a spectral sign of $\Delta_s$. The two eigenvalues are $(\tau_s\pm\|\boldsymbol d_s\|)/2$. This is binary minimum-error discrimination with an observed classical flag, followed by relabelling using the cue. [Helstrom](https://ntrs.nasa.gov/citations/19690016211)

The following gate construction attains the bound using the same terminal pointer.

- If $|\tau_s|\ge\|\boldsymbol d_s\|$, one decision is optimal for the entire context. Bypass the interaction and prepare the pointer in $|1\rangle$ when $q\tau_s>0$, otherwise $|0\rangle$. Its computational measurement emits the decision. Either output is valid for the zero block.
- If $|\tau_s|<\|\boldsymbol d_s\|$, set $\gamma=\pi/2$, a full SWAP up to phase. Rotate the memory so the positive eigenspace of $q\Delta_s$ maps to $|1\rangle$, then measure the pointer after transferring the memory. The effect is the positive projector of $q\Delta_s$.

This reaches $P_{\rm free}$ in the ideal gate model. Full SWAP and bypass invoke couplings beyond the original terminal calibration range. A device that can already rotate and directly measure the memory can implement the projective branch without SWAP via that path, with its own measurement and reset requirements. No access to such a path is assumed here.

## Matched controls and when coherence matters

- **Last-spike control.** Access only $(Q,s)$ at the same terminal instant. Choose $\hat A(s)$ as the more likely label given $s$ and emit $1\{\hat A(s)=Q\}$. Its score $P_s=\tfrac12+\sum_s|\tau_s|/4$ is the best possible with that access. It equals $P_{\rm free}$ if and only if every block is semidefinite. Fit two majority bits offline. On the quantum emitter the pointer-bypass branch implements this rule with one binary measurement. The classical receiver may transmit the same deterministic decision directly over its existing output port.
- **Population control.** A classical receiver with its private bit $m$ reads $(s,m)$ and uses the same Bayes rule. For a terminally dephased copy of a coherent carrier or for a separately frozen dephased or classical prefix, this gives $P_Z=\tfrac12+\sum_s\max(|\tau_s|,|d_{s,z}|)/4$. Implement via a local bit read or a computational-basis memory probe and terminal routing. It equals $P_{\rm free}$ for a diagonal carrier. A strict $P_{\rm free}-P_Z$ on a coherent carrier quantifies value of off-diagonal information *at that cut*. It says nothing about whether coherence was necessary upstream to generate the existing populations or spikes.
- **Fixed-axis quantum control.** Measure a single common projective axis $\boldsymbol n$ in all contexts. A local controller bases the output on $(s,Q)$ and can keep, invert or ignore that result before emitting. Its exact optimum is
  $$
  P_{\rm common}=\tfrac12+\tfrac14\max_{\|\boldsymbol n\|=1}\sum_s\max(|\tau_s|,|\boldsymbol d_s\cdot\boldsymbol n|).
  $$
  The maximum is the largest of $|\tau_0|+|\tau_1|$, $|\tau_0|+\|\boldsymbol d_1\|$, $\|\boldsymbol d_0\|+|\tau_1|$, and $\|\boldsymbol d_0\pm\boldsymbol d_1\|$. Expand the max over ignore/keep/invert choices before optimizing the linear projection in $\boldsymbol n$. Equality with the fully programmable projective score holds exactly when all strictly indefinite blocks share a collinear axis, including when there are zero or one such blocks. Otherwise equality would require simultaneous absolute projection of each active vector to its full norm, which is impossible. Signs or noncommutation between axes of semidefinite blocks have no decision value.
- **Fixed native-range quantum basis and Boolean control.** At the same $\varphi=\pi/2,\gamma_\star$ as the programmable bases, restrict the axis to $R_y(\beta)^\dagger(\cos\gamma_\star X-\sin\gamma_\star Z)R_y(\beta)$ with the original signed $\beta$ interval. Apply the same keep/invert/ignore rule. The formula in the preceding bullet applies with $\eta|\boldsymbol d_s\cdot\boldsymbol n|$ inside the max and the restricted domain. Enumerating nine branch choices leaves a sinusoid in $\beta$, solved by endpoints and stationary angle. Endpoint values are evaluated within $10^{-10}$ radians of the finite native domain. With a keep/invert branch, relabelling the raw pointer bit can be done locally after measuring or by flipping the pointer before measuring. The ignore branch can emit the deterministic pointer decision. The added operation is Boolean context control or pointer programming, charged to the controller.

## Resources and calibration

| Terminal head | Persistent receiver state and pointer | Ideal logical gates before one binary measurement | Context and calibrated freedom |
| --- | --- | --- | --- |
| Archived or retuned native | One memory qubit, one prepared or reset pointer | One $R_y$ and one pointer $R_x$ in parallel, then one partial SWAP | $(s,Q)$ enter one affine drive. Five real controls per local head. Terminal-only reoptimization unties the five from earlier bins. |
| Programmable $XZ$ | Same | One $R_y$ and one fixed pointer $R_x$ in parallel, same partial SWAP | Two basis angles indexed by $s$, antipodal cue choices derived from them, one fixed coupling and pointer setting. Broader $R_y$ range and a context-to-pulse table. |
| Programmable $XYZ$ | Same | One arbitrary memory rotation and fixed pointer $R_x$, same partial SWAP | Two orientation degrees of freedom per $s$. Up to three serial native-axis unitary factors for the memory in place of one $R_y$. |
| Projective or constant Helstrom | Same, pointer prepared for each run | Projective branch uses one memory rotation then full SWAP. Constant branch needs at most one pointer $X$ and no two-qubit gate. | Context selects branch, orientation and output polarity. Full SWAP and bypass require different coupling settings or switchable gates. |
| Last-spike decision | No new memory. A quantum emitter can reuse the same pointer. | Local Boolean decision and optional pointer $X$, then pointer measurement if physically emitting via the pointer | Two majority bits, equality with the cue, no memory probe. |
| Population or classical bit decision | Same one-bit receiver memory and input wires, or one memory qubit and the above pointer for a terminal $Z$ probe | One local bit read if used and a Boolean output. One externally emitted bit. | Four possible decision bits for $(s,m)$ and a cue equality. |

The sender, recurrent prefix gate/measurement/reset budgets and edge traffic are identical within each carrier comparison. The receiver sees one incoming edge event and one fresh cue in all arms. There is no label-selected branch, history buffer, persistent ancillary state or additional inter-cell message. Fixed configuration bits and trigonometric lookup are controller resources. Classical implementations can use their own binary circuit without imitating coherent pulses. Each quantum terminal port uses one pointer reset or initialization, one measurement and no conditional resampling. Logical depths are two layers plus measurement for the native and $XZ$ heads, and at most four plus measurement for an Euler implementation of $XYZ$. Full SWAP has a standard three-CNOT decomposition. Partial SWAP costs, pulse bandwidth, feedback latency and reset fidelity depend on the device and were not measured. In particular pulse count parity does not certify timing or energy parity.

The experiment computes all settings by privileged **offline** prefix enumeration on known frozen model instances. A physical calibration can instead replay labelled source episodes, record $s$, and estimate $\tau_s$ by counts. For $d_{s,j}$, use an independent set of episodes with a known $\sigma_j$ probe and estimate the difference of the two conditional averages of $1\{S=s\}$ times the probe's sign. Each such episode spends its usual prefix, one terminal probe, one fresh pointer if needed and one labelled episode per basis setting. The real-plane head uses $X,Z$ probes, the full basis head uses $X,Y,Z$, the population head uses $Z$ and the last-spike head uses only counts. Rare contexts need no conditional resampling in this weighted estimator. With $n$ independent episodes per label per Pauli setting, each conditional mean has tail at most $2e^{-n\epsilon^2/2}$ for absolute error $\epsilon$. A union bound over 12 means for all three axes and both incoming values gives simultaneous coordinate error at most $2\epsilon$ with probability at least $1-24e^{-n\epsilon^2/2}$. For arbitrary unit-axis calibration, the regret of the estimated unsharp orientations is bounded by $\eta\sum_s\|\widehat{\boldsymbol d}_s-\boldsymbol d_s\|/2$ by comparing the true and estimated dot-product maximizers. These are ideal sampling bounds. They assume known probe calibration and independent shots and do not include pulse or drift error. No hardware calibration or experimental sample-efficiency comparison was performed.

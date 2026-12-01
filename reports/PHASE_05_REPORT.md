# Phase 05 — Physically admissible cue-conditioned readout

**30 November 2026 · Exploratory scientific decision gate**

The certified native SQSN ceiling is a restriction of the terminal control law. A cue- and spike-conditioned unitary with the original partial-SWAP gate beats it on the frozen witness, using the existing pointer and one emitted bit. The strongest result is simpler. The decision can be emitted from the last incoming spike and the cue alone, reaching the entire 88.25% analytical benchmark on that carrier. No coherent memory read is needed there. [Instrument and proofs](../ADAPTIVE_READOUT_THEORY.md)

## Frozen witness

All scores in this table are exact population expectations of a single binary decision, evaluated numerically by finite prefix enumeration. The coherent witness is the archived delay-two alternate-start BFGS carrier (seed 3). Retuning the terminal head leaves every earlier update and edge spike law unchanged.

| Terminal decision | Expected accuracy |
| --- | ---: |
| Archived native head | 64.24% |
| Independently retuned terminal head within original local pulse constraints | 64.34% |
| Certified native upper bound across carriers | 73.10% |
| Cue-only arbitrary basis, partial SWAP | 54.17% |
| Cue- and spike-controlled real-plane basis, partial SWAP | 69.88% |
| Cue- and spike-controlled arbitrary basis, partial SWAP | **77.31%** |
| Optimized classical decision from the last incoming spike and cue | **88.25%** |
| Optimized computational-basis, common-projective or full contextual head | **88.25%** |
| Exact conditional Helstrom circuit using the existing pointer | **88.25%** |

The partial-SWAP arbitrary basis exceeds the native certificate by **4.22 percentage points** and trails the exact relaxation by **10.94 points**. The exact circuit closes that entire gap. On the witness both signed state blocks are semidefinite. Their traces are approximately $+0.7650$ and $-0.7650$, with Bloch lengths about $0.5811$ and $0.6176$. Since neither conditional optimal label depends on the receiver state, the exact physical circuit takes only its pointer-bypass branches. Equivalently an ordinary local Boolean rule emits the decision on the existing spike port. Its inputs are already physically present before the decision, although the native head lacks that controller. The native retuning is an attained lower bound on the terminal optimum. The independently derived 73.10% upper bound suffices for the separation and could be loose.

The archived **84.94%** classical figure is the best attained expected native classical score at delay two, reached by a different carrier. Its original held-out sampled score was **85.64%**, and an optimized local Bayes readout raises its exact expected score to **87.83%** on the same frozen classical carrier. These values are attainable reference points for a specific upstream GLM family. They give no bound for a fully optimized classical network. The **54.92%** Phase 04B figure was mean held-out sampled accuracy of the coherent delay-three 160-step privileged exact-reward run over six starts. It is a different evaluation from the witness and the table above. [Original optimizer and held-out evidence](../evidence/phase04b_arch.jsonl)

## Independent carriers and attribution

The archived main set uses all six inherited 640-step exact-reward starts per family and delay. The validation set uses the same generator with four disjoint seeds (12–15) per family and delay, 24 small new carriers in total. Each is frozen before terminal calibration. Fresh carriers were evaluated on the same finite input and context law by integrating all sampled prefixes and terminal decisions. This tests replication across initializations with a modest and explicitly specified model budget. The task, graph and context distribution are shared across both sets.

| Coherent carriers | Archived delay 2, n=6 | Fresh delay 2, n=4 | Archived delay 3, n=6 | Fresh delay 3, n=4 |
| --- | ---: | ---: | ---: | ---: |
| Native | 60.32% | 60.73% | 55.24% | 55.10% |
| Retuned native, attained | 60.77% | 61.58% | 55.58% | 55.36% |
| $XZ$ programmable partial SWAP | 69.60% | 69.57% | 61.57% | 60.10% |
| $XYZ$ programmable partial SWAP | 71.91% | 73.38% | 62.23% | 61.34% |
| Last spike and cue | 78.55% | 80.59% | 64.49% | 64.11% |
| Optimized $Z$ readout on the same carrier | 78.55% | 80.59% | 64.54% | 64.14% |
| Exact contextual Helstrom | 78.55% | 80.59% | 64.74% | 64.30% |

The $XYZ$ partial-SWAP head clears the native certificate on three of six archived and two of four fresh delay-two carriers. The one-axis variant clears it on three of six and one of four respectively. The last-spike control reaches Helstrom on all ten delay-two carriers as well as the separate witness. It clears the native ceiling on five of six archived and three of four fresh delay-two carriers. No coherent delay-three carrier clears the ceiling even at its exact head optimum. These are counts over the tested starts. They do not estimate a population prevalence across networks.

At delay three, terminal $Z$ dephasing reduces exact optimized accuracy on five of ten starts, by at most **0.57 points** (0.5744 before rounding). The mean difference is **0.20 points** archived and **0.15 points** fresh. The largest difference between Helstrom and using just the last spike is **0.72 points**. A single globally fixed projective axis per carrier with classical keep, invert or ignore attains Helstrom on every coherent carrier tested, to numerical tolerance. Each has at most one strictly indefinite block, so jointly optimal noncommuting measurements are unnecessary. The fixed native-range unsharp basis with optimal Boolean control gives the same accuracy as the spike-only rule across the coherent sample. The $XYZ$ versus $XZ$ increase in the restricted unbiased family demonstrates sensitivity to the Bloch $Y$ component under that particular hardware restriction. The stronger optimized comparisons above establish the relevance of coherence at the cut.

| Exact optimized classical population decision | Archived delay 2 | Fresh delay 2 | Archived delay 3 | Fresh delay 3 |
| --- | ---: | ---: | ---: | ---: |
| Separately trained boundary-dephased SQSN prefix | 79.08% | 80.30% | 59.96% | 58.64% |
| Separately trained one-bit classical GLM prefix | 89.84% | 81.99% | 85.10% | 85.80% |

The population controls read the local bit if useful and receive the identical late cue and incoming edge bit. Training separate dephased prefixes tests a different intervention from dephasing the same coherent carrier at the terminal cut. A Boolean equality gate processes the cue on either memory substrate. The results leave the role of upstream coherence unresolved and establish no quantum-over-classical advantage.

## Physical and scientific interpretation

The programmable readout has two completely positive outcome maps, sums to a trace-preserving channel and emits one pointer outcome. The $XZ$ change uses one programmable memory-axis pulse at the same logical depth as native. The arbitrary basis can use additional single-qubit pulses. Both require a new local context-to-pulse control path and offline calibration while retaining the native partial-SWAP angle range, persistent state size and measurement count. The exact projective construction requires full SWAP on active memory branches and a bypass on deterministic branches. Neither coupling is part of the original pulse family. The cheaper witness control only needs the bypass or direct local output routing. Device latency, pulse decomposition, drift, reset fidelity and labelled calibration runtime are unmeasured. The mathematical resource accounting is in the [theory](../ADAPTIVE_READOUT_THEORY.md).

**Established methods.** Conditional binary Helstrom discrimination, programmable measurement bases and classical Bayes routing are known. Delaying measurement choice until after earlier outcomes has established sequential-measurement formulations. Measurement devices trained for minimum-error discrimination already exist in the primary literature. Quantum reservoir studies analyze projective and weak readouts and the role of backaction. Quantum spiking instruments already give single-shot spikes and persistent quantum memory. [Helstrom](https://ntrs.nasa.gov/citations/19690016211) · [Heinosaari and Miyadera](https://arxiv.org/abs/1402.4263) · [Concha et al.](https://pmc.ncbi.nlm.nih.gov/articles/PMC10167228/) · [Mujal et al.](https://www.nature.com/articles/s41534-023-00682-z) · [Chen, Rajendran and Simeone](https://arxiv.org/abs/2506.21324)

**Programme-specific results.** This phase derives exact optima for two partial-SWAP basis families and a common-axis comparator, gives the conditional gate realization of the free bound, and verifies the role of the sampled last spike on the archived and fresh carriers. The application to this SQSN interface and the attribution of the witness could be reported as benchmark-specific results. No general adaptive measurement, recurrent learning rule or literature novelty claim is supported. Further learning would require a separately justified task on which existing terminal routing and matched classical controls leave a measurable, consequential bottleneck.

## Verification and stopping decision

The C++ verifier reconstructs both labelled carrier ensembles from every prefix, compares Kraus effects against the analytical programmable effects and verifies pointer normalization and Born scores, including the conditional exact and bypass circuits. The replay also checks all 38 archived carrier scores against the original population and free-head records. Reproduction needs C++17 and Python 3.8+ with no extra libraries.

```sh
c++ -O3 -std=c++17 scripts/adaptive_readout_phase05.cpp -o /tmp/iaqsn_phase05
python3 scripts/verify_phase05.py /tmp/iaqsn_phase05 > /tmp/iaqsn_phase05.json
cmp /tmp/iaqsn_phase05.json evidence/phase05.json
```

On a different compiler or standard library, compare numeric fields with tolerance if floating-point formatting or exact-optimizer roundoff differs. The [archive](../evidence/phase05.json) includes the source checksum, carrier settings, signed blocks and exact expected scores. The physical claim is an ideal circuit realization verified internally. Hardware parity and independent proof review remain open. All prior gradient and training results retain their original scope.

Close the adaptive quantum readout question on this benchmark. Use the simple cue-plus-spike rule as the reference if the same task is revisited. The evidence gives no reason to develop a new learner or begin a new experimental phase from this result.

**EXISTING READOUT METHODS SUFFICIENT**

# Phase 00 decision package

**29 November 2026 · Research-direction authorization pending**

## 1. What is established

On fixed width-128 histories, observing 128 instead of 16 modules improved spike decoding by **6.30 percentage points** and exact-probability decoding by **10.96 points**. The probability-minus-spike accuracy gap widened by **4.66 points**, paired 95% CI **[3.83, 5.49]**. The comparison used fitted decoders and widened in dephased and adaptive classical stochastic controls as well. The study motivates learning on the actual spike interface. [Immutable SQSN release and report](https://github.com/pietroferrari08/scalable-quantum-spiking-networks/blob/v1.0.1/SCIENTIFIC_REPORT.md)

There are direct precedents for directed-information training of classical stochastic spikes, local learning of quantum spiking instruments, and optimal early/later trade-offs in sequential quantum measurements. Recent quantum reservoir work optimizes measurement strengths under finite resources and studies stored information and backaction. [Literature review](../LITERATURE_REVIEW.md)

## 2. What remains unresolved

Can training improve what an early committed spike communicates under a hard bit budget, while preserving the local state's contribution to a later task after accounting for the public spike transcript? The question remains open for the proposed restricted recurrent class in the sources reviewed. Useful delayed performance could come entirely from classical history. The apparent benefit of a state update could also be reproduced by changing the later decoder.

## 3. Recommended research question

> At fixed communication and local-memory resources, can a learned binary instrument improve early spike-task performance while preserving useful private memory for a fresh delayed query under a specified public transcript and a restricted continuation?

Start with a single module and a small, finite task law to see whether this asks for a substantive new frontier. Keep task-aligned noise in general stochastic spiking populations as the alternative. Reserve specialized temporal credit assignment for a later phase if the objective survives.

## 4. Evidence of potential originality

Chen et al. supply the architecture and local likelihood training. Franceschetto et al. supply reservoir backaction and optimized weak readout at finite resources. Mohan et al. solve a sequential random access problem where the late observer receives the transformed qubit and does not receive the earlier classical result. Keenan and Zambrini use subsystem Holevo quantities to diagnose retained input information in quantum reservoirs. None of the reviewed sources combines matched early effects with an operational delayed-memory test after the actual public outcome, under the same closed-loop resource contract and against optimized stochastic controls. That intersection motivates a focused theory test. It does not establish priority. [Primary sources and comparison](../RESEARCH_GAP_MATRIX.md)

## 5. Preliminary formulation

With past input and routed outcomes determining local state $\rho$, outcome $s$ has probability $\operatorname{tr}[\mathcal I_s(\rho)]$ and selects the normalized next state. The marginal effect $\mathcal I_s^\dagger(I)$ fixes the first law. Two instruments can share that effect yet leave different amounts of task utility in memory. A matched-effect one-qubit calculation exhibits this difference. At a declared cut compare intact continuation to a reset preserving public history and query assignment. Require absolute spike improvement, probability-observer noninferiority, delayed-task competence and a meaningful intact-versus-reset contrast. Use sampled task log loss initially and exact conditional information only where the law is tractable. [Mathematical foundations](../MATHEMATICAL_FOUNDATIONS.md)

## 6. Main risks and uncertainties

- A single known final binary query can reduce to measuring a joint POVM early and retaining its second outcome. With unrestricted outcome-dependent final measurements, any fixed-effect state update can be absorbed into the continuation. A late query must be paired with justified resource and operation restrictions.
- The task might allow shortcut storage in the public transcript, input replay, or one private classical bit. Count state, context, timing and feedback, and compare a simple optimal classical model where possible.
- Exact single-module results may fail to transfer to recurrent populations. One-shot objective gradients may be noisy or require access unavailable on device.
- Neither the proposed research gap nor useful effects have been independently reviewed or empirically tested.

## 7. Recommended next phase

Authorize a bounded **Phase 01 theory study**. Define the finite source, causal write/read interface, delayed queries, admissible continuations and matched classical resources. Work out the reduction boundaries and derive a nontrivial bound or identify why the frontier collapses. Commission one focused independent mathematical review when there is a concrete result. Return to the supervisor before implementation or data collection. [Roadmap](../RESEARCH_ROADMAP.md)

## 8. Decisions requiring human authorization

1. Approve the instrument direction for Phase 01, request a revision, switch to the general stochastic question, or stop.
2. If proceeding, authorize the proposed analytical scope and focused independent AI review. Finalize the memory/interface contract and comparator before using any result to claim a coherence contribution.
3. Keep implementation, training experiments, new data access and publication for separately authorized work.

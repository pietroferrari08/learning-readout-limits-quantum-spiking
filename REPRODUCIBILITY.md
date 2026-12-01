# Reproducibility

Use Python 3.8+ with its standard library and a C++17 compiler. Run these commands from the archive root. The release sanity check reads committed evidence, checks counts and selected headline values, compiles all three C++ programs, and runs deterministic mathematical and gradient fixtures. It does not rerun training or replace archives. Runs use synthetic sources with embedded seeds and require no downloaded data or quantum hardware.

~~~sh
python3 scripts/verify_release.py
~~~

The [manifest](SHA256SUMS) records SHA-256 digests for every distributed source file, document and archive other than the manifest itself. Finite fixtures test the algebra and implementation at specified points; general bounds follow from the mathematical proofs. Evidence stores exact-model values and simulated sampled metrics separately.

## Optional full replay

Full replay reruns the small archived studies. The following commands direct generated results to a temporary directory, preserving the reference evidence.

~~~sh
replay=$(mktemp -d)
c++ -O3 -std=c++17 scripts/recurrent_phase04.cpp -o "$replay/phase04"
c++ -O3 -std=c++17 scripts/recurrent_phase04b.cpp -o "$replay/phase04b"
c++ -O3 -std=c++17 scripts/adaptive_readout_phase05.cpp -o "$replay/phase05"

python3 scripts/verify_phase01.py
python3 scripts/verify_phase02.py
python3 scripts/verify_phase03.py > "$replay/phase03.json"

"$replay/phase04" feasibility > "$replay/phase04_feasibility.jsonl"
"$replay/phase04" explore > "$replay/phase04_exploratory.jsonl"
"$replay/phase04" perturbation > "$replay/phase04_perturbation.jsonl"

for mode in train moments arch temporal; do
  "$replay/phase04b" "$mode" > "$replay/phase04b_${mode}.jsonl"
done
python3 scripts/summarize_phase04b.py
python3 scripts/verify_phase05.py "$replay/phase05" > "$replay/phase05.json"
~~~

The Phase 05 driver intentionally consumes the **shipped** Phase 04B architecture archive. It reproduces its selected frozen carriers and creates the documented fresh-seed set. The Phase 04B summarizer also reads the shipped evidence. Phase 04 and 04B wall-clock timings are machine-dependent. Floating-point output and optimizer stopping can vary with platform, compiler and standard library. Compare structured fields with these differences in mind. The checksums certify the archived bytes, while the verifier uses numeric tolerances for scientific quantities.

| Evidence | Contents |
| --- | --- |
| [phase03.json](evidence/phase03.json) | Exact references, matched learning configuration and aggregate pilot results |
| [Phase 04](RECURRENT_LEARNING_DIAGNOSIS.md#reproduce) | Six feasibility rows, 72 exploratory rows and six initial SPSA decompositions |
| [Phase 04B](MEASUREMENT_CONSTRAINED_LEARNING.md#reproduction-and-evidence) | 108 training, 324 gradient moment, 180 optimizer and 48 temporal records |
| [phase05.json](evidence/phase05.json) | 38 archived and 24 fresh frozen-carrier results, with the original input archive hash |

The phase reports preserve the terminology and decision status at the time of each study. Later reviews refine some earlier results. Their reviewed-commit identifiers and the Phase 05 base identifier are lineage labels from the local research history. The public snapshot contains the reports, derivations, evidence and source needed to understand those results.

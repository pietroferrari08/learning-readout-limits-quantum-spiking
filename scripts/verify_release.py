#!/usr/bin/env python3
"""Check this archive without running the training or carrier-generation modes."""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
EVIDENCE = ROOT / "evidence"
LAYOUT = {
    "phase04_feasibility": (6, ("family", "length", "seed", "method")),
    "phase04_exploratory": (72, ("family", "length", "seed", "method")),
    "phase04_perturbation": (6, ("length", "seed")),
    "phase04b_train": (108, ("family", "length", "seed", "method")),
    "phase04b_moments": (324, ("family", "length", "seed", "stage", "method")),
    "phase04b_arch": (180, ("family", "length", "seed", "mode")),
    "phase04b_temporal": (48, ("family", "length", "seed", "stage")),
}


def need(condition, description):
    if not condition:
        raise ValueError(description)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def invalid_constant(value):
    raise ValueError(f"non-finite JSON value: {value}")


def loads(text):
    return json.loads(text, parse_constant=invalid_constant)


def number(actual, expected, tolerance=2e-10):
    need(math.isclose(actual, expected, rel_tol=0, abs_tol=tolerance),
         f"{actual} differs from {expected}")


def verify_manifest():
    paths = set()
    for line in (ROOT / "SHA256SUMS").read_text(encoding="utf-8").splitlines():
        checksum, name = line.split("  ", 1)
        path = Path(name)
        need(not path.is_absolute() and ".." not in path.parts and name not in paths,
             f"invalid manifest path: {name}")
        need(not (ROOT / path).is_symlink() and digest(ROOT / path) == checksum,
             f"checksum mismatch: {name}")
        paths.add(name)
    evidence_paths = {path.relative_to(ROOT).as_posix() for path in EVIDENCE.iterdir()}
    need(evidence_paths <= paths, "an evidence record is missing from the manifest")
    print(f"Manifest verified ({len(paths)} files).", flush=True)


def verify_evidence():
    archives = {}
    for stem, (count, keys) in LAYOUT.items():
        rows = [loads(line) for line in (EVIDENCE / f"{stem}.jsonl").read_text(encoding="utf-8").splitlines()]
        ids = {tuple(row[key] for key in keys) for row in rows}
        need(len(rows) == count and len(ids) == count, f"invalid row count or keys: {stem}")
        archives[stem] = rows

    phase03 = loads((EVIDENCE / "phase03.json").read_text(encoding="utf-8"))
    need(phase03["references"]["optimum"] == "57/64", "three-bin exact optimum")
    for method, expected in (("task_score", .881805419921875),
                             ("public_baseline", .88250732421875),
                             ("expected_score", .8812255859375)):
        number(phase03["learning"][method]["sampled_test"], expected)

    phase05 = loads((EVIDENCE / "phase05.json").read_text(encoding="utf-8"))
    need(phase05["source_archive_sha256"] == digest(EVIDENCE / "phase04b_arch.jsonl"),
         "Phase 05 source archive mismatch")
    rows = phase05["rows"]
    phase05_keys = ("family", "length", "seed", "mode")
    witness, = (r for r in rows if r["source"] == "archived"
                and [r[k] for k in phase05_keys] == phase05["witness"])
    short = [r for r in rows if r["family"] == 0 and r["length"] == 4 and r["mode"] == 1]
    archive = archives["phase04b_arch"]
    by_id = {tuple(r[k] for k in phase05_keys): r for r in archive}
    archived = [r for r in rows if r["source"] == "archived"]
    need(len(archived) == 38 and len(rows) - len(archived) == 24 and len(short) == 10,
         "unexpected frozen-carrier counts")
    for row in archived:
        original = by_id[tuple(row[k] for k in phase05_keys)]
        number(row["native"], original["reward"])
        number(row["free"], original["free_head"])
    for row in short + [witness]:
        public = .5
        free = .5
        for block in row["blocks"]:
            trace = abs(block["trace"])
            public += trace / 4
            free += max(trace, math.hypot(*block["bloch"])) / 4
        number(row["free"], free)
        number(row["public"], public)
        number(free, public)
    cap = .5 + math.cos(math.pi / 8) / 4
    need(witness["native"] < cap < witness["unsharp"] < witness["free"], "readout witness ordering")
    need(all(r["reward"] < cap for r in archive if r["family"] in (0, 1)), "native certificate")
    number(witness["free"], .88252145835)
    print("All nine evidence files parsed and headline archive checks passed.", flush=True)


def run_fixtures(compiler):
    for phase in ("01", "02"):
        subprocess.run([sys.executable, "-B", f"scripts/verify_phase{phase}.py"],
                       cwd=ROOT, check=True)
    subprocess.run([sys.executable, "-B", "scripts/summarize_phase04b.py"],
                   cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
    with tempfile.TemporaryDirectory(prefix="sqsn-release-check-") as directory:
        for stem in ("recurrent_phase04", "recurrent_phase04b", "adaptive_readout_phase05"):
            exe = Path(directory) / stem
            subprocess.run([compiler, "-O3", "-std=c++17", "-Wall", "-Wextra", "-pedantic",
                            f"scripts/{stem}.cpp", "-o", str(exe)], cwd=ROOT, check=True)
            if stem in ("recurrent_phase04", "recurrent_phase04b"):
                subprocess.run([str(exe), "check"], cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
    print("Three C++ programs built. Existing deterministic proof and instrument checks passed.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default=os.environ.get("CXX", "c++"), help="C++ compiler executable")
    parser.add_argument("--archive-only", action="store_true", help="skip proof fixtures and builds")
    args = parser.parse_args()
    verify_manifest()
    verify_evidence()
    if not args.archive_only:
        run_fixtures(args.compiler)


if __name__ == "__main__":
    main()

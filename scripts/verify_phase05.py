#!/usr/bin/env python3
"""Replay archived carriers and a small independently initialized validation set."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
ARCHIVE = ROOT / "evidence" / "phase04b_arch.jsonl"
SOURCE = "df07dc86170b8e84ee4deb99fc42848a10281827"


def key(row):
    return tuple(row[name] for name in ("family", "length", "seed", "mode"))


def close(actual, expected):
    if not abs(actual - expected) <= 2e-10:
        raise ValueError(f"archive mismatch: {actual} != {expected}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    args = parser.parse_args()

    contents = ARCHIVE.read_bytes()
    archive = {key(j): j for line in contents.splitlines() if (j := json.loads(line))}
    witness, best_classical = (0, 4, 3, 4), (2, 4, 2, 3)
    validation_seeds = list(range(12, 16))
    historical = [r for k, r in sorted(archive.items())
                  if r["mode"] == 1 or k in (witness, best_classical)]
    historical_inputs = [[0, r["family"], r["seed"], r["length"], *r["theta"]] for r in historical]
    independent_inputs = [[1, family, seed, length] for family in range(3) for length in (4, 5)
                          for seed in validation_seeds]
    joined = historical_inputs + independent_inputs
    result = subprocess.run([str(args.binary.resolve())],
                            input="".join(" ".join(map(str, row)) + "\n" for row in joined),
                            text=True, stdout=subprocess.PIPE, check=True)
    rows = list(map(json.loads, result.stdout.splitlines()))
    if len(rows) != len(joined):
        raise ValueError("missing carrier rows")
    for row, inp in zip(rows, joined):
        row.update(family=inp[1], seed=inp[2], length=inp[3])
        if row["z"] < row["public"] - 2e-10 or row["free"] < row["z"] - 2e-10:
            raise ValueError("terminal Bayes bounds are inconsistent")
        if inp[1] == 0:
            if row["common_projective"] > row["free"] + 2e-10:
                raise ValueError("fixed basis exceeded the free bound")
        else:
            close(row["free"], row["z"])
        if inp[0]:
            row.update(source="independent_640_step_adam", mode=1)
    for row, original in zip(rows, historical):
        close(row["native"], original["reward"])
        close(row["free"], original["free_head"])
        row.update(source="archived", mode=original["mode"], heldout_native=original["heldout"]["sampled"])
    summary = dict(base_commit=SOURCE, source_archive_sha256=hashlib.sha256(contents).hexdigest(),
                   source_archive_rows=len(archive), archived_carriers=len(historical),
                   independent_carriers=len(independent_inputs), independent_seeds=validation_seeds,
                   witness=witness, best_archived_classical_native=best_classical,
                   family_order=["coherent", "dephased", "classical_glm"],
                   rows=rows)
    json.dump(summary, sys.stdout, indent=2, sort_keys=True, allow_nan=False)
    print()


if __name__ == "__main__":
    main()

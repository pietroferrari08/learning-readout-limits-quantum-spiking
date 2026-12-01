"""Summarize the archived Phase 04B runs without executing training."""
from collections import defaultdict
from itertools import product
from json import loads
from math import sqrt
from pathlib import Path
from statistics import mean, stdev

root = Path(__file__).resolve().parents[1] / "evidence"
methods = ("spsa018", "spsa054x4", "occurrence_shift", "terminal_rb", "two_bin_rb")
cap = (2 + sqrt(2)) ** 0.5 / 8 + 0.5


def load(phase, count, fields):
    rows = [loads(line) for line in (root / f"phase04b_{phase}.jsonl").read_text().splitlines()]
    assert len(rows) == count
    assert len({tuple(row[key] for key in fields) for row in rows}) == count
    return rows


def grouped(rows, *fields):
    groups = defaultdict(list)
    for row in rows:
        groups[tuple(row[name] for name in fields)].append(row)
    return sorted(groups.items())


def ratio_alignment(row):
    return row["alignment"] * row["snr"] / sqrt(1 + row["snr"] ** 2)


def main():
    train = load("train", 108, ("family", "length", "seed", "method"))
    moments = load("moments", 324, ("family", "length", "seed", "stage", "method"))
    arch = load("arch", 180, ("family", "length", "seed", "mode"))
    temporal = load("temporal", 48, ("family", "length", "seed", "stage"))
    enabled = {(family,t,seed,m) for family,t,seed,m in product((0,2),(4,5),range(6),methods)
               if family==0 or m!="occurrence_shift"}
    assert {(r["family"],r["length"],r["seed"],r["method"]) for r in train} == enabled
    assert all(r["episodes"]==10240 and r["shots"]==10240*(2*r["length"]-1) for r in train)
    assert all(abs(r["heldout"]["no_forward"]-.5)<1e-12 for r in arch+train)
    assert all(r["reward"] <= r["free_head"]+1e-10 for r in arch)
    assert all(r["reward"] < cap for r in arch if r["family"] in (0,1))
    assert all(r["bias_norm"] < 2e-10 for r in moments if not r["method"].startswith("spsa"))
    print("Native terminal upper bound:", cap)

    for key, rs in grouped(train, "family", "length", "method"):
        test = [r["heldout"]["sampled"] for r in rs]
        curve = [mean(r["curve"][i] for r in rs) for i in range(5)]
        print("train", key, "held", round(mean(test),6), round(stdev(test),6),
              "curve", [round(x,6) for x in curve], "seconds", mean(r["seconds"] for r in rs))

    for key, rs in grouped(arch, "family", "length", "mode"):
        test = [r["heldout"]["sampled"] for r in rs]
        print("arch", key, "held", mean(test), stdev(test), "exact", mean(r["reward"] for r in rs),
              "max", max(r["reward"] for r in rs), "free", mean(r["free_head"] for r in rs),
              "gap", mean(r["free_head"]-r["reward"] for r in rs),
              "nll", mean(r["marginal_nll"] for r in rs), "gr", mean(r["gradient_norm"] for r in rs),
              "evaluations", mean(r["exact_evaluations"] for r in rs))

    for key, rs in grouped(moments, "family", "length", "stage", "method"):
        print("moments", key, "trace", mean(r["draw_trace"]+r["allocation_trace"] for r in rs),
              "snr", mean(r["snr"] for r in rs), "relative_bias", mean(r["relative_bias"] for r in rs),
              "mean_cos", mean(r["alignment"] for r in rs), "rms_cos", mean(map(ratio_alignment,rs)),
              "draw_share", mean(r["draw_trace"]/(r["draw_trace"]+r["allocation_trace"]) for r in rs))
    for key, rs in grouped(temporal, "family", "length", "stage"):
        print("temporal", key, "total", mean(r["total_gradient_norm"] for r in rs),
              "bins", [mean(x) for x in zip(*(r["bin_norms"] for r in rs))])
    assert len(moments) == 3 * len(train)
    print("All archives and recorded invariants verified.")


if __name__ == "__main__":
    main()

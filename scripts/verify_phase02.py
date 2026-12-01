"""Check the finite Phase 02 joint laws directly in the computational basis.

The reference certificate is analytic. This script enumerates fixed branches
and three early calibrations with no policy search or sampled trajectories.
"""

from collections import defaultdict
from cmath import exp
from itertools import product
from math import atan, cos, isclose, pi, sin, sqrt

SIGNS = (-1, 1)
PHASE = {-1: pi / 3, 1: 2 * pi / 3}
INITIAL = (1, 0)
GAMMA = pi / 3
BETA = -atan(1 / 2)
CORRELATION = 1 / 32
ATOL = 1e-12


def close(actual, expected):
    assert isclose(actual, expected, rel_tol=0, abs_tol=ATOL), (actual, expected)


def squared_mass(state):
    return sum(abs(value) ** 2 for value in state)


def branches(state, drive_sign, beta):
    """One matrix action on a tensor product, retaining unnormalized branches."""
    half_phase = PHASE[drive_sign] / 2
    spin, phase = cos(beta / 2), sin(beta / 2)
    memory = (spin * state[0] - phase * state[1], phase * state[0] + spin * state[1])
    ancilla = (cos(half_phase), -1j * sin(half_phase))
    joint = tuple(a * m for a, m in product(ancilla, memory))
    swapped = (joint[0], joint[2], joint[1], joint[3])
    evolved = tuple(cos(GAMMA) * a - 1j * sin(GAMMA) * b for a, b in zip(joint, swapped))
    return {-1: evolved[:2], 1: evolved[2:]}


def luders_branch(a, s, beta):
    col0 = branches((1, 0), a, beta)[s]
    col1 = branches((0, 1), a, beta)[s]
    diagonal0, diagonal1 = squared_mass(col0), squared_mass(col1)
    cross = sum(a.conjugate() * b for a, b in zip(col1, col0))
    root_det = sqrt(diagonal0 * diagonal1 - abs(cross) ** 2)
    scale = sqrt(diagonal0 + diagonal1 + 2 * root_det)
    return (diagonal0 + root_det) / scale, cross / scale


def signed_trace_norm(ket_plus, ket_minus, weight):
    """Trace norm of a two-state weighted outer-product difference."""
    u, v = ket_plus
    a, b = ket_minus
    z0 = (1 + weight) * abs(u) ** 2 - (1 - weight) * abs(a) ** 2
    z1 = (1 + weight) * abs(v) ** 2 - (1 - weight) * abs(b) ** 2
    off_diagonal = (1 + weight) * u * v.conjugate() - (1 - weight) * a * b.conjugate()
    spectral_gap = sqrt((z0 - z1) ** 2 + 4 * abs(off_diagonal) ** 2)
    return max(abs(z0 + z1), spectral_gap)


def bias(observations, joint):
    signed = defaultdict(float)
    for a, s, d, v in joint:
        signed[observations(s, d, v)] += a * joint[a, s, d, v]
    return sum(abs(value) for value in signed.values())


def main():
    born = {}
    for a, s, d, v in product(SIGNS, repeat=4):
        first = branches(INITIAL, a, BETA)[s]
        born[a, s, d, v] = squared_mass(branches(first, d, BETA)[v])
        classical = sum(
            abs(first[j]) ** 2
            * squared_mass(branches(tuple(int(i == j) for i in range(2)), d, BETA)[v])
            for j in range(2)
        )
        close(born[a, s, d, v], classical)
        assert born[a, s, d, v] > 0

    radius = 3 * sqrt(5) / 8
    for a, d in product(SIGNS, repeat=2):
        close(sum(born[a, s, d, v] for s, v in product(SIGNS, repeat=2)), 1)
        close(sum(born[a, 1, d, v] for v in SIGNS), (1 + a / 8 - radius) / 2)
    for d in SIGNS:
        observed_difference = born[1, -1, d, 1] - born[-1, -1, d, 1]
        close(observed_difference, (16 - d + 9 * sqrt(5)) / 128)

    base = (32 + 9 * sqrt(5)) / 128
    biased_input = {key: value * (1 + CORRELATION * key[0] * key[2]) / 4 for key, value in born.items()}
    feedback = {key: value / 2 for key, value in born.items() if key[1] == key[2]}
    close(bias(lambda s, d, v: s, biased_input), 1 / 8)
    close(bias(lambda s, d, v: (s, d), biased_input), 1 / 8)
    close(bias(lambda s, d, v: (s, d, v), biased_input), base + (1 + radius) / 512)
    close(bias(lambda s, d, v: (s, d, v), feedback), (33 + 9 * sqrt(5)) / 128)

    transverse = pi / 2 + BETA
    for beta, expected in ((BETA, 1 / 8), (transverse, 1 / 4), (pi / 8, None)):
        for s in SIGNS:
            plus, minus = (luders_branch(a, s, beta) for a in (1, -1))
            uncued = signed_trace_norm(plus, minus, 0)
            assert uncued <= 1 / 4 + ATOL
            if expected is not None:
                close(uncued, expected)
            for d in SIGNS:
                cued = signed_trace_norm(plus, minus, CORRELATION * d)
                assert cued <= uncued + CORRELATION * (squared_mass(plus) + squared_mass(minus)) + ATOL

    print("Checked 16 joint-law cells, exact classical reproduction, feedback, and three Lüders calibrations.")


if __name__ == "__main__":
    main()

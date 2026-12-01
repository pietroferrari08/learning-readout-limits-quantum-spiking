"""Check Phase 01 arithmetic and fixed two-read probability fixtures.

This standard-library check evaluates the declared finite cases by direct
matrix multiplication. The general optimality certificate is the proof in
THEORETICAL_RESULTS.md. There is no parameter search or sampling.
"""

from collections import defaultdict
from cmath import exp
from fractions import Fraction
from itertools import product
from math import isclose, pi, sqrt

SIGNS = (-1, 1)
SOURCE = tuple(product(SIGNS, repeat=3))
IDENTITY = ((1, 0), (0, 1))
TOLERANCE = 1e-12


def multiply(left, right):
    return tuple(
        tuple(sum(a * b for a, b in zip(row, column)) for column in zip(*right))
        for row in left
    )


def sandwich(operator, state):
    adjoint = tuple(zip(*(tuple(value.conjugate() for value in row) for row in operator)))
    return multiply(multiply(operator, state), adjoint)


def branch_probabilities(bloch, early_strength, late_strength, channels):
    x, y, z = bloch
    state = (((1 + z) / 2, (x - 1j * y) / 2), ((x + 1j * y) / 2, (1 - z) / 2))
    for early in SIGNS:
        diagonal = tuple(sqrt((1 + early * sign * early_strength) / 2) for sign in (1, -1))
        branch = sandwich(((diagonal[0], 0), (0, diagonal[1])), state)
        updated = [sandwich(kraus, branch) for kraus in channels[early]]
        trace = sum((term[0][0] + term[1][1]).real for term in updated)
        off_diagonal = sum(term[1][0] for term in updated)
        for query, moment in enumerate((2 * off_diagonal.real, 2 * off_diagonal.imag)):
            for late in SIGNS:
                probability = (trace + late * late_strength * moment) / 2
                assert probability >= -TOLERANCE
                yield early, query, late, probability


def verify_fixture(early_strength, late_strength, writer, channels):
    early_moments = defaultdict(float)
    late_moments = defaultdict(float)
    for a, b, c in SOURCE:
        totals = [0.0, 0.0]
        for early, query, late, probability in branch_probabilities(
            writer(a, b, c), early_strength, late_strength, channels
        ):
            if query == 0:
                early_moments[early] += a * probability / len(SOURCE)
            late_moments[query, early, late] += (b, c)[query] * probability / len(SOURCE)
            totals[query] += probability
        assert all(isclose(total, 1, abs_tol=TOLERANCE) for total in totals)

    early_bias = sum(abs(moment) for moment in early_moments.values())
    public_bias = []
    gain = []
    for query in range(2):
        public = sum(
            abs(sum(late_moments[query, early, late] for late in SIGNS))
            for early in SIGNS
        )
        intact = sum(abs(late_moments[query, early, late]) for early, late in product(SIGNS, repeat=2))
        public_bias.append(public)
        gain.append(intact - public)

    assert early_bias <= early_strength + TOLERANCE
    early_term = (early_bias / early_strength) ** 2 if early_strength else 0
    scale = late_strength * sqrt(1 - early_strength**2)
    if scale:
        assert early_term + sum((value / scale) ** 2 for value in gain) <= 1 + TOLERANCE
    else:
        assert all(abs(value) <= TOLERANCE for value in gain)
    return early_bias, public_bias, gain


def main():
    for writer in product(SIGNS, repeat=len(SOURCE)):
        correlations = [
            Fraction(sum(labels[index] * state for labels, state in zip(SOURCE, writer)), len(SOURCE))
            for index in (1, 2)
        ]
        assert sum(abs(value) for value in correlations) <= 1

    luders = {sign: (IDENTITY,) for sign in SIGNS}
    for early_bias in (0.0, 0.5, 1.0):
        for tied in (True, False):
            early_strength = sqrt((1 + early_bias**2) / 2 if tied else early_bias)
            late_strength = early_strength if tied else 1
            axial = early_bias / early_strength if early_strength else 0
            transverse = sqrt((1 - axial**2) / 2)
            bias, public, gain = verify_fixture(
                early_strength, late_strength,
                lambda a, b, c: (transverse * b, transverse * c, axial * a),
                luders,
            )
            expected = (1 - early_bias**2) / (2 * sqrt(2)) if tied else (1 - early_bias) / sqrt(2)
            assert isclose(bias, early_bias, abs_tol=TOLERANCE)
            assert all(abs(value) <= TOLERANCE for value in public)
            assert all(isclose(value, expected, abs_tol=TOLERANCE) for value in gain)

    phase = exp(1j * pi / 4)
    scale = 1 / sqrt(2)
    bisector_rotation = ((scale, -scale * phase.conjugate()), (scale * phase, scale))
    rotation = {sign: (bisector_rotation,) for sign in SIGNS}
    damping = (((1, 0), (0, 0.8)), ((0, 0.6), (0, 0)))
    mixed = {-1: damping, 1: (bisector_rotation,)}

    def frozen_write(a, b, c):
        return 0, 0, 0.5 * a + 0.25 * (b + c)

    early_strength = 0.25
    before_bias, before_public, before_gain = verify_fixture(early_strength, 1, frozen_write, luders)
    after_bias, after_public, after_gain = verify_fixture(early_strength, 1, frozen_write, rotation)
    assert isclose(before_bias, after_bias, abs_tol=TOLERANCE)
    assert all(isclose(a, b, abs_tol=TOLERANCE) for a, b in zip(before_public, after_public))
    assert all(abs(value) <= TOLERANCE for value in before_gain)
    assert all(isclose(value, (1 / sqrt(2) - early_strength) / 4, abs_tol=TOLERANCE) for value in after_gain)
    verify_fixture(0.6, 0.9, lambda a, b, c: (b / 3, c / 3, (a + b) / 3), mixed)
    print("Checked 256 classical encoders, six frontier points, and three fixed-update fixtures.")


if __name__ == "__main__":
    main()

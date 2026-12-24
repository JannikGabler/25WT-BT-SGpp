"""WP-139c (from WP-139b2, + linear growth and the trapezoidal rule for even node sets): independent high-precision oracle for reference
cases of perf_reference.

Evaluates the combination technique in 60-digit arithmetic from its definition, without any code of the
library: nodes from their formulas, 1D interpolation by the Lagrange formula, 1D quadrature by integrating
the (piecewise) interpolant, coefficients (-1)^(L-|l|) C(d-1, L-|l|) of the complete sparse grid. All
problems used are products of 1D functions, so a tensor grid's value is the product of 1D values.
"""
import functools
import itertools
import math
import re

import mpmath as mp

mp.mp.dps = 60
NO_BOUNDARY = 2**32 - 1
MASK = 2**64 - 1


class Rng:
    """perf::Rng (SplitMix64)."""

    def __init__(self, seed):
        self.state = seed

    def uniform(self, a, b):
        self.state = (self.state + 0x9E3779B97F4A7C15) & MASK
        z = self.state
        z = ((z ^ (z >> 30)) * 0xBF58476D1CE4E5B9) & MASK
        z = ((z ^ (z >> 27)) * 0x94D049BB133111EB) & MASK
        z ^= z >> 31
        return a + (b - a) * ((z >> 11) * 2.0**-53)  # double arithmetic as in C++


def shifted_domain(d):
    return [(-0.5 + 0.1 * float(k), 1.0 + 0.2 * float(k)) for k in range(d)]


def points(d, n=8):
    rng = Rng(4000 + d)
    dom = shifted_domain(d)
    return [[rng.uniform(*dom[k]) for k in range(d)] for _ in range(n)]


def n_inner(fam, lvl):
    """Inner nodes of a level: doubling growth 2^(l+1) - 1, families "...-linear": l + 1."""
    return lvl + 1 if fam.endswith("-linear") else 2**(lvl + 1) - 1


@functools.lru_cache(None)
def nodes(family, n, boundary):
    """n inner nodes on [0, 1] (+ 0 and 1)."""
    if family == "equi":
        x = [mp.mpf(i) / (n + 1) for i in range(1, n + 1)]
    elif family == "cc":
        x = [(1 - mp.cos(mp.pi * i / (n + 1))) / 2 for i in range(1, n + 1)]
    else:
        x = [(1 - mp.cos(mp.pi * (2 * i - 1) / (2 * n))) / 2 for i in range(1, n + 1)]
    return tuple([mp.mpf(0)] + x + [mp.mpf(1)]) if boundary else tuple(x)


def lagrange(xs, fs, x):
    """Lagrange interpolation by the definition (no barycentric weights)."""
    total = mp.mpf(0)
    for i, xi in enumerate(xs):
        t = fs[i]
        for j, xj in enumerate(xs):
            if j != i:
                t *= (x - xj) / (xi - xj)
        total += t
    return total


def piecewise_linear(xs, func_at, x):
    """1D multilinear interpolation: the cell ends are the nodes and 0 and 1 (also without boundary nodes)."""
    ends = sorted(set(xs) | {mp.mpf(0), mp.mpf(1)})
    i = next(i for i in range(1, len(ends)) if x <= ends[i])
    a, b = ends[i - 1], ends[i]
    return ((b - x) * func_at(a) + (x - a) * func_at(b)) / (b - a)


@functools.lru_cache(None)
def interpolatory_weights(xs, a, b):
    """Integrals over [a, b] of the Lagrange polynomials of xs, by Gauss-Legendre (exact)."""
    n = len(xs)
    gx, gw = gauss((n + 1) // 2 + 1)
    w = [mp.mpf(0)] * n
    for t, g in zip(gx, gw):
        x = a + (b - a) * t
        for i, xi in enumerate(xs):
            v = mp.mpf(1)
            for j, xj in enumerate(xs):
                if j != i:
                    v *= (x - xj) / (xi - xj)
            w[i] += g * (b - a) * v
    return w


@functools.lru_cache(None)
def gauss(m):
    """Gauss-Legendre rule on [0, 1] (Newton on the Legendre polynomial)."""
    xs, ws = [], []
    for i in range(m):
        x = mp.cos(mp.pi * (i + mp.mpf(3) / 4) / (m + mp.mpf(1) / 2))
        for _ in range(12):
            p0, p1 = mp.mpf(1), x
            for k in range(2, m + 1):
                p0, p1 = p1, ((2 * k - 1) * x * p1 - (k - 1) * p0) / k
            dp = m * (x * p1 - p0) / (x * x - 1)
            x -= p1 / dp
        xs.append((x + 1) / 2)
        ws.append(1 / ((1 - x * x) * dp * dp))
    return xs, ws


def trapezoidal_weights(xs):
    """Integral of the piecewise linear interpolant over [0, 1]; the first and last piece extend to 0 and 1 (without
    boundary nodes: the line through the two nearest nodes)."""
    w = [mp.mpf(0)] * len(xs)
    for i in range(len(xs) - 1):
        a = mp.mpf(0) if i == 0 else xs[i]
        b = mp.mpf(1) if i == len(xs) - 2 else xs[i + 1]
        part = interpolatory_weights(xs[i:i + 2], a, b)
        w[i] += part[0]
        w[i + 1] += part[1]
    return w


@functools.lru_cache(None)
def quad_weights(family, n, boundary):
    """Weights on [0, 1]. Chebyshev: interpolatory on all nodes. Equi, odd number of nodes: integral of the
    piecewise quadratic on the panels [2ih, 2(i+1)h]; without boundary nodes the end panels take the quadratic
    through their three nearest nodes. Equi, even number: trapezoidal_weights."""
    xs = nodes(family, n, boundary)
    m = len(xs)
    if m == 1:
        return [mp.mpf(1)]
    if family != "equi":
        return interpolatory_weights(xs, mp.mpf(0), mp.mpf(1))
    if m % 2 == 0:
        return trapezoidal_weights(xs)
    w = [mp.mpf(0)] * m
    n_panels = (m - 1) // 2 if boundary else (m + 1) // 2
    h = mp.mpf(1) / (2 * n_panels)
    for p in range(n_panels):
        first = 2 * p if boundary else min(max(2 * p - 1, 0), m - 3)
        part = interpolatory_weights(xs[first:first + 3], 2 * p * h, 2 * (p + 1) * h)
        for i in range(3):
            w[first + i] += part[i]
    return w


FUNCS = {
    "exp": lambda k, x: mp.exp(x / 2),
    "sin": lambda k, x: mp.sin(x),
    "cos": lambda k, x: mp.cos(mp.mpf(1.5) * x + mp.mpf(0.2 * float(k))),
}
INTEGRALS = {
    "exp": lambda a, b: 2 * (mp.exp(b / 2) - mp.exp(a / 2)),
    "sin": lambda a, b: mp.cos(a) - mp.cos(b),
}


def mis(d, s):
    if d == 1:
        yield (s,)
        return
    for i in range(s + 1):
        for rest in mis(d - 1, s - i):
            yield (i,) + rest


def combine(d, lvl, values):
    """sum_l c_l prod_k values[k][l_k] via the level sums (values[k][l]: value of one dimension)."""
    total = mp.mpf(0)
    for q in range(min(d, lvl + 1)):
        poly = [mp.mpf(1)] + [mp.mpf(0)] * lvl  # coefficients of prod_k sum_l values[k][l] t^l
        for k in range(d):
            poly = [mp.fsum(poly[j] * values[k][s - j] for j in range(s + 1)) for s in range(lvl + 1)]
        total += (-1)**q * math.comb(d - 1, q) * poly[lvl - q]
    return total


def parse(case):
    m = re.match(r"(quad|interplin|interp)/(sg|dsg)/(\w+(?:-linear)?)/b(\d+|none)/d(\d+)/L(\d+)/([\w-]+)$", case)
    if not m:
        return None
    op, grid, fam, b, d, lvl, prob = m.groups()
    return op, grid, fam, NO_BOUNDARY if b == "none" else int(b), int(d), int(lvl), prob


def one_dim(op, fam, b, lvl, func, k, interval, x=None, mutate=None):
    """Value of level lvl in dimension k: quadrature or interpolation at x (user domain)."""
    a, c = mp.mpf(interval[0]), mp.mpf(interval[1])
    n = n_inner(fam, lvl)
    fam = fam.removesuffix("-linear")
    boundary = lvl >= b
    xs = nodes(fam, n, boundary)
    if op == "interplin":
        at = mutate or piecewise_linear
        return at(xs, lambda t: func(k, a + (c - a) * t), (mp.mpf(x) - a) / (c - a))
    fs = [func(k, a + (c - a) * t) for t in xs]
    if op == "quad":
        w = quad_weights(fam, n, boundary)
        if mutate:
            w = mutate(w, xs, boundary, fam)
        return (c - a) * mp.fsum(wi * fi for wi, fi in zip(w, fs))
    return lagrange(xs, fs, (mp.mpf(x) - a) / (c - a))


def evaluate(case, mutate=None):
    """(CT values, exact values) of a case in high precision; None if the case is not covered."""
    parsed = parse(case)
    if not parsed:
        return None
    op, _, fam, b, d, lvl, prob = parsed
    name, dom = prob.split("-")
    if name not in FUNCS or dom not in ("shifted", "unit"):
        return None
    func = FUNCS[name]
    domain = shifted_domain(d) if dom == "shifted" else [(0.0, 1.0)] * d
    if op == "quad":
        vals = [[one_dim(op, fam, b, s, func, k, domain[k], None, mutate) for s in range(lvl + 1)]
                for k in range(d)]
        exact = mp.fprod(INTEGRALS[name](mp.mpf(a), mp.mpf(c)) for a, c in domain)
        return [combine(d, lvl, vals)], [exact]
    out, exact = [], []
    for p in points(d):
        vals = [[one_dim(op, fam, b, s, func, k, domain[k], p[k], mutate) for s in range(lvl + 1)] for k in range(d)]
        out.append(combine(d, lvl, vals))
        exact.append(mp.fprod(func(k, mp.mpf(p[k])) for k in range(d)))
    return out, exact

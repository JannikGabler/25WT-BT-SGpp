"""WP-139c: which errors of a 1D quadrature rule do cases with linear growth detect?

Usage: sensitivity.py CASE... | sensitivity.py --scan. 60-digit arithmetic, policy of tolerances.json (1.1 / 3.0 / 4
units); sum |c| and the number of points are computed from the case. Per case: CT error, for every level with a node
set the doubling growth never has (equi: even number of nodes; Chebyshev: even number of inner nodes) the smallest
relative error of its 1D value that gives WARN / FAIL ('-': none below 1), and verdicts for modelled errors.
"""
import math
import sys
from multiprocessing import Pool

sys.dont_write_bytecode = True
from ct_oracle import FUNCS, combine, evaluate, mis, mp, n_inner, one_dim, parse, quad_weights, shifted_domain


def verdict(value, base, exact, noise):
    e_ref, e_new = abs(base - exact), abs(value - exact)
    return 0 if e_new <= 1.1 * e_ref + noise else 1 if e_new <= 3 * e_ref + noise else 2


def noise_of(fam, b, d, lvl, magnitude):
    coeffs, points = 0, 0
    for q in range(min(d, lvl + 1)):
        for mi in mis(d, lvl - q):
            coeffs += math.comb(d - 1, q)
            points += math.prod(n_inner(fam, s) + (2 if s >= b else 0) for s in mi)
    return 4 * 2.0**-52 * float(magnitude) * (coeffs + math.sqrt(points))


# Modelled errors: weights -> weights
def equal_ends(w, xs, boundary, fam):
    """trapezoidal rule without its end treatment: all weights equal, sum kept"""
    return [mp.mpf(1) / len(w)] * len(w) if fam == "equi" and len(w) % 2 == 0 else w


def plain_inner(w, xs, boundary, fam):
    """inner-only trapezoidal weights without the end correction: 1 / (n + 1) each"""
    return [mp.mpf(1) / (len(w) + 1)] * len(w) if fam == "equi" and len(w) % 2 == 0 and not boundary else w


def closed(w, xs, boundary, fam):
    """weights of the set with boundary nodes on the inner-only sets"""
    return w if boundary or len(xs) < 3 else quad_weights(fam, len(xs) - 2, True)


def last_cosine(w, xs, boundary, fam):
    """Clenshaw-Curtis on an even number of nodes with the last term of the cosine sum halved (as for odd ones)"""
    m = len(w) - 1
    if fam != "cc" or not boundary or m % 2 == 0:
        return w
    j = m // 2
    return [wi + (1 if i in (0, m) else 2) * mp.cos(2 * mp.pi * i * j / m) / (4 * j * j - 1) / (2 * m)
            for i, wi in enumerate(w)]


MODELS = [equal_ends, plain_inner, closed, last_cosine]


def analyse(case):
    op, _, fam, b, d, lvl, prob = parse(case)
    func, domain = FUNCS[prob.split("-")[0]], shifted_domain(d)
    (base,), (exact,) = evaluate(case)
    noise = noise_of(fam, b, d, lvl, abs(exact))
    v = [[one_dim(op, fam, b, s, func, k, domain[k]) for s in range(lvl + 1)] for k in range(d)]
    cells = []
    for level in range(1, lvl + 1):
        n = n_inner(fam, level)
        if n % 2 == 1:
            continue
        found = {}
        for i in range(61):
            eps = mp.mpf(10)**(-15 + 0.25 * i)
            value = combine(d, lvl, [[q * (1 + eps) if s == level else q for s, q in enumerate(row)] for row in v])
            for k in range(1, verdict(value, base, exact, noise) + 1):
                found.setdefault(k, eps)
        text = [f"{float(found[k]):.0e}" if k in found else "-" for k in (1, 2)]
        cells.append(f"{n}n{'+2' if level >= b else ''} {text[0]}/{text[1]}")
    models = [f"{m.__name__}: " + ("-", "WARN", "FAIL")[verdict(evaluate(case, m)[0][0], base, exact, noise)]
              for m in MODELS]
    return f"{case:44} err {float(abs(base - exact)):.0e} ({float(abs(base - exact) / (noise / 4)):.1e} units) | " \
        + "  ".join(cells) + " | " + "  ".join(models)


def candidates():
    for fam in ("equi", "cc", "cheb1"):
        for b in ("0", "1", "3", "5", "none"):
            for d, lvl in ((2, 3), (2, 4), (2, 5), (3, 4), (3, 5)):
                yield f"quad/sg/{fam}-linear/b{b}/d{d}/L{lvl}/exp-shifted"


if __name__ == "__main__":
    cases = list(candidates()) if sys.argv[1] == "--scan" else sys.argv[1:]
    with Pool(8) as pool:
        for line in pool.imap(analyse, cases, chunksize=1):
            print(line, flush=True)

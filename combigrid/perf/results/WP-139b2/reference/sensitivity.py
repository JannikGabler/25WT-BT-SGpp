"""WP-139b2 (from WP-140): which errors of a 1D rule / method do the reference cases detect?

Usage: sensitivity.py RECORDS.jsonl. For every inner-only level: smallest relative error of the 1D value of this
level (all dimensions) that refcheck reports as WARN / FAIL (grid of factor 1.8 steps; '-': not detected below 1).
Last column (quadrature): verdict if the inner-only sets with >= 3 nodes got the weights of the sets with
boundary nodes. 60-digit arithmetic, policy of tolerances.json (1.1 / 3.0 / 4 units).
"""
import json
import math
import sys
from multiprocessing import Pool

sys.dont_write_bytecode = True
from ct_oracle import (FUNCS, combine, evaluate, mp, one_dim, parse, piecewise_linear, points, quad_weights,
                       shifted_domain)


def verdict(values, base, exact, noise):
    level = 0
    for v, b, x in zip(values, base, exact):
        e_ref, e_new = abs(b - x), abs(v - x)
        level = max(level, 0 if e_new <= 1.1 * e_ref + noise else 1 if e_new <= 3 * e_ref + noise else 2)
    return level


def analyse(r):
    op, _, fam, b, d, lvl, prob = parse(r["case"])
    func, domain = FUNCS[prob.split("-")[0]], shifted_domain(d)
    noise = 4 * 2.0**-52 * r["magnitude"] * (r["sumAbsCoeffs"] + math.sqrt(r["sumGP"]))
    base, exact = evaluate(r["case"])
    one_d = [[[one_dim(op, fam, b, s, func, k, domain[k], p and p[k]) for s in range(lvl + 1)] for k in range(d)]
             for p in ([None] if op == "quad" else points(d))]
    cells = []
    for level in range(1, min(b, lvl + 1)):
        found = {}
        for i in range(61):
            eps = mp.mpf(10)**(-15 + 0.25 * i)
            values = [combine(d, lvl, [[q * (1 + eps) if s == level else q for s, q in enumerate(row)]
                                       for row in v]) for v in one_d]
            for k in range(1, verdict(values, base, exact, noise) + 1):
                found.setdefault(k, eps)
        text = [f"{float(found[k]):.0e}" if k in found else "-" for k in (1, 2)]
        cells.append(f"{2**(level + 1) - 1}n {text[0]}/{text[1]}")
    wrong = ""
    if op == "interplin":
        # outer cells of the inner-only sets: value of the nearest node, or the line through the two nearest nodes
        def constant(xs, at, x):
            return at(xs[0]) if x < xs[0] else at(xs[-1]) if x > xs[-1] else piecewise_linear(xs, at, x)

        def extrapolated(xs, at, x):
            if len(xs) == 1 or xs[0] <= x <= xs[-1]:
                return piecewise_linear(xs, at, x)
            p, q = (xs[0], xs[1]) if x < xs[0] else (xs[-2], xs[-1])
            return ((q - x) * at(p) + (x - p) * at(q)) / (q - p)
        wrong = "  ".join(f"{name}: " + ("not detected", "WARN", "FAIL")[
            verdict(evaluate(r["case"], f)[0], base, exact, noise)]
            for name, f in (("constant", constant), ("extrapolated", extrapolated)))
    if op == "quad" and b > 0:
        def closed(w, xs, boundary):
            return w if boundary or len(xs) == 1 else quad_weights(fam, len(xs) - 2, True)
        wrong = "closed weights: " + ("not detected", "WARN", "FAIL")[
            verdict(evaluate(r["case"], closed)[0], base, exact, noise)]
    return f"{r['case']:42} " + "  ".join(cells) + "  " + wrong


if __name__ == "__main__":
    print("case; per inner-only node set (n nodes): smallest relative 1D error -> WARN/FAIL")
    with Pool(8) as pool:
        for line in pool.imap(analyse, map(json.loads, open(sys.argv[1])), chunksize=1):
            print(line, flush=True)

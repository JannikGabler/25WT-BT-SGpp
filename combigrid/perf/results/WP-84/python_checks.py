#!/usr/bin/env python3
"""WP-84: Python checks of the quadrature at boundary level offsets >= 2 (equidistant and
Clenshaw-Curtis nodes; levels below the offset use the rules of the inner nodes).

Usage (from the repo root, through the repo's .venv, after an SG_PYTHON=1 build):
  PYTHONPATH=<repo>/lib:<repo>/lib/pysgpp LD_LIBRARY_PATH=<repo>/lib OMP_NUM_THREADS=<1|16> \
      .venv/bin/python combigrid/perf/results/WP-84/python_checks.py

Checks (offsets 2 / 3, d = 1-3, shifted domain):
- the CT is exact on the spaces of its 1D rules: Clenshaw-Curtis / Fejer's second rule on the
  product of Chebyshev polynomials of the exactness degrees of a tensor grid; equidistant on the
  product of cubics plus the panel kink 2 (u - 1/2)_+^2 (composite Simpson with / without
  boundary nodes), for SparseGrid quadrature, textbookQuadrature and DeltasSparseGrid quadrature;
- the vector-valued quadrature (m = 2) equals the scalar one;
- the 1D level-1 grid below the offset (3 inner nodes) gives the rule of the inner nodes:
  Fejer's second rule (1/3, 1/3, 1/3) resp. Milne's rule (2/3, -1/3, 2/3) on x^2 / x^4;
- getQuadRule stays hidden.
Exit code 1 if any check fails.
"""
import math
import os
import sys

import pysgpp

FAILURES = []


def check(cond, what):
    if not cond:
        FAILURES.append(what)
        print("FAIL:", what)


def domain_of(d):
    return [(-0.5 + 0.1 * i, 1.0 + 0.2 * i) for i in range(d)]


def configure(instr, cc, boundary, domain):
    instr.setNodeFamily(pysgpp.getClenshawCurtisNodes() if cc else pysgpp.getEquidistantNodes())
    instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    instr.setBoundaryLevelOffset(boundary)
    instr.setDomain(domain)


def factor(cc, lvl, boundary):
    """(function of u in [0, 1], mean) of the space of the level-lvl rule (as the C++ test)."""
    n_inner = 2 ** (lvl + 1) - 1
    with_boundary = lvl >= boundary
    if cc:
        k = n_inner + 1 if with_boundary else n_inner - 1

        def mean_t(j):
            return 0.0 if j % 2 else 1.0 / (1.0 - j * j)

        def f(u):
            theta = math.acos(min(1.0, max(-1.0, 2.0 * u - 1.0)))
            return math.cos(k * theta) + 0.5 * math.cos(k // 2 * theta) + 0.25

        return f, mean_t(k) + 0.5 * mean_t(k // 2) + 0.25
    if not with_boundary and n_inner == 1:
        return (lambda u: 0.7), 0.7
    kink = lvl >= 1 if with_boundary else lvl >= 2

    def g(u):
        return ((u - 0.4) * u + 0.3) * u + 0.2 + (2.0 * (u - 0.5) ** 2 if kink and u > 0.5 else 0.0)

    return g, 0.25 - 0.4 / 3.0 + 0.15 + 0.2 + (2.0 / 24.0 if kink else 0.0)


def check_exactness():
    for cc in (True, False):
        for boundary in (2, 3):
            for d, level in ((1, 5), (2, 4), (3, 3)):
                domain = domain_of(d)
                ell = [level] + [0] * (d - 1)
                factors = [factor(cc, ell[j], boundary) for j in range(d)]
                exact = 1.0
                for j in range(d):
                    exact *= (domain[j][1] - domain[j][0]) * factors[j][1]

                def f(p):
                    value = 1.0
                    for j in range(d):
                        u = (p[j] - domain[j][0]) / (domain[j][1] - domain[j][0])
                        value *= factors[j][0](u)
                    return value

                instr = pysgpp.CompleteSGGenInstr(level, d)
                configure(instr, cc, boundary, domain)
                sg = pysgpp.SparseGrid(instr)
                dsg = pysgpp.DeltasSparseGrid(instr)
                sf = pysgpp.SourceFunc(f)
                vf = pysgpp.VectorSourceFunc(lambda p: [f(p), 2.0 * f(p)], 2)
                name = f"{'cc' if cc else 'equi'} b{boundary} d{d} L{level}"
                tol = 1e-12 * max(1.0, abs(exact))
                for label, value in (("SG", pysgpp.quadrature(sf, sg)),
                                     ("textbook", pysgpp.textbookQuadrature(sf, sg)),
                                     ("DSG", pysgpp.quadrature(sf, dsg))):
                    check(abs(value - exact) <= tol, f"{name} {label}: {value} vs. {exact}")
                vector = pysgpp.quadrature(vf, sg)
                check(abs(vector[1] - 2.0 * exact) <= 2.0 * tol, f"{name}: vector output 1")


def check_level1_rules():
    # 1D level 1 with offset 2: the 3 inner nodes {1/4, 1/2, 3/4} (equi) resp. {(2 -+ sqrt 2)/4,
    # 1/2} (cc); Milne: x^4 -> (2/3)(1/256 + 81/256) - (1/3)/16 = 0.19270833..., Fejer-2: exact
    # for degree 3 (x^4 not), x^2 -> 1/3
    for cc, power, expected in ((False, 2, 1.0 / 3.0), (False, 4, (2.0 / 3.0) * 82.0 / 256.0
                                                        - 1.0 / 48.0), (True, 2, 1.0 / 3.0)):
        instr = pysgpp.CompleteSGGenInstr(1, 1)
        configure(instr, cc, 2, [(0.0, 1.0)])
        sg = pysgpp.SparseGrid(instr)
        # Complete level 1 in 1D: the tensor grid of level 1 (coefficient 1) only
        value = pysgpp.quadrature(pysgpp.SourceFunc(lambda p: p[0] ** power), sg)
        check(abs(value - expected) <= 1e-14,
              f"level 1 below offset ({'cc' if cc else 'equi'}, x^{power}): {value} vs {expected}")


def check_hidden():
    for nodes in (pysgpp.getEquidistantNodes(), pysgpp.getClenshawCurtisNodes()):
        check(not hasattr(nodes, "getQuadRule"), "getQuadRule is exposed")


if __name__ == "__main__":
    print("OMP_NUM_THREADS =", os.environ.get("OMP_NUM_THREADS"))
    check_exactness()
    check_level1_rules()
    check_hidden()
    print("FAILURES:", len(FAILURES))
    sys.exit(1 if FAILURES else 0)

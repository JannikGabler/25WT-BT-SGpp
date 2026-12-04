#!/usr/bin/env python3
"""WP-85: Python checks: exceptions of Python callables inside the operators.

Usage (from the repo root, through the repo's .venv, after an SG_PYTHON=1 build):
  PYTHONPATH=<repo>/lib:<repo>/lib/pysgpp LD_LIBRARY_PATH=<repo>/lib OMP_NUM_THREADS=<1|16> \
      .venv/bin/python combigrid/perf/results/WP-85/python_checks.py

WP-85 captures C++ exceptions inside the operators' OpenMP regions and rethrows them after the
region. A Python callable never throws a C++ exception into the operators (the bindings store the
Python exception, return NaN and re-raise after the operator), so its behavior must be unchanged:
- every operator (quadrature, interpolate, interpolateLinear; SparseGrid and DeltasSparseGrid;
  SourceFunc and VectorSourceFunc; cross-call cache option on / off where it exists) raises the
  callable's own exception object (same class, same message) when the callable raises at one
  grid point (x0 >= 0.7), on a large grid (parallel paths) and a small one (serial DSG paths);
- the functions are reusable afterwards and give bitwise the result of a fresh function.
Exit code 1 if any check fails.
"""
import os
import struct
import sys

import pysgpp

FAILURES = []
THROW_FROM = 0.7


def check(cond, what):
    if not cond:
        FAILURES.append(what)
        print("FAIL:", what)


class Boom(Exception):
    pass


def smooth(p):
    s = sum((0.7 + 0.3 * i) * p[i] for i in range(len(p)))
    return 1.0 / (1.0 + s * s)


def make_grids(d, level, boundary, point):
    instr = pysgpp.CompleteSGGenInstr(level, d)
    instr.setNodeFamily(pysgpp.getEquidistantNodes())
    instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    instr.setBoundaryLevelOffset(boundary)
    return pysgpp.SparseGrid(instr), pysgpp.DeltasSparseGrid(instr), pysgpp.DataVector(point)


def options(kind, use_cache):
    opts = {"quad_sg": pysgpp.QuadratureOptions,
            "quad_dsg": pysgpp.DeltasSparseGridQuadratureOptions,
            "interp_dsg": pysgpp.GlobalInterpolationOptions,
            "lin_dsg": pysgpp.LinearInterpolationOptions}[kind]()
    opts.useCrossCallOperatorDataCache = use_cache
    return opts


def operators(sg, dsg, point):
    """(name, call(f, use_cache)) for every operator and grid type."""
    return [
        ("quad/sg", lambda f, c: pysgpp.quadrature(f, sg, options("quad_sg", c))),
        ("quad/dsg", lambda f, c: pysgpp.quadrature(f, dsg, options("quad_dsg", c))),
        ("interp/sg", lambda f, c: pysgpp.interpolate(f, point, sg)),
        ("interp/dsg", lambda f, c: pysgpp.interpolate(f, point, dsg, options("interp_dsg", c))),
        ("lin/sg", lambda f, c: pysgpp.interpolateLinear(f, point, sg)),
        ("lin/dsg",
         lambda f, c: pysgpp.interpolateLinear(f, point, dsg, options("lin_dsg", c))),
    ]


def bits(result):
    values = [result] if isinstance(result, float) else [result[i] for i in range(len(result))]
    return [struct.pack("<d", v) for v in values]


def make_funcs(state):
    def scalar(p):
        if state["armed"] and p[0] >= THROW_FROM:
            raise Boom("boom at x0 = %r" % p[0])
        return smooth(p)

    def vector(p):
        return [scalar(p), p[0] * smooth(p), 2.0]

    return pysgpp.SourceFunc(scalar), pysgpp.VectorSourceFunc(vector, 3)


def check_grid(name, sg, dsg, point):
    clean = make_funcs({"armed": False})
    for op_name, call in operators(sg, dsg, point):
        for use_cache in (False, True):
            for kind in (0, 1):  # scalar, vector
                what = f"{name} {op_name} {'vector' if kind else 'scalar'} cache {use_cache}"
                expected = bits(call(clean[kind], use_cache))
                state = {"armed": True}
                funcs = make_funcs(state)
                try:
                    call(funcs[kind], use_cache)
                    check(False, f"{what}: no exception")
                except Boom as e:
                    check(str(e).startswith("boom at x0 = "), f"{what}: message {e}")
                except Exception as e:  # noqa: BLE001
                    check(False, f"{what}: wrong exception {type(e).__name__}: {e}")
                state["armed"] = False
                check(bits(call(funcs[kind], use_cache)) == expected,
                      f"{what}: result after the exception differs")


if __name__ == "__main__":
    print("OMP_NUM_THREADS =", os.environ.get("OMP_NUM_THREADS"))
    check_grid("d4 L4 b0", *make_grids(4, 4, 0, [0.71, 0.3, 0.55, 0.2]))
    check_grid("d2 L1 b1", *make_grids(2, 1, 1, [0.8, 0.4]))
    print("FAILURES:", len(FAILURES))
    sys.exit(1 if FAILURES else 0)

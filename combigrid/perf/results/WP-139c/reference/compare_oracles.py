"""WP-139c (from WP-139b2): compares recorded reference values with the textbook operators and the 60-digit oracle.

Usage: compare_oracles.py RECORDS.jsonl TEXTBOOK.txt   (TEXTBOOK: output of oracle.cpp)
Deviations in round-off units of refcheck: 2^-52 * magnitude * (sum |c| + sqrt(sum of points)); refcheck allows
4 units on top of the error against the exact solution.
"""
import json
import math
import sys
from multiprocessing import Pool

sys.dont_write_bytecode = True
from ct_oracle import evaluate, parse

MAX_LEVEL = 6  # the interpolatory weights cost O(n^3) multiprecision operations


def compare(args):
    r, textbook = args
    config = parse(r["case"])
    if config is None or config[5] > MAX_LEVEL:
        return None
    result = evaluate(r["case"])
    if result is None:
        return None
    ct, exact = result
    unit = 2.0**-52 * r["magnitude"] * (r["sumAbsCoeffs"] + math.sqrt(r["sumGP"]))
    dev = lambda a, b: max(abs(float(x - y)) for x, y in zip(a, b))
    return (r["case"], dev(ct, exact), unit, dev(ct, r["values"]),
            dev(textbook, r["values"]) if textbook else None, dev(exact, r["exact"]))


if __name__ == "__main__":
    records = [json.loads(line) for line in open(sys.argv[1])]
    textbook = {t[0]: [float(v) for v in t[1:]] for t in (line.split() for line in open(sys.argv[2]))}
    print(f"{'case':42} {'CT error':>8} {'unit':>8} | {'|v - CT_60|':>11} {'units':>6} | "
          f"{'|v - textb.|':>12} {'units':>6} | {'|exact - exact_60|':>18}")
    with Pool(12) as pool:
        for row in pool.imap(compare, [(r, textbook.get(r["case"])) for r in records], chunksize=1):
            if row is None:
                continue
            case, err, unit, d_mp, d_tb, d_ex = row
            tb = f"{d_tb:12.1e} {d_tb / unit:6.2f}" if d_tb is not None else f"{'-':>12} {'-':>6}"
            print(f"{case:42} {err:8.1e} {unit:8.1e} | {d_mp:11.1e} {d_mp / unit:6.2f} | {tb} | {d_ex:18.1e}")

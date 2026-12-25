#!/usr/bin/env python3
"""WP-144: compares the user-input runs of the old and the new library and lists results a user would not expect. Usage: compare.py <old.txt> <new.txt>"""
import collections
import sys

KEY = ["f", "d", "grid", "gain", "criteria", "usage", "type"]
FIELDS = KEY + ["stop", "calls", "added", "evals", "eta", "root", "reference", "error", "scale", "set", "ms"]


def read(path):
    runs = {}
    for line in open(path):
        r = dict(zip(FIELDS, line.strip().split("|")))
        for k in ("d", "calls", "added", "evals"):
            r[k] = int(r[k])
        for k in ("eta", "root", "reference", "error", "scale"):
            r[k] = float(r[k])
        r["rel"], r["abs"] = [float((r["criteria"] + " ").split(w + " ")[1].split(" ")[0]) if w in r["criteria"] else 0.0 for w in ("rel", "abs")]
        runs[tuple(r[k] for k in KEY)] = r
    return runs


def silent(r):
    """Stopped by a tolerance, but the true error is > 100 times the tolerance or > 1 % of the size of f (and more than round-off)."""
    allowed = max(r["rel"] * r["scale"], r["abs"])
    return r["stop"] == "T" and r["error"] == r["error"] and r["error"] > min(100 * allowed, max(0.01 * r["scale"], 3 * allowed)) + 1e-12 * r["scale"]


def wasted(r):
    """Used up the budget although the true error had long been met (100 times smaller than the tolerance)."""
    return r["stop"] == "E" and r["rel"] + r["abs"] > 0 and r["error"] < 0.01 * max(r["rel"] * r["scale"], r["abs"]) and r["scale"] > 0


def table(title, runs, by=("f",), limit=40):
    count = collections.Counter(tuple(str(r[k]) for k in by) for r in runs)
    print(f"\n{title}: {len(runs)}")
    for key, n in sorted(count.items(), key=lambda e: -e[1])[:limit]:
        print(f"  {n:5d}  {' | '.join(key)}")


old, new = read(sys.argv[1]), read(sys.argv[2])
assert old.keys() == new.keys(), (len(old), len(new), len(old.keys() ^ new.keys()))
pairs = [(old[k], new[k]) for k in sorted(old, key=str)]
same = lambda o, n: all(o[k] == n[k] or (o[k] != o[k] and n[k] != n[k]) for k in ("stop", "calls", "added", "set", "eta", "root", "error"))  # NaN: no exact integral
changed = [(o, n) for o, n in pairs if not same(o, n)]
print(f"{len(pairs)} call sequences, {len(changed)} with another result, {len(pairs) - len(changed)} identical (stop reason, set, estimate, error)")

# 1. Only the intended calls may change: a relative tolerance and a root contribution of 0 or round-off (reference not the root)
unexpected = [n for o, n in changed if not (n["rel"] > 0 and (n["root"] == 0 or n["reference"] != n["root"]))]
table("Changed although the root's contribution is usable or no relative tolerance is set (must be 0)", unexpected, ("f", "criteria", "usage"))
extra = [(o, n) for o, n in pairs if same(o, n) and o["evals"] != n["evals"]]
table("Same result, other number of evaluations", [n for _, n in extra], ("gain", "usage"))
if extra:
    print(f"  largest increase: {max(n['evals'] / o['evals'] for o, n in extra):.3f}x, median {sorted(n['evals'] / o['evals'] for o, n in extra)[len(extra) // 2]:.3f}x")

# 2. What the changed calls did before and do now
moves = collections.Counter(("silent" if silent(o) else o["stop"], "silent" if silent(n) else n["stop"]) for o, n in changed)
print("\nChanged calls, before -> after (T tolerance met, E budget, N no candidates, silent = tolerance reported, error > 100 x tolerance):")
for (a, b), n in moves.most_common():
    print(f"  {n:5d}  {a} -> {b}")
worse = [n for o, n in changed if silent(n) and not silent(o)]
table("Silent failures that are new", worse, ("f", "d", "gain", "criteria", "usage"))
used = [n for o, n in changed if n["stop"] == "E" and o["stop"] == "T" and not silent(o)]
table("Ended by the tolerance with a good result before, use up the budget now", used, ("f", "gain", "criteria"))

# 3. What is left
left = [n for _, n in pairs if silent(n)]
print(f"\nSilent failures in all calls: before {sum(silent(o) for o, _ in pairs)}, after {len(left)}")
at_root = [n for n in left if n["added"] == 0 and n["usage"] != "level 2"]
table("  left, stopped at the root", at_root, ("f", "criteria"))
table("  left, stopped after the first neighbours", [n for n in left if 0 < n["added"] <= n["d"] and n["usage"] != "level 2"], ("f", "gain"))
table("  left, later", [n for n in left if n["added"] > n["d"] or n["usage"] == "level 2"], ("f", "gain", "criteria"))
print(f"\nBudget used up although the error is 100 x below the tolerance: before {sum(wasted(o) for o, _ in pairs)}, after {sum(wasted(n) for _, n in pairs)}")
table("  left", [n for _, n in pairs if wasted(n)], ("f", "gain", "criteria"))

# 4. Both grid types refine the same set
different = [n for k, n in new.items() if n["type"] == "DSG" and any(n[f] != new[k[:-1] + ("SG",)][f] for f in ("stop", "set", "eta", "reference"))]
table("SparseGrid and DeltasSparseGrid differ (must be 0)", different)

# 5. The effect of the settings: silent failures / wasted budgets per kind of criteria, only functions that are 0 or round-off at the root
print("\nFunctions that are 0 or round-off at the root, start at the root: criteria, calls, silent before / after, budget wasted before / after")
for c in sorted({r["criteria"] for _, r in pairs}):
    sel = [(o, n) for o, n in pairs if n["criteria"] == c and n["usage"] != "level 2" and n["root"] <= 1e-14 * n["scale"] and n["scale"] > 0]
    print(f"  {c:26s} {len(sel):5d}   {sum(silent(o) for o, _ in sel):5d} / {sum(silent(n) for _, n in sel):5d}   {sum(wasted(o) for o, _ in sel):5d} / {sum(wasted(n) for _, n in sel):5d}")

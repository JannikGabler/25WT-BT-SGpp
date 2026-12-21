"""WP-139b1: the changes of the interpolation results of pin_operators (before vs. after) relative to their error
against the exact function: per (grid, nodes, boundary group) the number of values, the largest |after - before| /
error before, the number of values whose change exceeds 1 % of the error, and the largest error before / after among
those (i.e. where the change matters at all)."""
import collections
import math
import sys

def g(x, k):
    s, p = 0.3 * k, 1.0
    for i, v in enumerate(x):
        s += (0.4 + 0.1 * i) * v
        p *= 1.0 + 0.2 * math.cos(1.3 * v + k)
    return math.exp(-s) + p

def point(d, p, unit):
    t = (0.137, 0.5, 0.0, 1.0)[p]
    u = [t if t in (0.0, 1.0) else math.fmod(t + 0.29 * i, 1.0) for i in range(d)]
    return u if unit else [-0.7 + 2.6 * v for v in u]

rows = [[line.split() for line in open(path)] for path in sys.argv[1:3]]
stats = collections.OrderedDict()
for a, b in zip(*rows):
    parts = a[0].split("/")
    if not parts[7].startswith("interp"):
        continue
    d, unit, p = int(parts[2][1:]), parts[6] == "unit", int(parts[8][1:])
    x = point(d, p, unit)
    group = (parts[0], parts[1], "offset 0/1" if parts[4] in ("b0", "b1") else "offset 2/3/none")
    s = stats.setdefault(group, [0, 0.0, 0, 0.0, 0.0, ""])
    for k, (u, v) in enumerate(zip(a[1:], b[1:])):
        exact = g(x, k)
        fu, fv = float.fromhex(u), float.fromhex(v)
        before, after = abs(fu - exact), abs(fv - exact)
        change = abs(fv - fu) / max(before, 1e-300)
        s[0] += 1
        if change > s[1]:
            s[1], s[5] = change, a[0]
        if change > 0.01:
            s[2] += 1
            s[3], s[4] = max(s[3], before), max(s[4], after)
print(f"{'grid':4} {'nodes':14} {'boundary':16} {'values':>6} {'max change/err':>15} {'> 1 %':>6} "
      f"{'err before':>11} {'err after':>10}  worst")
for (grid, nodes, offset), (n, change, nBig, eb, ea, where) in stats.items():
    print(f"{grid:4} {nodes:14} {offset:16} {n:6} {change:15.1e} {nBig:6} {eb:11.1e} {ea:10.1e}  {where}")

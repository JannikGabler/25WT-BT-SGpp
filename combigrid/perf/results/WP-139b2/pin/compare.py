"""WP-139b1: compares two outputs of pin_operators (before, after): per operator and node families the number of
results that are bitwise equal and the largest relative difference (relative to max(|a|, 1))."""
import collections
import re
import sys

rows = [[line.split() for line in open(path)] for path in sys.argv[1:3]]
assert [r[0] for r in rows[0]] == [r[0] for r in rows[1]], "different configurations"
stats = collections.OrderedDict()
for a, b in zip(*rows):
    parts = a[0].split("/")  # grid, nodes, d, L, b, growth, domain, operator[, point]
    operator = re.sub("vec$", "", parts[7])
    group = (operator, parts[0], parts[1], "offset " + ("0/1" if parts[4] in ("b0", "b1") else "2/3/none"))
    s = stats.setdefault(group, [0, 0, 0.0, ""])
    for x, y in zip(a[1:], b[1:]):
        s[0] += 1
        s[1] += x == y
        fx, fy = float.fromhex(x), float.fromhex(y)
        difference = 0.0 if x == y else abs(fx - fy) / max(abs(fx), 1.0)
        if difference > s[2]:
            s[2], s[3] = difference, a[0]
print(f"{'operator':8} {'grid':4} {'nodes':14} {'boundary':16} {'values':>7} {'bitwise':>8} {'max rel diff':>13}  at")
for (operator, grid, nodes, offset), (n, equal, diff, where) in sorted(stats.items()):
    print(f"{operator:8} {grid:4} {nodes:14} {offset:16} {n:7} {equal:8} {diff:13.1e}  {where}")

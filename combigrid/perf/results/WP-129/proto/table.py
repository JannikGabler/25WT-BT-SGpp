"""WP-129: condenses raw-results.md to one matrix per part: evaluations (b = budget) / worst relative error."""
import sys
SHORT = ["today", "root stop", "root rank", "root both", "lvl1 max", "probe max", "probe mean", "norms mean rel", "norms max rel", "pilot", "current", "API rel", "API abs", "API pilot", "true"]
part, case, rows, order = None, None, {}, []
def flush():
    if rows:
        print(f"\n### {part}\n\n| case | " + " | ".join(SHORT) + " |\n|" + "---|" * (len(SHORT) + 1))
        for c in order: print(f"| {c} | " + " | ".join(rows[c]) + " |")
    rows.clear(); order.clear()
for line in open(sys.argv[1]):
    line = line.rstrip()
    if line.startswith("# "): flush(); part = line[2:]
    elif line.startswith("## "): case = line[3:]; rows[case] = []; order.append(case)
    elif "Probe" in (part or ""): print(line)
    elif line.startswith("| ") and "| variant" not in line:
        name, ev, stop, err = line[2:-2].rsplit(" | ", 3)
        rows[case].append(f"{int(ev)/1000:.1f}k{'b' if stop == 'budget' else ''} / {max(map(float, err.split())):.0e}")
flush()

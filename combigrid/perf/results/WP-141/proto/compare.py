# WP-141: tiny_calls of several snapshots / environments, interleaved over fresh processes; medians in us and ratios to the first.
# Usage: compare.py <bin-dir> <threads> <rounds> <case-substring> NAME=SNAPSHOT[,ENV=VALUE...] ...
import os, statistics, subprocess, sys
bindir, threads, rounds, flt, *specs = sys.argv[1:]
root = os.path.abspath(os.path.join(os.path.dirname(__file__), "../../../../.."))
runs = {}
for spec in specs:
    name, rest = spec.split("=", 1)
    snap, *env = rest.split(",")
    runs[name] = (snap, dict(e.split("=", 1) for e in env))
data = {n: {} for n in runs}
for r in range(int(rounds)):
    order = list(runs) if r % 2 == 0 else list(runs)[::-1]
    for n in order:
        snap, extra = runs[n]
        env = dict(os.environ, OMP_NUM_THREADS=threads, OMP_PROC_BIND="close", OMP_PLACES="threads", OPENBLAS_NUM_THREADS="1",
                   LD_LIBRARY_PATH=f"{root}/combigrid/perf/.work/snapshots/{snap}/lib", **extra)
        out = subprocess.run([f"{bindir}/tiny_calls", flt], env=env, capture_output=True, text=True, check=True).stdout
        for line in out.splitlines():
            c, v = line.split(); data[n].setdefault(c, []).append(float(v))
first = next(iter(runs))
print(f"threads {threads}, {rounds} processes each; median us (min-max); ratio = {first} / variant")
for c in data[first]:
    base = statistics.median(data[first][c])
    print(f"{c:24s}" + "".join(f"  {n}: {statistics.median(v[c]):6.2f} ({min(v[c]):.2f}-{max(v[c]):.2f}) {base/statistics.median(v[c]):5.2f}x" for n, v in data.items()))

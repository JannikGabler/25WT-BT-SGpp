#!/usr/bin/env python3
# Copyright (C) 2008-today The SG++ project
# This file is part of the SG++ project. For conditions of distribution and
# use, please see the copyright notice provided with SG++ or at
# sgpp.sparsegrids.org
"""WP-100: build a flag / source variant of a commit (or of the working tree) in a git worktree
and snapshot it in perf.py's layout (reuses perf.py's run_scons / copy_build, never modifies it).

usage: variant.py NAME --base REV|worktree [--flags "EXTRA"] [--patch FILE ...] [--keep]
  --base worktree   HEAD plus the current uncommitted diff of combigrid/src (git diff HEAD)
  --flags           appended to CPPFLAGS and LINKFLAGS of the judged configuration
  --patch           patches applied (git apply) in the worktree before building
Worktrees are reused per base (.work/worktrees/wp100-<base>): the patches of the previous
variant are reverted first (git checkout + clean of the source tree).
Prints the build wall time; the log goes to .work/logs/.
"""
import argparse
import importlib.util
import json
import subprocess
import time
from pathlib import Path

PERF_PY = Path(__file__).resolve().parents[2] / "scripts" / "perf.py"
_spec = importlib.util.spec_from_file_location("perf", PERF_PY)
perf = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(perf)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("name")
    ap.add_argument("--base", required=True)
    ap.add_argument("--flags", default="")
    ap.add_argument("--patch", nargs="*", default=[])
    ap.add_argument("--jobs", type=int, default=16)
    args = ap.parse_args()

    base_tag = "head" if args.base == "worktree" else args.base[:9]
    wt = perf.WORK / "worktrees" / f"wp100-{base_tag}"
    rev = perf.git("rev-parse", "HEAD" if args.base == "worktree" else args.base).strip()
    if not wt.exists():
        wt.parent.mkdir(parents=True, exist_ok=True)
        perf.git("worktree", "add", "--detach", str(wt), rev)
    else:
        subprocess.run(["git", "checkout", "--force", rev, "--", "."], cwd=wt, check=True)
        subprocess.run(["git", "clean", "-fdq", "--", "combigrid/src", "base/src"], cwd=wt,
                       check=True)
    patches = []
    if args.base == "worktree":
        diff = perf.git("diff", "HEAD", "--", "combigrid/src", "combigrid/benchmarks")
        if diff.strip():
            p = perf.WORK / "logs" / f"wp100-{args.name}-worktree.diff"
            p.write_text(diff)
            patches.append(p)
    patches += [Path(p).resolve() for p in args.patch]
    for p in patches:
        subprocess.run(["git", "apply", str(p)], cwd=wt, check=True)

    cfg = f"wp100-{args.name}"
    extra = f" {args.flags}" if args.flags else ""
    perf.BUILD_CONFIGS[cfg] = [a for a in perf.BUILD_CONFIGS["normal"]
                               if not a.startswith(("CPPFLAGS=", "LINKFLAGS="))] + [
        f"CPPFLAGS=-march=native -flto=auto{extra}", f"LINKFLAGS=-march=native -flto=auto{extra}"]
    (perf.WORK / "logs").mkdir(parents=True, exist_ok=True)
    log = perf.WORK / "logs" / f"build-{cfg}-{perf.now_tag()}.log"
    start = time.time()
    perf.run_scons(wt, cfg, "skip", args.jobs, log)
    elapsed = time.time() - start
    dest = perf.WORK / "snapshots" / args.name
    perf.copy_build(wt, dest, {"name": args.name, "source": "WP-100 variant", "rev": rev,
                               "base": args.base, "flags": args.flags,
                               "patches": [str(p) for p in patches], "build_seconds": elapsed,
                               "time": time.time()})
    print(f"snapshot {args.name}: {elapsed:.0f} s build; "
          f"{json.loads((dest / 'meta.json').read_text()).get('build_info')}")


if __name__ == "__main__":
    main()

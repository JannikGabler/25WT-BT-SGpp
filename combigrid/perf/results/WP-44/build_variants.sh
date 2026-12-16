#!/bin/bash
# WP-44: robustness builds of the row-loop pin (WP-100's variant.py; one build at a time).
#   v44-rp6-used    rp-6 commit (37a84e1af, the fast side of the rp-6 -> rp-7 flip) + pin
#   v44-def-plarge  HEAD without the pin + 9.8 KB dead-code perturbation (does it flip?)
#   v44-p1-plarge   HEAD + pin (Part 1) + 9.8 KB perturbation
#   v44-p1-psmall   HEAD + pin (Part 1) + 0.4 KB perturbation
#   v44-p2-plarge   working tree (Part 1 + Part 2) + 9.8 KB perturbation
#   v44-p2-psmall   working tree (Part 1 + Part 2) + 0.4 KB perturbation
# Then: placement.py WP-44-before WP-44-part1 WP-44-after rp-6 rp-7 v44-* > placement.txt
cd "$(dirname "$0")/../../../.."
V=combigrid/perf/results/WP-100/variant.py
P=combigrid/perf/results/WP-100/patches
set -e
.venv/bin/python $V v44-rp6-used --base 37a84e1af --patch $P/used.diff
.venv/bin/python $V v44-def-plarge --base 55b52accf --patch $P/perturb-large.diff
.venv/bin/python $V v44-p1-plarge --base 55b52accf --patch $P/used.diff $P/perturb-large.diff
.venv/bin/python $V v44-p1-psmall --base 55b52accf --patch $P/used.diff $P/perturb-small.diff
.venv/bin/python $V v44-p2-plarge --base worktree --patch $P/perturb-large.diff
.venv/bin/python $V v44-p2-psmall --base worktree --patch $P/perturb-small.diff

#!/usr/bin/env python3
"""RP-8: digest of the *-split.txt profiles (per dso, top symbols, top inline helpers) into one markdown file.

Usage: profile_digest.py PROFILE_DIR [N_SYMBOLS] > profile-splits.md
"""
import glob
import os
import sys

d = sys.argv[1]
n = int(sys.argv[2]) if len(sys.argv) > 2 else 8
for path in sorted(glob.glob(os.path.join(d, "*-split.txt"))):
    lines = open(path).read().splitlines()
    print(f"### {os.path.basename(path)[:-10]}\n")
    sec, cnt = None, 0
    for ln in lines:
        if ln.startswith("samples:"):
            print(ln + "  ")
        elif ln.startswith("## "):
            sec, cnt = ln[3:], 0
            print(f"\n*{sec}*  ")
        elif sec and ln.strip() and cnt < (6 if sec == "per dso" else n):
            pct = float(ln.split("%")[0]) if "%" in ln else 0
            if pct >= 0.5:
                print(ln.strip()[:170] + "  ")
            cnt += 1
    print()

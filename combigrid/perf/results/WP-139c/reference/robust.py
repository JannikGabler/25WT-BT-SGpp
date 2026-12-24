"""WP-139b2: verdicts and deviations of library variants. Usage: robust.py REFERENCE.jsonl NEW.jsonl [CASE_REGEX]"""
import json, math, re, sys
sys.path.insert(0, sys.argv.pop(1)); sys.dont_write_bytecode = True
import perf
ref = perf.load_jsonl(sys.argv[1]); new = perf.load_jsonl(sys.argv[2]); rx = sys.argv[3] if len(sys.argv) > 3 else "."
tol = json.loads(perf.TOLERANCES.read_text())
ref = {k: v for k, v in ref.items() if re.search(rx, k)}
for status, case, msg in perf.compare_reference(ref, {k: new[k] for k in ref if k in new}, tol):
    r, n = ref[case], new[case]
    unit = 2.0**-52 * r["magnitude"] * (r["sumAbsCoeffs"] + math.sqrt(r["sumGP"]))
    d = max(abs(a - b) for a, b in zip(r["values"], n["values"]))
    e = max(abs(a - b) for a, b in zip(r["values"], r["exact"]))
    print(f"  {status:4} {case:42} error {e:.1e}  deviation {d:.1e} = {d / unit:6.2f} units  {msg if status in ('WARN','FAIL') else ''}")

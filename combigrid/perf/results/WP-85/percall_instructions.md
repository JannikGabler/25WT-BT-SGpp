# WP-85: user-space instructions per operator call (perf stat, 1 thread)

Method: `percall_instructions.sh <case-regex> <snapshot>` runs a micro case with 10 and 60 samples
under `perf stat -e instructions:u` and divides the difference by 50 x batch (iterations per
sample), which removes setup and calibration. Run-to-run spread about 1-2 %.

v1 = first implementation (chunk body of the DSG linear interpolation inside `run`); v2 = v1 with
the value type built once per thread (dropped: no change); v3 = v1 + `[[gnu::always_inline]]`
on `evaluateBlock` (dropped: 17 `interplin/dsg` reference cases changed by 1 ulp, FMA
contraction of `acc += w * v` in the new inlining context); v4 = the chunk body as a function of
its own, called inside `run` (final = WP-85-after; `perf_reference` bitwise equal to before at 1
and 16 threads).

| case | before | v1 | v2 | v3 | v4 (final) |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d1/L6 | 20636 | 20584 | | | |
| interp/sg/cc/b0/d3/L3 | 657999 | 650706 | | | |
| interplin/sg/equi/b1/d1/L10 | 2801 | 2916 | | | |
| interplin/dsg_vec/equi/b1/d2/L16/m4 | 93705 / 95086 / 94079 / 94115 | 99508 / 99598 | 99508 | 91903 | 87620 |
| interplin/dsg/equi/b1/d2/L16 | 49444 / 50055 / 48755 | 53543 | 52898 | 48799 | 48159 |
| interplin/dsg/equi/b1/d5/L8 | 4377916 | | | 4246166 | |

(several values per cell: repeated measurements in separate runs.)

Profile of `interplin/dsg/equi/b1/d2/L16` (`perf record -e instructions:u`, by symbol): before,
`evaluateBlock` is inlined into `evaluateChunks<ScalarValues>` (9.05 % of the instructions); v1
keeps `evaluateBlock<ScalarValues>` out of line (12.02 %) + `evaluateChunks<SourceFunc>` 1.85 %.
The SG interpolation cases execute the same or fewer instructions after v1, i.e. their small
1-thread shifts (`micro-v1.md`) are not extra work; interplin/sg d1 L10 (+115 instructions, ≈ +40
ns per call) is the fixed per-call cost (capture object, optional scratch, rethrow check).

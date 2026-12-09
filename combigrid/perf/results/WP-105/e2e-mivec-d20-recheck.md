A/B `e2e`: A=`WP-105-before` B=`WP-105-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.18ms | 2.18ms | 1.007 | [0.865, 1.173] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.21ms | 1.061 | [0.917, 1.228] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 818.31us | 820.65us | 0.916 | [0.749, 1.119] | ~ (noise) |

Sum of medians (total, common cases): A = 2.18ms, B = 2.18ms, saved = -1536.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `mivec/sg/cc-exp/b1/d20/S7/n300`: A 3.66e-02 -> B 3.66e-02 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.8 MiB | 1.000 | 2.9% / 1.8% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `mivec/sg/cc-exp/b1/d20/S7/n300` 12.8 MiB -> 12.8 MiB (1.000x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.2 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.4%, 2.2%, 0.1%, 0.4%, 0.2%, 0.1%
Round durations (s): 0, 0, 0, 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

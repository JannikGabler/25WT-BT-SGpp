A/B `e2e`: A=`WP-119-before` B=`WP-119-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.18ms | 2.19ms | 0.724 | [0.425, 1.235] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.689 | [0.377, 1.259] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 823.04us | 832.33us | 0.788 | [0.472, 1.318] | ~ (noise) |

Sum of medians (total, common cases): A = 2.18ms, B = 2.19ms, saved = -9359.5ns (0.996x)
Result sanity (rel. error vs exact): worst growth in `mivec/sg/cc-exp/b1/d20/S7/n300`: A 3.66e-02 -> B 3.66e-02 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.0 MiB | 12.9 MiB | 0.997 | 2.2% / 3.3% | ~ |

Peak memory (common cases): geomean B/A = 0.997; largest B/A: `mivec/sg/cc-exp/b1/d20/S7/n300` 13.0 MiB -> 12.9 MiB (0.997x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.1 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.4%, 0.0%, 0.2%, 0.2%, 1.2%, 1.1%, 1.9%
Round durations (s): 0, 0, 0, 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

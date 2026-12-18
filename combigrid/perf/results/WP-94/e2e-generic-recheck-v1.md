A/B `e2e`: A=`WP-94-before` B=`WP-94-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.13ms | 22.23ms | 0.995 | [0.990, 1.000] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.02ms | 22.12ms | 0.995 | [0.990, 1.000] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 71.76us | 71.94us | 1.018 | [0.799, 1.295] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.57ms | 106.27ms | 1.030 | [0.993, 1.069] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.44ms | 106.14ms | 1.030 | [0.993, 1.069] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 81.99us | 81.23us | 1.023 | [0.863, 1.212] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.61ms | 7.54ms | 1.008 | [0.950, 1.071] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.52ms | 7.44ms | 1.009 | [0.949, 1.072] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 65.41us | 65.69us | 0.998 | [0.901, 1.105] | ~ (noise) |

Sum of medians (total, common cases): A = 137.31ms, B = 136.04ms, saved = 1.27ms (1.009x)
Result sanity (rel. error vs exact): worst growth in `interp/sg/cheb1/b0/d3/L6/p64`: A 1.92e-13 -> B 1.92e-13 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| interp/sg/cheb1/b0/d3/L6/p64 | 12.7 MiB | 12.9 MiB | 1.015 | 2.5% / 4.1% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.7 MiB | 12.8 MiB | 1.009 | 3.8% / 2.8% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.9 MiB | 1.018 | 1.6% / 2.2% | ~ |

Peak memory (common cases): geomean B/A = 1.014; largest B/A: `interp/sg/equi/b0/d3/L5/p64` 12.7 MiB -> 12.9 MiB (1.018x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.0%, 0.2%, 0.2%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 11s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

A/B `e2e`: A=`WP-139d-before` B=`WP-139d-after`, 16 thread(s), 15 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.15ms | 97.07ms | 0.903 | [0.448, 1.818] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.24ms | 17.29ms | 0.998 | [0.976, 1.020] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.20ms | 70.16ms | 0.768 | [0.123, 4.782] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 6.75ms | 3.53ms | 1.455 | [0.327, 6.478] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.22ms | 1.24ms | 0.995 | [0.948, 1.043] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 1.46ms | 485.11us | 1.467 | [0.152, 14.112] | ~ (noise) |

Sum of medians (total, common cases): A = 26.90ms, B = 100.59ms, saved = -73689475.0ns (0.267x)
Result sanity (rel. error vs exact): worst growth in `mivec/sg/cc-exp/b1/d15/S10/n300`: A 1.92e-03 -> B 1.92e-03 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.3 MiB | 0.996 | 1.9% / 2.8% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.3 MiB | 13.2 MiB | 0.994 | 3.1% / 3.2% | ~ |

Peak memory (common cases): geomean B/A = 0.995; largest B/A: `mivec/sg/cc-exp/b1/d15/S10/n300` 13.4 MiB -> 13.3 MiB (0.996x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.3%, 0.2%, 0.1%, 0.1%, 0.2%, 0.2%, 0.0%, 1.0%, 0.0%, 0.2%, 0.0%, 0.3%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 10s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

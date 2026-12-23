A/B `e2e`: A=`WP-141-before` B=`WP-141-after`, 16 thread(s), 12 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 266.06ms | 263.05ms | 1.012 | [0.957, 1.070] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 246.48ms | 242.62ms | 1.018 | [0.963, 1.077] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.97ms | 15.99ms | 1.034 | [0.980, 1.092] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 437.27ms | 441.92ms | 0.982 | [0.947, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 383.85ms | 385.35ms | 0.985 | [0.943, 1.029] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 52.55ms | 58.79ms | 0.971 | [0.902, 1.045] | ~ (noise) |

Sum of medians (total, common cases): A = 703.32ms, B = 704.97ms, saved = -1640880.0ns (0.998x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 94.8 MiB | 104.8 MiB | 1.105 | 18.8% / 17.7% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 175.8 MiB | 173.9 MiB | 0.989 | 13.8% / 11.6% | ~ |

Peak memory (common cases): geomean B/A = 1.045; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 94.8 MiB -> 104.8 MiB (1.105x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 11.0 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.1%, 0.1%, 0.1%, 0.2%, 0.1%, 0.1%, 0.0%, 0.1%, 0.1%, 0.1%
Round durations (s): 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

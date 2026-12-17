A/B `e2e`: A=`WP-128-before` B=`WP-128-v1-nodegate`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.77ms | 255.79ms | 0.994 | [0.923, 1.070] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 240.03ms | 239.05ms | 0.993 | [0.922, 1.071] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 245.26ms | 243.28ms | 1.016 | [0.994, 1.039] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.82ms | 242.90ms | 1.016 | [0.993, 1.039] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.48ms | 492.16ms | 1.008 | [0.998, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 493.95ms | 491.72ms | 1.007 | [0.998, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 904.60ms | 912.64ms | 1.003 | [0.973, 1.034] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 904.34ms | 910.91ms | 1.004 | [0.974, 1.034] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 243.97ms | 241.88ms | 1.006 | [0.992, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 241.88ms | 239.80ms | 1.006 | [0.994, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 488.16ms | 490.16ms | 0.983 | [0.961, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 483.19ms | 485.23ms | 0.983 | [0.960, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 208.43ms | 208.49ms | 1.000 | [0.978, 1.023] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.29ms | 201.98ms | 0.997 | [0.968, 1.027] | ~ (noise) |

Sum of medians (total, common cases): A = 2.842s, B = 2.844s, saved = -2740694.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 95.6 MiB | 106.5 MiB | 1.114 | 26.8% / 21.1% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.3 MiB | 13.0 MiB | 0.978 | 2.6% / 1.6% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.3 MiB | 13.0 MiB | 0.978 | 2.5% / 1.5% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.4 MiB | 12.8 MiB | 0.955 | 2.5% / 3.1% | MEM- |
| quad/sg/equi-exp/b1/d10/L7 | 13.8 MiB | 13.9 MiB | 1.004 | 1.4% / 2.5% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.2 MiB | 16.2 MiB | 1.000 | 2.5% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.1 MiB | 17.2 MiB | 1.004 | 1.7% / 1.8% | ~ |

Peak memory (common cases): geomean B/A = 1.003; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 95.6 MiB -> 106.5 MiB (1.114x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 3.2%, 2.1%, 0.8%, 0.6%, 0.5%, 2.5%, 3.1%
Round durations (s): 13, 13, 13, 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 103s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

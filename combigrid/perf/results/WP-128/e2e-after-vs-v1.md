A/B `e2e`: A=`WP-128-v1-nodegate` B=`WP-128-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.97ms | 258.59ms | 1.015 | [0.942, 1.092] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 242.02ms | 242.74ms | 1.016 | [0.943, 1.095] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 248.56ms | 246.75ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 248.17ms | 246.38ms | 0.997 | [0.986, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 499.11ms | 499.48ms | 1.012 | [0.975, 1.050] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 498.68ms | 498.99ms | 1.007 | [0.981, 1.035] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 900.49ms | 906.86ms | 0.997 | [0.982, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 900.25ms | 906.62ms | 1.001 | [0.985, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.63ms | 245.76ms | 0.965 | [0.932, 0.998] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.49ms | 243.62ms | 0.970 | [0.938, 1.002] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 495.76ms | 494.75ms | 1.010 | [0.975, 1.046] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 490.89ms | 489.84ms | 1.010 | [0.975, 1.046] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 211.18ms | 211.34ms | 0.964 | [0.895, 1.038] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 204.64ms | 204.62ms | 0.982 | [0.947, 1.018] | ~ (noise) |

Sum of medians (total, common cases): A = 2.854s, B = 2.864s, saved = -9815041.0ns (0.997x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 99.7 MiB | 106.4 MiB | 1.067 | 21.1% / 17.1% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.008 | 1.3% / 2.4% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.001 | 3.9% / 1.8% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 12.8 MiB | 0.996 | 1.6% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 13.8 MiB | 0.993 | 2.1% / 2.8% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.2 MiB | 1.002 | 1.5% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.1 MiB | 0.996 | 1.5% / 1.1% | ~ |

Peak memory (common cases): geomean B/A = 1.009; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 99.7 MiB -> 106.4 MiB (1.067x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 4.1%, 1.1%, 0.5%, 0.5%, 1.4%, 4.7%, 2.0%, 0.4%
Round durations (s): 13, 13, 13, 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 104s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

A/B `e2e`: A=`WP-106-before` B=`WP-106-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.06ms | 260.64ms | 0.977 | [0.876, 1.091] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.11ms | 244.55ms | 0.977 | [0.875, 1.092] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.02ms | 16.23ms | 0.978 | [0.878, 1.088] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.76ms | 244.49ms | 1.000 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.32ms | 244.05ms | 1.000 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 379.44us | 392.30us | 0.967 | [0.848, 1.104] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.17ms | 492.23ms | 1.002 | [0.992, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 493.69ms | 491.74ms | 1.002 | [0.992, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 402.84us | 407.80us | 0.978 | [0.919, 1.040] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 899.69ms | 893.31ms | 1.008 | [1.002, 1.014] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 899.46ms | 893.06ms | 1.008 | [1.001, 1.014] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 197.51us | 207.99us | 0.970 | [0.814, 1.154] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.00ms | 239.95ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.96ms | 237.87ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.70ms | 1.71ms | 0.988 | [0.817, 1.195] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.68ms | 485.82ms | 1.001 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.73ms | 481.00ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.59ms | 3.57ms | 1.083 | [0.881, 1.330] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.95ms | 207.50ms | 1.001 | [0.989, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.90ms | 201.45ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.48ms | 4.50ms | 0.993 | [0.735, 1.342] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.381s | 2.382s | 1.000 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.380s | 2.381s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 430.57us | 432.38us | 0.993 | [0.894, 1.103] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 441.21ms | 443.13ms | 0.978 | [0.923, 1.036] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 382.44ms | 383.45ms | 0.982 | [0.915, 1.055] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.67ms | 59.56ms | 0.949 | [0.809, 1.112] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.30ms | 72.08ms | 0.999 | [0.985, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.25ms | 71.00ms | 0.999 | [0.984, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.05ms | 1.015 | [0.952, 1.081] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.35ms | 318.98ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.91ms | 318.56ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 374.49us | 395.30us | 0.963 | [0.899, 1.031] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.31ms | 688.59ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 686.81ms | 688.10ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 407.80us | 408.78us | 1.002 | [0.929, 1.080] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.308s | 1.307s | 1.002 | [0.996, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.308s | 1.306s | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 207.57us | 201.91us | 1.003 | [0.755, 1.333] | ~ (noise) |

Sum of medians (total, common cases): A = 8.036s, B = 8.035s, saved = 685.98us (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 106.0 MiB | 102.8 MiB | 0.969 | 2.4% / 20.2% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.3 MiB | 1.018 | 1.3% / 4.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.010 | 0.9% / 1.8% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.2 MiB | 1.022 | 3.0% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.7 MiB | 13.8 MiB | 1.005 | 1.3% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.9 MiB | 15.9 MiB | 1.004 | 0.8% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.9 MiB | 17.0 MiB | 1.005 | 1.6% / 1.6% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 13.2 MiB | 1.016 | 4.8% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 172.0 MiB | 177.7 MiB | 1.033 | 14.1% / 9.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.1 MiB | 15.1 MiB | 1.002 | 7.6% / 9.3% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.3 MiB | 13.3 MiB | 0.997 | 3.6% / 4.1% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 0.995 | 2.7% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 1.002 | 2.7% / 2.5% | ~ |

Peak memory (common cases): geomean B/A = 1.006; largest B/A: `quad/sg/cc-uq/b0/d2/L20` 172.0 MiB -> 177.7 MiB (1.033x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 34, 34, 34, 34, 34 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 172s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

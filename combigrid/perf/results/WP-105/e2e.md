A/B `e2e`: A=`WP-105-before` B=`WP-105-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.60ms | 253.10ms | 0.997 | [0.893, 1.112] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 236.07ms | 237.68ms | 0.993 | [0.888, 1.109] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.93ms | 15.42ms | 1.062 | [0.954, 1.183] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.96ms | 247.36ms | 0.991 | [0.980, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.10ms | 245.55ms | 0.990 | [0.979, 1.002] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.86ms | 1.78ms | 1.068 | [0.646, 1.766] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.81ms | 492.30ms | 1.005 | [0.994, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.01ms | 490.69ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.59ms | 1.50ms | 1.175 | [0.774, 1.785] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 900.61ms | 898.66ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 898.32ms | 896.35ms | 1.003 | [0.997, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.14ms | 2.26ms | 0.962 | [0.807, 1.145] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.03ms | 241.06ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.97ms | 238.89ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.47ms | 1.45ms | 0.931 | [0.756, 1.145] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.32ms | 490.12ms | 0.998 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.91ms | 481.43ms | 0.998 | [0.984, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.19ms | 6.26ms | 0.991 | [0.885, 1.110] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.70ms | 213.15ms | 1.022 | [0.957, 1.092] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.53ms | 202.22ms | 1.022 | [0.954, 1.096] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 8.36ms | 8.19ms | 1.023 | [0.757, 1.383] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.383s | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.381s | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.71ms | 1.70ms | 1.028 | [0.925, 1.142] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 437.07ms | 436.57ms | 1.014 | [0.913, 1.127] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 381.88ms | 382.15ms | 1.017 | [0.917, 1.127] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 52.76ms | 58.30ms | 0.978 | [0.846, 1.130] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.97ms | 71.95ms | 1.000 | [0.984, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.96ms | 70.94ms | 1.000 | [0.984, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 988.39us | 985.94us | 1.003 | [0.979, 1.028] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 322.50ms | 319.93ms | 1.017 | [0.980, 1.056] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 320.73ms | 317.53ms | 1.017 | [0.982, 1.053] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.81ms | 1.74ms | 1.112 | [0.538, 2.300] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 688.23ms | 685.42ms | 1.004 | [1.000, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 686.58ms | 683.85ms | 1.004 | [0.998, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.57ms | 1.52ms | 1.234 | [0.763, 1.995] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.309s | 1.300s | 1.006 | [1.000, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.306s | 1.298s | 1.005 | [1.000, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.34ms | 2.08ms | 1.374 | [0.914, 2.065] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.75ms | 663.33ms | 0.987 | [0.935, 1.041] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.74ms | 660.08ms | 0.985 | [0.934, 1.040] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 3.46ms | 2.68ms | 1.274 | [0.914, 1.776] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.28ms | 322.21ms | 1.000 | [0.984, 1.016] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.37ms | 314.37ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.32ms | 7.28ms | 1.016 | [0.982, 1.051] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.61ms | 19.68ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.01ms | 17.06ms | 0.996 | [0.947, 1.048] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.45ms | 2.47ms | 0.994 | [0.987, 1.002] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.18ms | 2.19ms | 0.983 | [0.969, 0.997] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.996 | [0.920, 1.079] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 831.75us | 847.71us | 0.960 | [0.918, 1.004] | ~ (noise) |

Sum of medians (total, common cases): A = 9.046s, B = 9.040s, saved = 5.76ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 105.9 MiB | 91.6 MiB | 0.865 | 20.1% / 10.1% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.003 | 2.0% / 3.1% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 13.1 MiB | 1.011 | 4.2% / 2.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 1.000 | 1.7% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.6 MiB | 1.002 | 2.5% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.7 MiB | 18.9 MiB | 1.008 | 1.3% / 1.2% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.8 MiB | 20.8 MiB | 1.002 | 0.8% / 0.4% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.008 | 4.5% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 173.0 MiB | 171.2 MiB | 0.990 | 12.7% / 9.5% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.1 MiB | 14.9 MiB | 0.991 | 3.7% / 3.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.2 MiB | 1.002 | 2.7% / 3.2% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.007 | 2.1% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.1 MiB | 0.992 | 1.8% / 2.6% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.7 MiB | 1.002 | 1.8% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.3 MiB | 15.4 MiB | 1.003 | 1.4% / 2.4% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.5 MiB | 13.5 MiB | 1.003 | 1.3% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.9 MiB | 1.001 | 2.2% / 0.9% | ~ |

Peak memory (common cases): geomean B/A = 0.993; largest B/A: `quad/sg/equi-exp/b0/d7/L7` 12.9 MiB -> 13.1 MiB (1.011x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.1 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.3%, 0.3%
Round durations (s): 40, 40, 40, 40, 40 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 198s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

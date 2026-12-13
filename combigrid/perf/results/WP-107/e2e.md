A/B `e2e`: A=`WP-107-before` B=`WP-107-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.55ms | 259.20ms | 0.991 | [0.888, 1.105] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 236.72ms | 242.75ms | 0.987 | [0.884, 1.103] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.86ms | 16.15ms | 1.038 | [0.932, 1.155] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.46ms | 244.45ms | 1.003 | [0.992, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.01ms | 243.99ms | 1.003 | [0.992, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 395.79us | 405.98us | 0.997 | [0.874, 1.138] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.12ms | 492.31ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.65ms | 491.85ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 423.93us | 413.53us | 0.711 | [0.260, 1.943] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.53ms | 893.91ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 892.29ms | 893.68ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 192.97us | 200.02us | 0.983 | [0.826, 1.171] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.63ms | 239.88ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.56ms | 237.82ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.69ms | 1.69ms | 1.009 | [0.834, 1.220] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.65ms | 486.11ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.72ms | 481.27ms | 0.999 | [0.985, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.60ms | 3.56ms | 1.013 | [0.904, 1.135] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.67ms | 207.42ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.61ms | 201.34ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.47ms | 4.49ms | 0.997 | [0.738, 1.348] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.382s | 2.383s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 432.80us | 428.96us | 1.008 | [0.908, 1.120] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 442.55ms | 439.89ms | 1.001 | [0.931, 1.076] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 381.03ms | 383.01ms | 0.998 | [0.915, 1.089] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 52.44ms | 51.39ms | 1.040 | [0.900, 1.202] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.87ms | 72.45ms | 0.952 | [0.848, 1.070] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.72ms | 71.38ms | 0.952 | [0.846, 1.071] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.06ms | 0.993 | [0.965, 1.022] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.47ms | 319.52ms | 1.002 | [0.990, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.05ms | 319.06ms | 1.002 | [0.990, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 399.70us | 385.45us | 0.992 | [0.896, 1.100] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 689.36ms | 686.24ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 688.85ms | 685.75ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 417.30us | 419.88us | 1.007 | [0.934, 1.086] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.301s | 1.305s | 0.998 | [0.993, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.300s | 1.304s | 0.998 | [0.993, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 209.66us | 215.81us | 1.004 | [0.756, 1.335] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.72ms | 654.87ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.21ms | 651.32ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.50ms | 1.50ms | 1.004 | [0.985, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.67ms | 323.93ms | 0.998 | [0.981, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.37ms | 313.44ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.36ms | 4.37ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 99.48ms | 99.81ms | 0.952 | [0.856, 1.059] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.02ms | 17.06ms | 0.986 | [0.937, 1.037] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 80.62ms | 80.86ms | 0.800 | [0.474, 1.350] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 17.51ms | 16.90ms | 1.484 | [0.258, 8.529] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.20ms | 1.216 | [0.711, 2.078] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 15.73ms | 15.26ms | 1.461 | [0.221, 9.676] | ~ (noise) |

Sum of medians (total, common cases): A = 9.118s, B = 9.124s, saved = -5894558.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 97.0 MiB | 106.3 MiB | 1.097 | 19.7% / 19.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.003 | 2.4% / 4.1% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.010 | 3.8% / 1.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.3 MiB | 1.016 | 2.1% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.9 MiB | 1.031 | 2.2% / 1.6% | MEM+ |
| quad/sg/equi-exp/b1/d15/L6 | 15.8 MiB | 16.0 MiB | 1.007 | 1.7% / 0.8% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.9 MiB | 16.9 MiB | 0.997 | 1.1% / 2.4% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.005 | 1.6% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 171.3 MiB | 169.1 MiB | 0.987 | 5.1% / 12.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 15.4 MiB | 1.012 | 9.3% / 5.2% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.4 MiB | 13.3 MiB | 0.997 | 3.3% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.4 MiB | 1.012 | 1.9% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 13.3 MiB | 0.994 | 2.8% / 3.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.8 MiB | 13.7 MiB | 0.992 | 1.8% / 2.9% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 15.1 MiB | 1.010 | 2.0% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.2 MiB | 13.3 MiB | 1.003 | 2.1% / 2.5% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.1 MiB | 13.2 MiB | 1.011 | 1.4% / 1.1% | ~ |

Peak memory (common cases): geomean B/A = 1.010; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 97.0 MiB -> 106.3 MiB (1.097x); 1 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 39, 39, 39, 39, 39 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 197s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

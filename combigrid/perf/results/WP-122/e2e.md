A/B `e2e`: A=`WP-122-before` B=`WP-122-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 251.19ms | 253.47ms | 0.996 | [0.893, 1.112] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 235.47ms | 235.41ms | 1.002 | [0.897, 1.120] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.83ms | 18.03ms | 0.913 | [0.820, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.52ms | 244.92ms | 0.994 | [0.983, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.08ms | 244.48ms | 0.994 | [0.983, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 371.76us | 383.92us | 0.982 | [0.860, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.39ms | 493.28ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.91ms | 492.78ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 411.22us | 407.87us | 1.005 | [0.950, 1.064] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 899.08ms | 898.78ms | 0.994 | [0.977, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 898.84ms | 898.52ms | 0.994 | [0.977, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 205.68us | 203.31us | 1.018 | [0.855, 1.213] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.03ms | 240.53ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.00ms | 238.01ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.71ms | 1.72ms | 0.908 | [0.682, 1.209] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.47ms | 485.52ms | 1.002 | [0.989, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.64ms | 480.65ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.59ms | 3.59ms | 1.002 | [0.895, 1.123] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.84ms | 207.77ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.66ms | 201.66ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.48ms | 4.53ms | 0.995 | [0.737, 1.345] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.383s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 418.35us | 426.87us | 0.990 | [0.891, 1.099] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 443.17ms | 442.98ms | 0.990 | [0.939, 1.044] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 383.45ms | 383.47ms | 0.980 | [0.939, 1.023] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.78ms | 51.74ms | 1.014 | [0.877, 1.171] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.88ms | 71.91ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.80ms | 70.81ms | 1.001 | [0.988, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.08ms | 1.06ms | 1.005 | [0.985, 1.026] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.97ms | 318.57ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.54ms | 318.13ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 367.36us | 374.77us | 0.984 | [0.919, 1.054] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 688.31ms | 691.11ms | 0.993 | [0.981, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 687.81ms | 690.61ms | 0.993 | [0.981, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 414.72us | 421.84us | 0.998 | [0.925, 1.076] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.310s | 1.309s | 1.000 | [0.993, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.309s | 1.309s | 1.000 | [0.993, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 206.45us | 212.74us | 0.940 | [0.707, 1.249] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.31ms | 653.81ms | 1.000 | [0.948, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.40ms | 650.31ms | 1.000 | [0.947, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.49ms | 1.49ms | 1.015 | [0.977, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.96ms | 323.60ms | 1.004 | [0.988, 1.021] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.69ms | 313.33ms | 1.004 | [0.981, 1.028] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.35ms | 4.37ms | 0.993 | [0.976, 1.010] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 101.22ms | 20.17ms | 3.521 | [1.423, 8.708] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.13ms | 17.04ms | 1.005 | [0.955, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 80.17ms | 1.45ms | 24.562 | [2.561, 235.549] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 10.76ms | 18.71ms | 0.446 | [0.204, 0.972] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.21ms | 0.709 | [0.275, 1.828] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 9.06ms | 16.99ms | 0.395 | [0.173, 0.900] | SLOWER |

Sum of medians (total, common cases): A = 9.127s, B = 9.057s, saved = 70.63ms (1.008x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 98.9 MiB | 101.8 MiB | 1.030 | 11.6% / 22.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.2 MiB | 1.013 | 1.8% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.006 | 2.1% / 1.5% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.2 MiB | 1.012 | 1.9% / 2.5% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.7 MiB | 13.8 MiB | 1.009 | 2.4% / 1.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.8 MiB | 15.7 MiB | 0.994 | 1.2% / 2.3% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.8 MiB | 16.9 MiB | 1.006 | 1.5% / 1.3% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.002 | 3.2% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 182.5 MiB | 178.4 MiB | 0.977 | 8.9% / 8.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.4 MiB | 15.5 MiB | 1.007 | 5.7% / 8.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.009 | 2.2% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.3 MiB | 1.008 | 2.3% / 2.1% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.3 MiB | 1.007 | 2.1% / 3.1% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.7 MiB | 1.009 | 5.5% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 14.9 MiB | 1.002 | 0.7% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.2 MiB | 13.2 MiB | 1.003 | 2.1% / 0.6% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.0 MiB | 13.0 MiB | 1.002 | 0.9% / 2.6% | ~ |

Peak memory (common cases): geomean B/A = 1.006; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 98.9 MiB -> 101.8 MiB (1.030x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 39, 39, 39, 39, 39 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 197s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

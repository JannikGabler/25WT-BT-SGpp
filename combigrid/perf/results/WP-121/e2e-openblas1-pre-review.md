A/B `e2e`: A=`WP-121-before` B=`WP-121-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.62ms | 251.90ms | 1.003 | [0.898, 1.119] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.72ms | 236.01ms | 1.005 | [0.900, 1.123] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.87ms | 16.17ms | 0.966 | [0.868, 1.076] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 243.99ms | 243.97ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.57ms | 243.55ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 376.79us | 362.06us | 1.033 | [0.905, 1.179] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.18ms | 491.96ms | 1.003 | [0.992, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.62ms | 491.43ms | 1.002 | [0.992, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 520.31us | 458.58us | 1.129 | [1.057, 1.206] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.44ms | 891.86ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 892.21ms | 891.63ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 186.34us | 186.06us | 1.020 | [0.857, 1.215] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.17ms | 240.01ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.74ms | 238.06ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 2.07ms | 1.60ms | 1.281 | [1.059, 1.550] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.11ms | 485.69ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.82ms | 480.66ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.07ms | 3.75ms | 1.360 | [1.214, 1.524] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.13ms | 207.48ms | 1.008 | [0.995, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.52ms | 201.26ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 5.93ms | 4.64ms | 1.278 | [0.946, 1.727] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.381s | 2.381s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.381s | 2.380s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 590.02us | 521.99us | 1.083 | [0.974, 1.203] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 440.06ms | 438.78ms | 0.990 | [0.903, 1.085] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 381.30ms | 384.13ms | 0.981 | [0.888, 1.085] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 54.23ms | 51.36ms | 1.083 | [0.937, 1.251] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.29ms | 71.98ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.22ms | 70.99ms | 1.002 | [0.990, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.03ms | 1.04ms | 0.996 | [0.933, 1.062] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.47ms | 319.12ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.05ms | 318.71ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 367.92us | 365.76us | 1.002 | [0.935, 1.073] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.67ms | 688.14ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 687.03ms | 687.65ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 490.21us | 471.70us | 1.087 | [0.910, 1.299] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.303s | 1.309s | 0.997 | [0.989, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.303s | 1.309s | 0.997 | [0.989, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 193.67us | 185.01us | 1.020 | [0.767, 1.355] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.88ms | 83.79ms | 1.001 | [0.990, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.78ms | 80.82ms | 1.001 | [0.988, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 600.42us | 591.62us | 1.041 | [0.419, 2.587] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.54ms | 196.85ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 195.82ms | 196.04ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 474.15us | 492.73us | 0.967 | [0.750, 1.248] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.135s | 1.136s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.133s | 1.134s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.38ms | 1.28ms | 1.127 | [0.805, 1.578] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.373s | 5.374s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.371s | 5.372s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.34ms | 1.15ms | 1.206 | [0.908, 1.601] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.163s | 1.163s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.145s | 1.148s | 0.997 | [0.993, 1.000] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.14ms | 5.97ms | 1.534 | [1.315, 1.791] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.138s | 1.135s | 1.003 | [1.000, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.106s | 1.107s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 17.25ms | 13.67ms | 1.260 | [1.223, 1.298] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.66ms | 239.68ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.71ms | 239.02ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 559.70us | 564.38us | 0.981 | [0.913, 1.055] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.435s | 1.434s | 1.002 | [0.998, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.433s | 1.432s | 1.002 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.19ms | 937.96us | 1.516 | [0.959, 2.396] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.832s | 6.826s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.829s | 6.824s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 2.10ms | 1.21ms | 1.505 | [0.985, 2.301] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801s | 1.803s | 0.995 | [0.975, 1.016] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.801s | 1.803s | 0.995 | [0.975, 1.016] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 407.52us | 463.46us | 0.874 | [0.795, 0.960] | SLOWER |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.37ms | 656.62ms | 0.998 | [0.946, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.04ms | 653.09ms | 0.998 | [0.946, 1.053] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.73ms | 1.36ms | 2.010 | [1.987, 2.034] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.82ms | 322.77ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.52ms | 313.67ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.68ms | 3.43ms | 2.230 | [2.178, 2.283] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.90ms | 19.99ms | 0.992 | [0.946, 1.040] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.12ms | 17.06ms | 1.013 | [0.963, 1.065] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.55ms | 1.21ms | 1.784 | [1.226, 2.595] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.15ms | 2.24ms | 0.952 | [0.907, 0.998] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.976 | [0.901, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 787.11us | 516.19us | 1.559 | [1.445, 1.681] | faster |

Sum of medians (total, common cases): A = 28.419s, B = 28.414s, saved = 4.68ms (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 98.6 MiB | 91.1 MiB | 0.923 | 15.3% / 12.9% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.4 MiB | 12.3 MiB | 0.991 | 3.7% / 3.2% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.2 MiB | 12.3 MiB | 1.008 | 3.3% / 1.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.3 MiB | 12.3 MiB | 1.001 | 0.9% / 2.7% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.1 MiB | 12.6 MiB | 0.959 | 2.1% / 3.1% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 16.3 MiB | 14.5 MiB | 0.889 | 2.3% / 1.3% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 17.4 MiB | 15.3 MiB | 0.883 | 2.1% / 2.3% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 12.3 MiB | 12.4 MiB | 1.003 | 1.8% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 170.1 MiB | 173.2 MiB | 1.019 | 14.7% / 15.1% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 13.8 MiB | 13.9 MiB | 1.007 | 5.1% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 12.4 MiB | 12.4 MiB | 0.992 | 0.9% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 12.4 MiB | 12.4 MiB | 1.000 | 2.3% / 4.2% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.3 MiB | 12.4 MiB | 1.013 | 2.6% / 0.7% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.2 MiB | 44.0 MiB | 0.995 | 1.8% / 1.2% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.4 MiB | 18.9 MiB | 1.027 | 8.5% / 4.8% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.5 MiB | 27.8 MiB | 0.976 | 3.1% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.8 MiB | 26.6 MiB | 0.995 | 4.4% / 6.5% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 51.0 MiB | 48.3 MiB | 0.948 | 0.3% / 0.7% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 83.7 MiB | 79.3 MiB | 0.947 | 0.4% / 0.2% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 18.4 MiB | 19.1 MiB | 1.035 | 1.9% / 2.6% | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.0 MiB | 27.6 MiB | 0.987 | 2.0% / 9.9% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.5 MiB | 27.0 MiB | 0.981 | 7.9% / 4.8% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.1 MiB | 12.2 MiB | 1.010 | 5.8% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.3 MiB | 12.5 MiB | 1.020 | 2.7% / 3.3% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 13.6 MiB | 13.6 MiB | 1.004 | 1.4% / 1.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.0 MiB | 12.4 MiB | 1.030 | 3.3% / 7.6% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 11.9 MiB | 12.2 MiB | 1.022 | 1.6% / 1.7% | ~ |

Peak memory (common cases): geomean B/A = 0.987; largest B/A: `quad/dsg/cc-uq/b0/d5/L12` 18.4 MiB -> 19.1 MiB (1.035x); 1 MEM+, 5 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.6 MiB, B 9.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 115, 115, 115, 115, 115 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 573s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `e2e`: A=`WP-121-before` B=`WP-121-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.55ms | 251.48ms | 1.025 | [0.919, 1.144] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.27ms | 234.99ms | 1.031 | [0.923, 1.152] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.67ms | 16.61ms | 0.945 | [0.849, 1.052] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.19ms | 244.74ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.74ms | 244.35ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 373.93us | 365.27us | 1.037 | [0.909, 1.184] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 491.77ms | 493.20ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.17ms | 492.67ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 511.94us | 492.24us | 1.035 | [0.966, 1.109] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 891.75ms | 898.84ms | 0.992 | [0.986, 0.998] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 891.51ms | 898.60ms | 0.992 | [0.986, 0.998] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | generation | 191.08us | 191.92us | 0.984 | [0.827, 1.172] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.38ms | 239.86ms | 1.002 | [0.998, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.94ms | 237.82ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 2.08ms | 1.69ms | 1.235 | [1.021, 1.494] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.13ms | 485.53ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.80ms | 480.68ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.07ms | 3.60ms | 1.409 | [1.257, 1.578] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 210.06ms | 207.46ms | 1.012 | [0.999, 1.025] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.61ms | 201.45ms | 1.005 | [0.999, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 5.89ms | 4.45ms | 1.314 | [0.972, 1.775] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.385s | 2.381s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.384s | 2.381s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 547.48us | 485.19us | 1.142 | [0.976, 1.335] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 438.34ms | 434.57ms | 1.022 | [0.950, 1.101] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 381.46ms | 383.04ms | 1.022 | [0.941, 1.110] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.28ms | 51.47ms | 0.992 | [0.858, 1.146] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.04ms | 72.21ms | 1.029 | [0.946, 1.119] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.97ms | 71.17ms | 1.003 | [0.987, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.09ms | 1.04ms | 1.619 | [0.440, 5.958] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.02ms | 318.94ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.61ms | 318.53ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 365.69us | 366.38us | 0.989 | [0.923, 1.059] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 685.34ms | 692.68ms | 0.990 | [0.980, 1.000] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.77ms | 692.16ms | 0.990 | [0.980, 1.000] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 490.07us | 495.03us | 1.019 | [0.928, 1.119] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.305s | 1.310s | 0.998 | [0.988, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.304s | 1.310s | 0.996 | [0.990, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 199.88us | 194.58us | 2.227 | [0.249, 19.882] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.88ms | 85.84ms | 0.979 | [0.971, 0.988] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 81.13ms | 82.72ms | 0.981 | [0.972, 0.989] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 579.19us | 628.43us | 0.771 | [0.252, 2.360] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.56ms | 204.68ms | 0.961 | [0.951, 0.971] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 195.71ms | 203.81ms | 0.961 | [0.952, 0.970] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 474.78us | 470.38us | 1.010 | [0.783, 1.303] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.136s | 1.180s | 0.962 | [0.958, 0.967] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.133s | 1.179s | 0.962 | [0.958, 0.966] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.76ms | 1.01ms | 1.414 | [1.093, 1.829] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.373s | 5.537s | 0.970 | [0.967, 0.974] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.371s | 5.534s | 0.970 | [0.966, 0.974] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.34ms | 1.21ms | 1.347 | [0.586, 3.096] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.165s | 1.189s | 0.979 | [0.976, 0.983] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.146s | 1.174s | 0.976 | [0.973, 0.980] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.08ms | 5.52ms | 1.642 | [1.407, 1.917] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.138s | 1.148s | 0.991 | [0.987, 0.995] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.105s | 1.120s | 0.986 | [0.983, 0.990] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 17.29ms | 13.19ms | 1.314 | [1.275, 1.354] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.91ms | 247.52ms | 0.970 | [0.966, 0.973] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.01ms | 246.84ms | 0.969 | [0.965, 0.972] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 564.87us | 571.93us | 0.986 | [0.918, 1.060] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.435s | 1.482s | 0.967 | [0.963, 0.971] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.433s | 1.480s | 0.967 | [0.963, 0.971] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.17ms | 1.36ms | 0.957 | [0.759, 1.206] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.824s | 6.982s | 0.977 | [0.971, 0.983] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.821s | 6.981s | 0.977 | [0.973, 0.981] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 2.09ms | 1.17ms | 1.913 | [0.967, 3.786] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.802s | 1.804s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.802s | 1.803s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 398.93us | 396.70us | 1.001 | [0.909, 1.103] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.51ms | 654.07ms | 1.002 | [0.950, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.20ms | 650.37ms | 1.002 | [0.950, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.73ms | 1.50ms | 1.824 | [1.799, 1.850] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.96ms | 324.35ms | 0.991 | [0.975, 1.008] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.79ms | 313.62ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.63ms | 4.50ms | 1.695 | [1.674, 1.716] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.92ms | 20.53ms | 0.973 | [0.966, 0.980] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.11ms | 17.14ms | 1.000 | [0.950, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.56ms | 1.50ms | 1.727 | [1.627, 1.833] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.15ms | 2.32ms | 0.924 | [0.915, 0.933] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.997 | [0.920, 1.079] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 779.77us | 579.33us | 1.339 | [1.297, 1.382] | faster |

Sum of medians (total, common cases): A = 28.419s, B = 28.891s, saved = -472584736.0ns (0.984x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 98.9 MiB | 90.2 MiB | 0.912 | 19.6% / 11.2% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.2 MiB | 12.5 MiB | 1.023 | 2.2% / 1.4% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.3 MiB | 12.1 MiB | 0.986 | 3.2% / 3.4% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.2 MiB | 12.3 MiB | 1.009 | 3.8% / 2.9% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.1 MiB | 12.6 MiB | 0.965 | 2.6% / 2.1% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 16.3 MiB | 14.6 MiB | 0.895 | 2.1% / 1.2% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 17.3 MiB | 15.4 MiB | 0.892 | 2.1% / 0.8% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 12.4 MiB | 12.2 MiB | 0.990 | 2.8% / 4.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 167.0 MiB | 170.2 MiB | 1.019 | 4.8% / 7.3% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 13.9 MiB | 13.7 MiB | 0.992 | 2.7% / 4.7% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 12.3 MiB | 12.6 MiB | 1.021 | 2.9% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 12.3 MiB | 12.3 MiB | 1.000 | 1.8% / 3.1% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.5 MiB | 12.5 MiB | 1.005 | 1.6% / 2.9% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.3 MiB | 44.4 MiB | 1.002 | 1.8% / 2.5% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.5 MiB | 18.6 MiB | 1.003 | 6.0% / 3.6% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 27.6 MiB | 27.5 MiB | 0.997 | 7.3% / 2.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.4 MiB | 26.1 MiB | 0.991 | 7.3% / 3.8% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 51.0 MiB | 48.2 MiB | 0.945 | 0.3% / 0.2% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 83.7 MiB | 79.2 MiB | 0.947 | 0.3% / 0.2% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 18.5 MiB | 19.2 MiB | 1.037 | 1.9% / 2.3% | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.0 MiB | 28.2 MiB | 1.004 | 2.8% / 8.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.9 MiB | 26.7 MiB | 0.956 | 2.5% / 5.8% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.2 MiB | 12.3 MiB | 1.009 | 4.2% / 3.2% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.3 MiB | 12.5 MiB | 1.014 | 2.2% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 13.6 MiB | 13.6 MiB | 0.994 | 2.9% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 11.8 MiB | 12.0 MiB | 1.017 | 5.4% / 1.8% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.0 MiB | 12.0 MiB | 1.000 | 3.7% / 2.4% | ~ |

Peak memory (common cases): geomean B/A = 0.985; largest B/A: `quad/dsg/cc-uq/b0/d5/L12` 18.5 MiB -> 19.2 MiB (1.037x); 1 MEM+, 5 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.6 MiB, B 9.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 116, 116, 116, 116, 116 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 578s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

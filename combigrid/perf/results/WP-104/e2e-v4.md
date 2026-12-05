A/B `e2e`: A=`WP-104-before` B=`WP-104-after-v4`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 261.32ms | 255.13ms | 1.030 | [0.923, 1.150] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 244.63ms | 239.24ms | 1.032 | [0.923, 1.153] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.02ms | 16.26ms | 1.012 | [0.869, 1.179] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 247.01ms | 245.55ms | 1.011 | [0.987, 1.036] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.57ms | 243.50ms | 1.015 | [0.992, 1.037] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.41ms | 1.66ms | 0.692 | [0.426, 1.123] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.41ms | 491.76ms | 1.018 | [0.987, 1.050] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.89ms | 490.22ms | 1.018 | [0.987, 1.051] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.38ms | 1.42ms | 0.957 | [0.884, 1.036] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 897.69ms | 892.25ms | 1.007 | [1.001, 1.013] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 895.52ms | 890.16ms | 1.008 | [1.001, 1.014] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 1.98ms | 2.00ms | 0.887 | [0.545, 1.442] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 241.10ms | 240.54ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.99ms | 238.53ms | 1.002 | [0.993, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.37ms | 1.38ms | 0.997 | [0.825, 1.206] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 490.30ms | 489.22ms | 1.004 | [0.991, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.91ms | 480.99ms | 1.003 | [0.989, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.99ms | 5.98ms | 1.010 | [0.902, 1.132] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 216.39ms | 213.77ms | 1.008 | [0.942, 1.078] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 205.47ms | 202.91ms | 1.001 | [0.950, 1.055] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.95ms | 7.95ms | 1.109 | [0.697, 1.764] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.397s | 2.387s | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.395s | 2.384s | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.55ms | 1.56ms | 1.288 | [0.743, 2.232] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 428.82ms | 443.34ms | 0.949 | [0.857, 1.052] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 371.73ms | 383.70ms | 0.946 | [0.850, 1.052] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 59.10ms | 53.39ms | 1.022 | [0.844, 1.237] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.23ms | 71.86ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.09ms | 70.86ms | 1.005 | [0.992, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 969.11us | 980.01us | 0.990 | [0.938, 1.045] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.67ms | 319.48ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.01ms | 317.77ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.57ms | 1.49ms | 1.057 | [0.566, 1.972] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 685.85ms | 684.73ms | 0.997 | [0.979, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.26ms | 683.04ms | 0.998 | [0.980, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.53ms | 1.52ms | 0.837 | [0.506, 1.384] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.301s | 1.303s | 0.997 | [0.986, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.298s | 1.300s | 0.996 | [0.985, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 3.61ms | 1.87ms | 1.398 | [0.888, 2.200] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.23ms | 82.99ms | 1.004 | [0.997, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.32ms | 79.94ms | 1.004 | [0.995, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 572.97us | 558.17us | 1.028 | [0.305, 3.460] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.80ms | 197.14ms | 0.979 | [0.931, 1.031] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 195.94ms | 196.21ms | 0.979 | [0.930, 1.031] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 502.99us | 520.94us | 0.975 | [0.756, 1.258] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.144s | 1.138s | 1.002 | [0.988, 1.017] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.143s | 1.137s | 1.002 | [0.988, 1.017] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 323.92us | 334.19us | 0.834 | [0.455, 1.527] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.385s | 5.387s | 0.998 | [0.989, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.383s | 5.385s | 0.998 | [0.989, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 363.66us | 562.64us | 0.879 | [0.412, 1.876] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166s | 1.167s | 1.000 | [0.988, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.151s | 1.152s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.10ms | 6.35ms | 0.869 | [0.436, 1.735] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.144s | 1.002 | [0.982, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.125s | 1.115s | 1.002 | [0.982, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.38ms | 13.36ms | 1.001 | [0.971, 1.031] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.81ms | 240.52ms | 0.996 | [0.992, 1.000] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.78ms | 239.44ms | 0.996 | [0.992, 1.000] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 609.08us | 601.12us | 1.008 | [0.938, 1.083] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.438s | 1.438s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.437s | 1.437s | 1.000 | [0.993, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 267.00us | 301.50us | 0.730 | [0.140, 3.820] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.838s | 6.845s | 0.993 | [0.973, 1.014] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.836s | 6.844s | 0.993 | [0.973, 1.014] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 527.30us | 370.86us | 1.196 | [0.782, 1.828] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 671.72ms | 656.62ms | 1.016 | [0.963, 1.072] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 668.39ms | 653.48ms | 1.016 | [0.963, 1.072] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.58ms | 2.60ms | 1.011 | [0.968, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.13ms | 321.45ms | 0.998 | [0.965, 1.032] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 315.48ms | 313.79ms | 1.005 | [0.982, 1.030] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.05ms | 7.10ms | 0.816 | [0.468, 1.423] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.60ms | 19.64ms | 0.725 | [0.297, 1.772] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.08ms | 17.07ms | 1.001 | [0.951, 1.053] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.36ms | 2.38ms | 0.492 | [0.069, 3.485] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.12ms | 2.11ms | 1.098 | [0.803, 1.500] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 1.026 | [0.943, 1.117] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 770.97us | 765.04us | 1.178 | [0.656, 2.115] | ~ (noise) |

Sum of medians (total, common cases): A = 26.714s, B = 26.677s, saved = 36.50ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 102.1 MiB | 105.7 MiB | 1.035 | 25.0% / 17.8% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.9 MiB | 13.0 MiB | 1.008 | 2.0% / 2.6% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.007 | 2.1% / 2.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.1 MiB | 1.009 | 2.3% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.5 MiB | 0.998 | 3.5% / 2.1% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.6 MiB | 18.5 MiB | 0.996 | 1.5% / 1.0% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.3 MiB | 20.3 MiB | 0.997 | 0.3% / 0.5% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 12.9 MiB | 0.992 | 2.4% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 178.4 MiB | 183.8 MiB | 1.030 | 10.8% / 10.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.4 MiB | 15.0 MiB | 0.978 | 4.0% / 2.7% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.3 MiB | 13.1 MiB | 0.986 | 2.1% / 4.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.006 | 1.8% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 0.999 | 1.6% / 0.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.2 MiB | 45.0 MiB | 0.996 | 2.2% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.8 MiB | 1.009 | 2.8% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.8 MiB | 29.1 MiB | 0.975 | 8.0% / 5.8% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.2 MiB | 28.4 MiB | 1.045 | 7.0% / 6.5% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.3 MiB | 54.4 MiB | 1.002 | 0.5% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.4 MiB | 1.002 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 18.8 MiB | 0.993 | 2.8% / 1.5% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.5 MiB | 29.1 MiB | 0.985 | 7.6% / 7.7% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.3 MiB | 28.3 MiB | 0.999 | 6.0% / 6.4% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.7 MiB | 13.4 MiB | 0.985 | 2.8% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.2 MiB | 15.2 MiB | 0.999 | 1.6% / 0.9% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.5 MiB | 1.005 | 2.1% / 0.8% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.7 MiB | 0.994 | 2.7% / 2.3% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 27.2 MiB -> 28.4 MiB (1.045x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.4%, 0.5%, 0.6%, 0.6%
Round durations (s): 112, 112, 112, 112, 112 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 561s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

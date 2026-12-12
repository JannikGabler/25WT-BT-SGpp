A/B `e2e`: A=`WP-126-before` B=`WP-126-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 250.30ms | 252.85ms | 0.990 | [0.887, 1.104] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 234.68ms | 237.19ms | 0.995 | [0.890, 1.111] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.28ms | 17.71ms | 0.982 | [0.882, 1.094] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.63ms | 244.94ms | 1.006 | [0.983, 1.029] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.21ms | 244.51ms | 1.006 | [0.983, 1.029] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 362.19us | 368.06us | 0.979 | [0.858, 1.117] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.18ms | 495.39ms | 1.014 | [0.984, 1.045] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.62ms | 494.92ms | 1.013 | [0.985, 1.041] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 479.18us | 395.93us | 1.765 | [0.603, 5.169] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 898.50ms | 904.16ms | 0.995 | [0.989, 1.000] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 898.26ms | 903.91ms | 0.995 | [0.988, 1.001] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 199.54us | 191.99us | 1.031 | [0.866, 1.227] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.84ms | 239.93ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.80ms | 237.89ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.69ms | 1.70ms | 0.978 | [0.809, 1.183] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.13ms | 485.63ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.31ms | 480.72ms | 1.003 | [0.989, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.58ms | 3.66ms | 0.975 | [0.871, 1.092] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.51ms | 207.74ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.50ms | 201.65ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.47ms | 4.56ms | 0.977 | [0.723, 1.321] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.382s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.381s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 432.18us | 420.37us | 1.085 | [0.960, 1.227] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 437.62ms | 433.06ms | 1.023 | [0.976, 1.071] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 382.57ms | 376.82ms | 1.022 | [0.993, 1.052] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 55.72ms | 51.40ms | 1.046 | [0.905, 1.209] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.60ms | 72.27ms | 1.005 | [0.991, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.52ms | 71.23ms | 1.005 | [0.993, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.06ms | 1.04ms | 1.005 | [0.977, 1.034] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.14ms | 319.17ms | 1.003 | [0.996, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.73ms | 318.76ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 354.16us | 381.82us | 0.936 | [0.874, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 688.65ms | 689.80ms | 0.997 | [0.988, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 688.05ms | 689.29ms | 0.997 | [0.988, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 517.03us | 410.66us | 1.198 | [1.022, 1.405] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.316s | 1.310s | 1.002 | [0.987, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.316s | 1.310s | 1.002 | [0.987, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 201.49us | 205.89us | 1.013 | [0.762, 1.346] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.64ms | 86.12ms | 0.997 | [0.991, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.60ms | 82.94ms | 1.002 | [0.986, 1.018] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 615.30us | 641.07us | 0.724 | [0.293, 1.790] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.69ms | 204.98ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.89ms | 204.14ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 462.63us | 485.53us | 0.976 | [0.756, 1.259] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.180s | 1.181s | 0.992 | [0.970, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.178s | 1.179s | 0.993 | [0.970, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.18ms | 1.27ms | 0.927 | [0.695, 1.236] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.536s | 5.536s | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.534s | 5.533s | 1.002 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.16ms | 1.16ms | 1.057 | [0.711, 1.569] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.187s | 1.188s | 1.004 | [0.990, 1.018] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.173s | 1.174s | 1.004 | [0.990, 1.019] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.41ms | 5.72ms | 0.959 | [0.821, 1.119] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.147s | 1.149s | 0.997 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.120s | 1.122s | 0.998 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.97ms | 13.25ms | 0.973 | [0.945, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.76ms | 246.87ms | 1.002 | [0.993, 1.012] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.83ms | 245.96ms | 1.002 | [0.993, 1.010] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 549.58us | 568.92us | 0.965 | [0.898, 1.037] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.477s | 1.478s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.476s | 1.476s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.10ms | 1.12ms | 1.005 | [0.752, 1.342] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.980s | 6.980s | 0.997 | [0.987, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.979s | 6.977s | 0.997 | [0.987, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.28ms | 1.72ms | 0.814 | [0.491, 1.349] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.803s | 1.805s | 0.997 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.803s | 1.805s | 0.997 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 406.19us | 397.12us | 1.003 | [0.927, 1.085] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.27ms | 654.01ms | 0.999 | [0.947, 1.053] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.53ms | 650.33ms | 0.999 | [0.946, 1.053] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.51ms | 1.59ms | 0.950 | [0.937, 0.964] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.28ms | 323.94ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.48ms | 313.47ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.52ms | 4.38ms | 1.033 | [1.014, 1.052] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.48ms | 20.22ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.07ms | 17.07ms | 1.000 | [0.950, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.49ms | 1.46ms | 0.964 | [0.806, 1.153] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.32ms | 2.13ms | 1.097 | [1.087, 1.107] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.20ms | 1.008 | [0.930, 1.091] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 589.25us | 455.01us | 1.262 | [1.217, 1.310] | faster |

Sum of medians (total, common cases): A = 28.886s, B = 28.893s, saved = -7050389.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 97.6 MiB | 92.9 MiB | 0.952 | 17.9% / 13.4% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.2 MiB | 12.3 MiB | 1.008 | 1.6% / 4.5% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.2 MiB | 12.2 MiB | 1.005 | 2.8% / 3.4% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.3 MiB | 12.3 MiB | 1.001 | 3.3% / 3.7% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 12.5 MiB | 12.7 MiB | 1.013 | 2.7% / 3.4% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 14.4 MiB | 15.0 MiB | 1.043 | 1.6% / 2.6% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 15.5 MiB | 15.9 MiB | 1.027 | 2.0% / 2.3% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.3 MiB | 12.4 MiB | 1.005 | 2.2% / 4.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 166.7 MiB | 182.4 MiB | 1.094 | 13.8% / 12.1% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 13.5 MiB | 13.9 MiB | 1.024 | 9.1% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 12.3 MiB | 12.5 MiB | 1.018 | 2.5% / 1.1% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 12.4 MiB | 12.5 MiB | 1.003 | 2.0% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.4 MiB | 12.4 MiB | 0.997 | 3.3% / 4.2% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.5 MiB | 44.6 MiB | 1.001 | 2.0% / 1.5% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.4 MiB | 18.5 MiB | 1.003 | 2.7% / 5.4% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 27.4 MiB | 28.8 MiB | 1.051 | 2.6% / 6.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.4 MiB | 26.0 MiB | 0.986 | 3.6% / 7.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 48.2 MiB | 49.3 MiB | 1.024 | 0.5% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.1 MiB | 79.7 MiB | 1.008 | 0.3% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 19.1 MiB | 1.024 | 6.1% / 4.3% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.1 MiB | 27.9 MiB | 0.990 | 2.3% / 9.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 26.4 MiB | 26.7 MiB | 1.011 | 9.8% / 2.6% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.2 MiB | 12.2 MiB | 1.004 | 5.1% / 2.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.4 MiB | 12.6 MiB | 1.016 | 0.9% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 13.5 MiB | 13.9 MiB | 1.030 | 0.7% / 0.5% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.1 MiB | 12.2 MiB | 1.011 | 2.0% / 3.9% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.1 MiB | 12.2 MiB | 1.007 | 1.5% / 3.4% | ~ |

Peak memory (common cases): geomean B/A = 1.013; largest B/A: `quad/sg/cc-uq/b0/d2/L20` 166.7 MiB -> 182.4 MiB (1.094x); 1 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.7 MiB, B 10.0 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.7%
Round durations (s): 117, 117, 117, 117, 117 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 583s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `e2e`: A=`WP-126-before` B=`WP-126-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 260.05ms | 260.29ms | 1.031 | [0.911, 1.166] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 244.35ms | 244.22ms | 1.026 | [0.916, 1.149] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.43ms | 16.04ms | 1.029 | [0.736, 1.441] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.73ms | 244.89ms | 1.012 | [0.946, 1.083] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.33ms | 244.45ms | 1.008 | [0.949, 1.070] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 375.25us | 380.98us | 2.322 | [0.496, 10.857] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.31ms | 493.51ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.73ms | 493.05ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 449.15us | 398.58us | 1.121 | [1.012, 1.241] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 900.15ms | 908.47ms | 0.997 | [0.982, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 899.89ms | 905.59ms | 0.998 | [0.983, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 220.77us | 215.81us | 0.611 | [0.137, 2.728] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.62ms | 239.92ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.63ms | 237.88ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.65ms | 1.69ms | 0.977 | [0.808, 1.181] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.50ms | 485.85ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.75ms | 480.92ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.57ms | 3.64ms | 0.983 | [0.877, 1.101] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.79ms | 207.77ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.71ms | 201.64ms | 1.005 | [0.991, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.47ms | 4.54ms | 0.988 | [0.732, 1.336] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.389s | 2.386s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.389s | 2.386s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 451.73us | 426.45us | 1.091 | [0.957, 1.245] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 452.74ms | 454.06ms | 1.012 | [0.913, 1.122] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 398.50ms | 402.62ms | 1.008 | [0.898, 1.131] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.27ms | 52.13ms | 1.000 | [0.865, 1.156] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.25ms | 72.11ms | 1.016 | [0.973, 1.061] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.16ms | 71.05ms | 1.016 | [0.974, 1.060] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.06ms | 1.04ms | 0.996 | [0.971, 1.022] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.19ms | 318.67ms | 1.004 | [0.997, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.79ms | 318.24ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 355.77us | 374.84us | 1.179 | [0.661, 2.105] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 689.28ms | 691.72ms | 0.993 | [0.974, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 688.76ms | 691.25ms | 0.993 | [0.974, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 431.69us | 398.16us | 1.076 | [0.998, 1.160] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.322s | 1.325s | 1.002 | [0.983, 1.021] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.322s | 1.324s | 1.002 | [0.983, 1.021] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 210.43us | 210.92us | 1.264 | [0.516, 3.097] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.33ms | 85.83ms | 0.994 | [0.989, 1.000] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.12ms | 82.86ms | 0.993 | [0.989, 0.998] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 623.89us | 604.89us | 1.222 | [0.640, 2.335] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 205.10ms | 204.82ms | 0.998 | [0.989, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 204.26ms | 204.01ms | 0.998 | [0.988, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 469.26us | 479.25us | 0.965 | [0.748, 1.245] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.184s | 1.184s | 1.000 | [0.992, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.182s | 1.182s | 1.000 | [0.992, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.17ms | 1.24ms | 0.965 | [0.917, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.539s | 5.534s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.536s | 5.532s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.64ms | 1.31ms | 1.044 | [0.668, 1.632] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.198s | 1.219s | 0.991 | [0.952, 1.031] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.185s | 1.202s | 0.991 | [0.957, 1.025] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.38ms | 6.45ms | 1.030 | [0.455, 2.333] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.169s | 1.172s | 0.997 | [0.973, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.141s | 1.145s | 0.998 | [0.975, 1.023] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.59ms | 13.23ms | 0.956 | [0.911, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.18ms | 246.32ms | 1.002 | [0.984, 1.019] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.52ms | 245.63ms | 1.002 | [0.985, 1.019] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 557.05us | 573.95us | 0.966 | [0.899, 1.038] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.514s | 1.482s | 1.005 | [0.970, 1.040] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.513s | 1.480s | 1.005 | [0.971, 1.040] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.31ms | 1.11ms | 0.889 | [0.535, 1.476] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.990s | 6.981s | 1.003 | [0.996, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.988s | 6.979s | 1.003 | [0.996, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.25ms | 1.66ms | 0.592 | [0.224, 1.567] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.823s | 1.847s | 1.000 | [0.975, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.823s | 1.846s | 0.999 | [0.975, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 405.01us | 402.21us | 1.496 | [0.505, 4.432] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.26ms | 653.94ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.43ms | 650.29ms | 1.000 | [0.947, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.53ms | 1.61ms | 0.959 | [0.933, 0.985] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 325.22ms | 324.01ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.51ms | 313.60ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.50ms | 4.43ms | 1.086 | [0.966, 1.221] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.50ms | 20.37ms | 0.964 | [0.890, 1.044] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.19ms | 0.996 | [0.946, 1.047] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.49ms | 1.48ms | 0.689 | [0.352, 1.347] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.33ms | 2.12ms | 1.112 | [1.070, 1.155] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.22ms | 1.009 | [0.932, 1.093] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 592.67us | 458.57us | 1.287 | [1.221, 1.357] | faster |

Sum of medians (total, common cases): A = 29.032s, B = 29.045s, saved = -12266728.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 102.0 MiB | 91.4 MiB | 0.896 | 19.8% / 17.6% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.3 MiB | 12.4 MiB | 1.005 | 1.6% / 3.6% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.2 MiB | 12.4 MiB | 1.019 | 3.3% / 3.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.3 MiB | 12.4 MiB | 1.011 | 1.5% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 12.5 MiB | 12.8 MiB | 1.022 | 3.3% / 3.0% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 14.5 MiB | 14.9 MiB | 1.034 | 2.1% / 1.2% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 15.4 MiB | 15.9 MiB | 1.034 | 2.1% / 0.9% | MEM+ |
| quad/sg/equi-sin/b0/d7/L7 | 12.3 MiB | 12.3 MiB | 1.003 | 2.8% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 169.8 MiB | 178.2 MiB | 1.050 | 7.8% / 11.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 13.5 MiB | 13.9 MiB | 1.028 | 6.9% / 5.0% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 12.4 MiB | 12.6 MiB | 1.015 | 4.1% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 12.3 MiB | 12.3 MiB | 1.003 | 3.9% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.4 MiB | 12.4 MiB | 1.002 | 3.3% / 1.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.2 MiB | 44.7 MiB | 1.012 | 1.0% / 1.9% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.4 MiB | 18.6 MiB | 1.014 | 1.9% / 6.4% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 27.6 MiB | 27.5 MiB | 0.996 | 6.3% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.1 MiB | 27.4 MiB | 1.051 | 6.2% / 8.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 48.1 MiB | 49.4 MiB | 1.027 | 0.4% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.1 MiB | 79.8 MiB | 1.009 | 0.2% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.2 MiB | 19.1 MiB | 0.999 | 2.0% / 5.6% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.2 MiB | 28.3 MiB | 1.003 | 6.3% / 3.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 26.9 MiB | 26.8 MiB | 0.996 | 10.6% / 7.5% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.2 MiB | 12.3 MiB | 1.007 | 1.8% / 2.7% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.5 MiB | 12.6 MiB | 1.009 | 2.2% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 13.5 MiB | 13.9 MiB | 1.030 | 1.3% / 2.2% | MEM+ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.1 MiB | 12.2 MiB | 1.008 | 3.2% / 3.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.2 MiB | 12.1 MiB | 0.999 | 3.4% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 1.010; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 26.1 MiB -> 27.4 MiB (1.051x); 3 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.8 MiB, B 9.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.8%, 0.9%, 0.8%, 0.7%
Round durations (s): 117, 117, 118, 117, 117 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 587s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

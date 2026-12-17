A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.71ms | 257.16ms | 1.012 | [0.907, 1.130] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.74ms | 238.96ms | 1.013 | [0.907, 1.132] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.95ms | 16.21ms | 0.997 | [0.891, 1.116] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.34ms | 245.14ms | 0.996 | [0.984, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.90ms | 244.76ms | 0.995 | [0.984, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 377.07us | 322.32us | 1.132 | [0.992, 1.292] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.73ms | 494.21ms | 0.997 | [0.986, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.23ms | 493.81ms | 0.997 | [0.986, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 431.62us | 336.35us | 1.265 | [1.195, 1.339] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 897.45ms | 895.81ms | 1.000 | [0.985, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 897.21ms | 895.58ms | 1.000 | [0.985, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 244.58us | 181.17us | 2.060 | [0.501, 8.474] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.89ms | 239.99ms | 0.997 | [0.991, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.80ms | 237.91ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.73ms | 1.70ms | 1.016 | [0.840, 1.229] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 523.40ms | 487.56ms | 1.014 | [0.940, 1.093] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 518.46ms | 482.57ms | 1.014 | [0.940, 1.094] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.68ms | 3.68ms | 1.002 | [0.895, 1.123] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 208.35ms | 207.76ms | 0.998 | [0.960, 1.038] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.08ms | 201.66ms | 1.000 | [0.974, 1.028] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.79ms | 4.52ms | 0.955 | [0.604, 1.509] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 110.30ms | 111.79ms | 0.999 | [0.867, 1.150] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 103.68ms | 104.99ms | 1.000 | [0.861, 1.160] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.33ms | 2.43ms | 0.976 | [0.888, 1.072] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 151.74ms | 152.01ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 147.55ms | 147.82ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.25ms | 1.25ms | 0.991 | [0.948, 1.036] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.75ms | 658.10ms | 0.996 | [0.944, 1.051] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.26ms | 654.50ms | 0.996 | [0.944, 1.051] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.44ms | 1.27ms | 1.124 | [1.076, 1.175] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.33ms | 327.57ms | 0.988 | [0.971, 1.006] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.68ms | 317.87ms | 0.989 | [0.965, 1.012] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.62ms | 3.69ms | 0.962 | [0.913, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.08ms | 19.96ms | 1.013 | [0.714, 1.437] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.14ms | 1.020 | [0.707, 1.473] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.34ms | 1.19ms | 1.119 | [1.094, 1.143] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.06ms | 2.06ms | 1.183 | [0.719, 1.947] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.22ms | 1.247 | [0.625, 2.489] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 412.62us | 400.75us | 1.038 | [1.018, 1.058] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.571s | 1.563s | 1.022 | [0.986, 1.060] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.570s | 1.563s | 1.022 | [0.986, 1.060] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 546.50us | 301.92us | 1.714 | [1.395, 2.105] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.73ms | 550.62ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.83ms | 549.97ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 505.79us | 269.10us | 1.858 | [1.794, 1.924] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.850s | 1.848s | 1.001 | [0.942, 1.064] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.849s | 1.846s | 1.001 | [0.942, 1.064] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 554.40us | 290.75us | 1.304 | [0.488, 3.488] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 497.67ms | 496.60ms | 1.024 | [0.963, 1.089] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 493.72ms | 492.95ms | 1.024 | [0.963, 1.089] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.93ms | 1.68ms | 1.164 | [1.127, 1.203] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 316.00ms | 316.23ms | 0.977 | [0.916, 1.041] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.95ms | 311.80ms | 0.977 | [0.915, 1.042] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.91ms | 1.67ms | 1.041 | [0.792, 1.368] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.24ms | 335.66ms | 1.003 | [0.999, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 33.87us | 38.76us | 0.859 | [0.820, 0.900] | SLOWER |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.60ms | 332.97ms | 1.003 | [0.999, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 452.29us | 539.10us | 0.849 | [0.812, 0.888] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.13ms | 69.76ms | 0.922 | [0.718, 1.184] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 23.40us | 28.22us | 0.778 | [0.711, 0.853] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.91ms | 69.53ms | 0.922 | [0.718, 1.184] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.02ms | 2.90ms | 0.897 | [0.594, 1.353] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 4.127s, B = 4.099s, saved = 28.01ms (1.007x)
Sum of medians (total, common cases, group expensive/): A = 4.786s, B = 4.775s, saved = 10.49ms (1.002x)
Sum of medians (total, common cases, group refine/): A = 406.37ms, B = 405.42ms, saved = 954.59us (1.002x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 91.7 MiB | 88.3 MiB | 0.963 | 17.8% / 20.2% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.6 MiB | 12.1 MiB | 0.962 | 2.9% / 1.7% | MEM- |
| quad/sg/equi-exp/b0/d7/L7 | 12.3 MiB | 12.1 MiB | 0.984 | 5.5% / 3.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.6 MiB | 12.1 MiB | 0.956 | 1.2% / 1.6% | MEM- |
| quad/sg/equi-exp/b1/d10/L7 | 13.0 MiB | 13.0 MiB | 1.005 | 2.3% / 1.7% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.2 MiB | 15.2 MiB | 1.000 | 0.9% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.2 MiB | 16.3 MiB | 1.010 | 2.8% / 1.1% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 20.5 MiB | 21.0 MiB | 1.025 | 6.4% / 5.6% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 17.9 MiB | 17.6 MiB | 0.980 | 5.3% / 2.8% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.8 MiB | 12.3 MiB | 0.958 | 2.7% / 1.1% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 13.8 MiB | 13.9 MiB | 1.002 | 1.6% / 2.5% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.4 MiB | 12.5 MiB | 1.009 | 2.7% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.3 MiB | 12.3 MiB | 1.004 | 2.3% / 2.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.3 MiB | 12.2 MiB | 0.994 | 3.2% / 3.9% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.1 MiB | 12.2 MiB | 1.005 | 0.9% / 2.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.2 MiB | 12.2 MiB | 0.998 | 4.0% / 3.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 12.8 MiB | 12.7 MiB | 0.994 | 0.9% / 2.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.0 MiB | 13.0 MiB | 0.999 | 1.1% / 1.4% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 37.4 MiB | 37.4 MiB | 1.001 | 0.5% / 0.1% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 13.3 MiB | 13.4 MiB | 1.005 | 3.5% / 1.9% | ~ |

Peak memory (common cases): geomean B/A = 0.993; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 20.5 MiB -> 21.0 MiB (1.025x); 0 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.9 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.5%, 0.4%, 0.4%, 0.5%
Round durations (s): 38, 38, 38, 38, 38 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 191s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

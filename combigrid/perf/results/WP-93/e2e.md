A/B `e2e`: A=`WP-93-before` B=`WP-93-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.21ms | 259.11ms | 0.998 | [0.895, 1.114] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.46ms | 241.66ms | 1.002 | [0.897, 1.119] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.71ms | 17.05ms | 0.953 | [0.832, 1.092] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 896.36ms | 895.10ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 893.08ms | 892.73ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.16ms | 2.22ms | 0.979 | [0.623, 1.538] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.33ms | 212.21ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.51ms | 201.37ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.74ms | 7.83ms | 0.988 | [0.731, 1.335] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.03ms | 72.74ms | 0.998 | [0.984, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.96ms | 71.73ms | 0.998 | [0.986, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 982.87us | 971.14us | 0.999 | [0.960, 1.038] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.67ms | 85.99ms | 0.995 | [0.987, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.65ms | 82.98ms | 0.995 | [0.984, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 551.04us | 541.76us | 0.984 | [0.305, 3.171] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.543s | 5.545s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.541s | 5.543s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 369.95us | 447.75us | 0.811 | [0.299, 2.196] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.159s | 1.157s | 1.002 | [0.999, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.129s | 1.128s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.54ms | 13.41ms | 1.037 | [0.949, 1.134] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.485s | 1.482s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.484s | 1.481s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 488.54us | 272.31us | 1.237 | [0.874, 1.752] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.22ms | 84.42ms | 1.007 | [0.981, 1.034] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.83ms | 84.03ms | 1.007 | [0.980, 1.034] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 308.91us | 304.23us | 1.014 | [0.928, 1.107] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.19ms | 166.21ms | 1.002 | [0.981, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.08ms | 166.11ms | 1.002 | [0.981, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 63.42us | 59.78us | 1.066 | [0.990, 1.147] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.111s | 1.110s | 1.016 | [0.975, 1.058] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.111s | 1.110s | 1.016 | [0.975, 1.058] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 95.82us | 93.52us | 1.013 | [0.808, 1.270] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 972.91ms | 971.10ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 972.79ms | 970.98ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 94.01us | 90.58us | 1.007 | [0.912, 1.112] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.601s | 1.599s | 1.001 | [0.996, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.601s | 1.599s | 1.001 | [0.996, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 76.13us | 73.40us | 1.032 | [0.886, 1.202] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.15ms | 22.02ms | 1.021 | [0.988, 1.055] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.08ms | 21.94ms | 1.021 | [0.988, 1.055] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 42.18us | 40.93us | 0.985 | [0.688, 1.409] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.89ms | 106.57ms | 1.047 | [0.927, 1.182] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.79ms | 106.48ms | 1.047 | [0.927, 1.182] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 48.68us | 47.77us | 1.075 | [0.835, 1.383] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.43ms | 7.51ms | 1.124 | [0.827, 1.528] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.35ms | 7.43ms | 1.125 | [0.826, 1.532] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 49.59us | 43.30us | 1.059 | [0.815, 1.375] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.90ms | 51.61ms | 1.001 | [0.984, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.61ms | 51.32ms | 1.001 | [0.984, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 151.07us | 149.25us | 1.053 | [0.845, 1.312] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.28ms | 43.25ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.15ms | 43.10ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 62.44us | 61.53us | 1.012 | [0.997, 1.028] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.93ms | 179.47ms | 0.990 | [0.964, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.80ms | 179.34ms | 0.990 | [0.964, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 78.71us | 74.80us | 1.035 | [0.972, 1.102] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 153.14ms | 153.17ms | 1.000 | [0.984, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 153.02ms | 153.05ms | 1.000 | [0.984, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 73.82us | 74.03us | 1.022 | [0.941, 1.110] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 400.77ms | 401.14ms | 0.985 | [0.945, 1.027] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 400.69ms | 401.02ms | 0.985 | [0.945, 1.027] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 56.92us | 58.18us | 0.958 | [0.725, 1.266] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 7.52ms | 6.58ms | 1.115 | [0.997, 1.246] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 7.44ms | 6.50ms | 1.116 | [0.997, 1.249] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 39.39us | 40.37us | 0.989 | [0.957, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 103.46ms | 104.23ms | 1.015 | [0.926, 1.112] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 96.72ms | 97.53ms | 1.016 | [0.922, 1.119] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.21ms | 2.22ms | 0.998 | [0.906, 1.100] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 374.82ms | 370.99ms | 1.011 | [0.986, 1.037] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 374.24ms | 370.42ms | 1.011 | [0.985, 1.038] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 133.89us | 128.37us | 1.045 | [0.919, 1.188] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.206s | 1.186s | 1.011 | [0.988, 1.035] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.203s | 1.184s | 1.012 | [0.989, 1.034] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.04ms | 2.12ms | 0.827 | [0.512, 1.337] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801s | 1.799s | 1.002 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.800s | 1.797s | 1.002 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.52ms | 1.49ms | 0.976 | [0.758, 1.258] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.55ms | 152.55ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.25ms | 147.95ms | 1.000 | [0.989, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.19ms | 1.18ms | 0.782 | [0.375, 1.631] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.51ms | 122.70ms | 0.969 | [0.912, 1.028] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 120.85ms | 122.04ms | 0.969 | [0.912, 1.029] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 148.41us | 174.67us | 0.861 | [0.728, 1.018] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.77ms | 243.20ms | 1.022 | [0.903, 1.158] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.40ms | 239.19ms | 1.022 | [0.901, 1.160] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.14ms | 2.14ms | 1.018 | [0.563, 1.838] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.47ms | 276.37ms | 1.018 | [0.882, 1.176] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.90ms | 274.67ms | 1.018 | [0.883, 1.173] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.47ms | 1.52ms | 1.080 | [0.798, 1.460] | ~ (noise) |

Sum of medians (total, common cases): A = 18.888s, B = 18.867s, saved = 20.94ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 100.3 MiB | 104.0 MiB | 1.038 | 16.9% / 17.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.0 MiB | 1.001 | 2.2% / 3.0% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.3 MiB | 20.4 MiB | 1.003 | 1.6% / 0.6% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.8 MiB | 15.1 MiB | 1.022 | 6.4% / 3.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.9 MiB | 45.2 MiB | 1.006 | 2.4% / 0.9% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 27.4 MiB | 0.978 | 6.3% / 6.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.4 MiB | 1.001 | 0.4% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.2 MiB | 29.5 MiB | 1.008 | 4.0% / 5.0% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.6 MiB | 0.997 | 2.5% / 2.9% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.5 MiB | 12.6 MiB | 1.006 | 1.2% / 1.1% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.4 MiB | 12.5 MiB | 1.009 | 2.2% / 1.9% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.4 MiB | 12.3 MiB | 0.996 | 1.9% / 1.8% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.5 MiB | 1.004 | 1.7% / 2.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.4 MiB | 12.5 MiB | 1.008 | 1.0% / 2.4% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.4 MiB | 12.5 MiB | 1.005 | 1.7% / 1.4% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.5 MiB | 1.004 | 1.7% / 1.6% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.7 MiB | 15.8 MiB | 1.004 | 3.5% / 2.3% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.8 MiB | 1.004 | 1.0% / 2.9% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.8 MiB | 1.011 | 2.1% / 1.4% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.6 MiB | 1.008 | 0.9% / 2.3% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.6 MiB | 1.006 | 3.1% / 3.3% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.5 MiB | 1.007 | 3.8% / 2.2% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.0 MiB | 22.4 MiB | 1.066 | 3.0% / 6.9% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.0 MiB | 13.1 MiB | 1.004 | 4.9% / 2.6% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.9 MiB | 12.9 MiB | 0.997 | 4.2% / 3.8% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.9 MiB | 12.9 MiB | 0.995 | 1.7% / 1.1% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 19.0 MiB | 18.7 MiB | 0.987 | 4.0% / 4.0% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.3 MiB | 1.000 | 2.6% / 0.5% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.6 MiB | 1.000 | 1.1% / 4.1% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.2 MiB | 16.1 MiB | 0.993 | 1.9% / 3.1% | ~ |

Peak memory (common cases): geomean B/A = 1.005; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 21.0 MiB -> 22.4 MiB (1.066x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.3%, 0.3%, 0.2%
Round durations (s): 83, 82, 83, 83, 82 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 413s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

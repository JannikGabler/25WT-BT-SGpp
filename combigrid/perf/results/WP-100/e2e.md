A/B `e2e`: A=`WP-100-before` B=`WP-100-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.55ms | 256.06ms | 0.992 | [0.889, 1.107] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.61ms | 240.22ms | 0.993 | [0.888, 1.109] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.49ms | 17.36ms | 0.986 | [0.885, 1.097] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.57ms | 244.36ms | 0.997 | [0.985, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 242.95ms | 242.72ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.56ms | 1.59ms | 0.830 | [0.499, 1.380] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.20ms | 491.66ms | 1.024 | [0.961, 1.090] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.74ms | 490.16ms | 1.022 | [0.964, 1.083] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.40ms | 1.40ms | 1.323 | [0.554, 3.160] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 894.31ms | 893.73ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 890.45ms | 891.95ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 3.54ms | 1.97ms | 1.556 | [0.911, 2.658] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.94ms | 240.15ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.95ms | 238.17ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.35ms | 1.35ms | 1.006 | [0.832, 1.216] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.27ms | 488.89ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.80ms | 480.66ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.82ms | 5.82ms | 1.000 | [0.893, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 211.67ms | 211.83ms | 0.998 | [0.985, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.19ms | 201.25ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.63ms | 7.67ms | 0.995 | [0.736, 1.344] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.39ms | 1.39ms | 0.936 | [0.801, 1.094] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 430.44ms | 436.04ms | 0.964 | [0.906, 1.026] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 373.17ms | 377.47ms | 0.962 | [0.877, 1.056] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.42ms | 51.51ms | 1.010 | [0.874, 1.167] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.73ms | 71.86ms | 0.998 | [0.984, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.69ms | 70.87ms | 0.998 | [0.986, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 974.14us | 970.86us | 0.995 | [0.952, 1.040] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 320.25ms | 318.84ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.10ms | 317.38ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.58ms | 1.42ms | 1.200 | [0.835, 1.726] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 684.87ms | 682.97ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 683.35ms | 681.19ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.42ms | 1.53ms | 0.925 | [0.840, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.299s | 1.301s | 0.996 | [0.988, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.297s | 1.298s | 0.996 | [0.988, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 1.96ms | 2.08ms | 0.953 | [0.717, 1.267] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 86.08ms | 83.67ms | 1.026 | [1.019, 1.034] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.98ms | 80.64ms | 1.028 | [1.021, 1.034] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 561.17us | 560.26us | 1.029 | [0.841, 1.259] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.56ms | 197.64ms | 1.035 | [1.030, 1.040] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.68ms | 196.78ms | 1.035 | [1.031, 1.039] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 514.24us | 509.07us | 0.971 | [0.752, 1.252] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.139s | 1.037 | [1.033, 1.041] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.180s | 1.138s | 1.037 | [1.033, 1.041] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 335.94us | 743.46us | 0.599 | [0.352, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.536s | 5.378s | 1.029 | [1.025, 1.032] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.535s | 5.377s | 1.029 | [1.025, 1.032] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 874.76us | 874.27us | 0.984 | [0.741, 1.306] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.194s | 1.171s | 1.020 | [1.012, 1.028] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.179s | 1.156s | 1.020 | [1.012, 1.028] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.68ms | 5.68ms | 0.998 | [0.855, 1.164] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155s | 1.141s | 1.012 | [1.008, 1.015] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.126s | 1.112s | 1.012 | [1.008, 1.016] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.07ms | 13.04ms | 1.002 | [0.972, 1.032] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.97ms | 240.04ms | 1.028 | [1.025, 1.032] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.01ms | 239.08ms | 1.029 | [1.025, 1.032] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 588.20us | 592.11us | 0.997 | [0.928, 1.072] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.437s | 1.029 | [1.026, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.436s | 1.029 | [1.026, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 486.16us | 279.02us | 1.193 | [0.748, 1.901] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.975s | 6.825s | 1.024 | [1.018, 1.030] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.974s | 6.824s | 1.024 | [1.018, 1.029] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 356.19us | 342.92us | 1.331 | [0.783, 2.263] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.02ms | 84.14ms | 0.999 | [0.981, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.65ms | 83.73ms | 0.999 | [0.981, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 304.09us | 301.43us | 1.003 | [0.918, 1.095] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.78ms | 165.95ms | 1.103 | [0.860, 1.413] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.68ms | 165.85ms | 1.103 | [0.860, 1.413] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 59.99us | 59.36us | 1.055 | [0.963, 1.155] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.105s | 1.107s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.105s | 1.107s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 85.56us | 88.63us | 0.966 | [0.770, 1.211] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 975.21ms | 971.76ms | 1.004 | [0.991, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 975.08ms | 971.64ms | 1.004 | [0.991, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 87.58us | 83.53us | 1.052 | [0.923, 1.200] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.598s | 1.601s | 1.000 | [0.993, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.598s | 1.600s | 1.000 | [0.993, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 68.31us | 83.39us | 0.827 | [0.672, 1.016] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.08ms | 21.95ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.00ms | 21.88ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 40.02us | 40.51us | 1.048 | [0.733, 1.500] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.66ms | 106.70ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.56ms | 106.60ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 46.16us | 46.72us | 0.993 | [0.771, 1.278] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.38ms | 7.39ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.30ms | 7.30ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 49.66us | 42.25us | 0.972 | [0.744, 1.269] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.64ms | 51.67ms | 1.006 | [0.988, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.33ms | 51.42ms | 1.005 | [0.987, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 148.27us | 148.76us | 0.994 | [0.867, 1.141] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.38ms | 43.10ms | 1.022 | [0.994, 1.052] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.22ms | 42.95ms | 1.022 | [0.994, 1.051] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 62.23us | 62.51us | 0.971 | [0.907, 1.039] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.42ms | 174.57ms | 1.013 | [1.000, 1.027] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.29ms | 174.44ms | 1.013 | [1.000, 1.027] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 75.64us | 76.89us | 0.994 | [0.955, 1.035] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 153.21ms | 151.86ms | 1.013 | [0.998, 1.029] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 153.11ms | 151.72ms | 1.013 | [0.998, 1.029] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 72.70us | 73.26us | 0.941 | [0.831, 1.066] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 401.25ms | 398.65ms | 0.999 | [0.978, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 401.16ms | 398.57ms | 0.999 | [0.978, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 54.20us | 54.90us | 1.003 | [0.946, 1.064] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.61ms | 6.54ms | 1.017 | [0.989, 1.046] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.53ms | 6.46ms | 1.018 | [0.990, 1.047] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 39.46us | 38.20us | 1.009 | [0.966, 1.054] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 103.69ms | 103.46ms | 1.001 | [0.964, 1.040] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 97.05ms | 96.77ms | 1.003 | [0.962, 1.045] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.21ms | 2.31ms | 0.953 | [0.876, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 367.00ms | 367.42ms | 0.994 | [0.969, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 366.44ms | 366.85ms | 0.994 | [0.968, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 114.40us | 126.83us | 0.904 | [0.749, 1.092] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.179s | 1.181s | 0.999 | [0.976, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.177s | 1.179s | 0.999 | [0.977, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 1.92ms | 1.96ms | 0.986 | [0.651, 1.492] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.798s | 1.798s | 0.998 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.796s | 1.796s | 0.998 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.48ms | 1.43ms | 1.039 | [0.891, 1.212] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.65ms | 152.31ms | 1.007 | [0.987, 1.029] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.49ms | 148.18ms | 1.007 | [0.986, 1.029] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.15ms | 1.16ms | 0.990 | [0.914, 1.072] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.78ms | 121.74ms | 1.008 | [0.991, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 122.10ms | 121.08ms | 1.008 | [0.991, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 159.17us | 144.29us | 1.050 | [0.986, 1.119] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 239.42ms | 238.94ms | 1.000 | [0.974, 1.027] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 237.22ms | 236.66ms | 1.002 | [0.973, 1.033] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.09ms | 2.14ms | 0.813 | [0.532, 1.242] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.91ms | 272.71ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.38ms | 271.25ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.43ms | 1.46ms | 0.851 | [0.512, 1.415] | ~ (noise) |

Sum of medians (total, common cases): A = 35.207s, B = 34.760s, saved = 446.96ms (1.013x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.4 MiB | 104.0 MiB | 0.996 | 6.2% / 14.5% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.8 MiB | 12.9 MiB | 1.009 | 5.4% / 2.4% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 12.9 MiB | 1.003 | 2.4% / 1.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.0 MiB | 0.995 | 4.4% / 2.4% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.4 MiB | 13.5 MiB | 1.006 | 1.7% / 1.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.5 MiB | 18.5 MiB | 0.999 | 1.4% / 2.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.4 MiB | 20.4 MiB | 0.999 | 1.6% / 1.5% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 12.9 MiB | 1.001 | 2.2% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 171.9 MiB | 182.1 MiB | 1.059 | 9.7% / 8.4% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.9 MiB | 15.4 MiB | 1.037 | 7.7% / 4.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 13.0 MiB | 1.003 | 2.9% / 0.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.011 | 0.9% / 1.1% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.1 MiB | 13.2 MiB | 1.004 | 3.0% / 3.3% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.2 MiB | 1.004 | 2.8% / 2.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.9 MiB | 1.008 | 3.3% / 2.4% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.0 MiB | 29.2 MiB | 1.008 | 2.2% / 4.3% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.3 MiB | 27.6 MiB | 1.010 | 6.7% / 8.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.5 MiB | 1.002 | 0.3% / 0.1% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.5 MiB | 1.002 | 0.3% / 0.1% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.7 MiB | 0.997 | 4.2% / 2.1% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.4 MiB | 29.2 MiB | 0.994 | 9.4% / 4.5% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.1 MiB | 28.8 MiB | 1.026 | 5.9% / 3.3% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.7 MiB | 14.6 MiB | 0.996 | 3.3% / 2.5% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.5 MiB | 12.6 MiB | 1.008 | 2.2% / 2.4% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.3 MiB | 12.6 MiB | 1.020 | 2.6% / 2.2% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.4 MiB | 12.4 MiB | 1.002 | 3.2% / 1.4% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.4 MiB | 0.994 | 1.0% / 2.5% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.4 MiB | 12.5 MiB | 1.011 | 1.4% / 2.6% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.3 MiB | 12.5 MiB | 1.018 | 2.4% / 1.4% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.5 MiB | 1.009 | 2.1% / 1.7% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.8 MiB | 15.9 MiB | 1.009 | 2.7% / 3.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.995 | 2.3% / 0.6% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.8 MiB | 1.013 | 1.5% / 2.1% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.6 MiB | 0.999 | 1.4% / 1.4% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.4 MiB | 0.995 | 1.4% / 1.9% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.6 MiB | 1.013 | 0.6% / 2.7% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.9 MiB | 21.5 MiB | 0.981 | 11.8% / 16.0% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.2 MiB | 1.010 | 1.2% / 1.8% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.0 MiB | 13.0 MiB | 0.999 | 3.7% / 1.6% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.8 MiB | 12.9 MiB | 1.005 | 2.4% / 1.5% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.7 MiB | 18.7 MiB | 1.000 | 5.4% / 4.9% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.4 MiB | 1.008 | 2.9% / 1.3% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.7 MiB | 1.005 | 1.6% / 2.4% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.0 MiB | 16.2 MiB | 1.011 | 2.3% / 1.7% | ~ |

Peak memory (common cases): geomean B/A = 1.006; largest B/A: `quad/sg/cc-uq/b0/d2/L20` 171.9 MiB -> 182.1 MiB (1.059x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.2%
Round durations (s): 150, 149, 149, 149, 150 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 747s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

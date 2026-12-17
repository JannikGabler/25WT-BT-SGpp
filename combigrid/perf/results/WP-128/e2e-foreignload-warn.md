A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 252.87ms | 256.47ms | 0.985 | [0.882, 1.099] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 237.11ms | 240.72ms | 0.984 | [0.880, 1.099] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.73ms | 15.74ms | 0.998 | [0.891, 1.118] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.26ms | 244.54ms | 0.988 | [0.958, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.82ms | 244.16ms | 0.988 | [0.958, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 384.89us | 338.52us | 1.164 | [1.020, 1.329] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.55ms | 491.23ms | 1.004 | [0.985, 1.024] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.04ms | 490.77ms | 1.004 | [0.985, 1.024] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 434.34us | 363.59us | 1.209 | [1.142, 1.279] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.55ms | 894.02ms | 0.995 | [0.978, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 892.29ms | 893.79ms | 0.995 | [0.978, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 205.47us | 194.37us | 1.060 | [0.890, 1.262] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.03ms | 240.23ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.99ms | 238.15ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.70ms | 1.72ms | 0.989 | [0.817, 1.196] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 486.97ms | 498.93ms | 0.977 | [0.941, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.17ms | 494.08ms | 0.977 | [0.940, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.57ms | 3.61ms | 1.002 | [0.894, 1.122] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.70ms | 207.82ms | 0.994 | [0.981, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.64ms | 201.70ms | 0.994 | [0.983, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.48ms | 4.55ms | 0.970 | [0.718, 1.311] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.385s | 1.002 | [0.994, 1.011] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.385s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 474.50us | 369.32us | 1.268 | [1.142, 1.409] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 420.94ms | 442.77ms | 0.968 | [0.901, 1.039] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 367.08ms | 383.46ms | 0.954 | [0.863, 1.053] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 56.31ms | 52.25ms | 1.067 | [0.923, 1.232] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.87ms | 71.75ms | 1.002 | [0.988, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.82ms | 70.68ms | 1.002 | [0.990, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.07ms | 1.008 | [0.951, 1.069] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.61ms | 319.11ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.13ms | 318.67ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 473.94us | 387.55us | 1.164 | [1.027, 1.320] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 689.46ms | 707.54ms | 0.985 | [0.959, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 688.91ms | 707.09ms | 0.985 | [0.959, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 465.84us | 370.65us | 1.233 | [1.143, 1.329] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.321s | 1.306s | 1.007 | [0.993, 1.022] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.321s | 1.306s | 1.007 | [0.993, 1.022] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 221.61us | 188.01us | 1.164 | [0.876, 1.546] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 80.66ms | 80.72ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 77.71ms | 77.78ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 640.16us | 526.60us | 1.303 | [0.464, 3.662] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.79ms | 185.38ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.98ms | 184.85ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 528.42us | 431.76us | 1.230 | [0.953, 1.587] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.076s | 1.086s | 0.994 | [0.976, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.074s | 1.084s | 0.995 | [0.980, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.41ms | 1.13ms | 0.966 | [0.242, 3.855] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.137s | 5.137s | 1.002 | [0.994, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.135s | 5.135s | 1.002 | [0.994, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.11ms | 1.10ms | 1.064 | [0.801, 1.413] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.127s | 1.140s | 0.991 | [0.979, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.114s | 1.125s | 0.990 | [0.978, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.43ms | 5.88ms | 1.036 | [0.610, 1.762] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.129s | 1.110s | 1.006 | [0.985, 1.028] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.101s | 1.082s | 1.006 | [0.982, 1.029] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.28ms | 13.15ms | 1.043 | [0.956, 1.137] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 230.70ms | 229.54ms | 1.009 | [1.001, 1.017] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 229.50ms | 228.90ms | 1.002 | [0.991, 1.014] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 697.71us | 533.51us | 1.551 | [0.957, 2.513] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.412s | 1.392s | 1.007 | [0.995, 1.019] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.402s | 1.390s | 1.005 | [0.995, 1.015] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 2.02ms | 1.39ms | 1.857 | [0.592, 5.824] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.677s | 6.673s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.675s | 6.671s | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.20ms | 1.20ms | 0.944 | [0.618, 1.443] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.47ms | 83.49ms | 0.980 | [0.923, 1.040] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.13ms | 83.11ms | 0.980 | [0.922, 1.041] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 260.09us | 282.30us | 0.924 | [0.793, 1.076] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.75ms | 168.32ms | 0.976 | [0.934, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.55ms | 168.11ms | 0.976 | [0.934, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 152.60us | 150.16us | 1.019 | [0.945, 1.098] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.140s | 1.125s | 1.004 | [0.977, 1.032] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.140s | 1.125s | 1.004 | [0.977, 1.032] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 165.31us | 167.97us | 0.989 | [0.789, 1.241] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 989.46ms | 1.002s | 1.006 | [0.935, 1.082] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 989.28ms | 1.002s | 1.006 | [0.935, 1.082] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 147.09us | 153.02us | 0.960 | [0.848, 1.087] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.644s | 1.631s | 0.984 | [0.933, 1.037] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.644s | 1.631s | 0.984 | [0.933, 1.037] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 101.55us | 97.99us | 1.041 | [0.906, 1.196] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.14ms | 22.09ms | 1.052 | [0.907, 1.221] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.03ms | 21.99ms | 1.052 | [0.906, 1.222] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 79.62us | 74.45us | 1.047 | [0.732, 1.498] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.42ms | 108.06ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.30ms | 107.93ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 86.32us | 86.88us | 1.055 | [0.819, 1.357] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.46ms | 7.48ms | 1.004 | [0.982, 1.027] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.35ms | 7.38ms | 1.005 | [0.983, 1.028] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 61.53us | 68.72us | 0.903 | [0.776, 1.051] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 81.78ms | 54.19ms | 1.421 | [0.550, 3.668] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 81.34ms | 53.86ms | 1.421 | [0.548, 3.684] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 268.19us | 192.06us | 1.434 | [1.364, 1.507] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | total | 41.92ms | 42.40ms | 1.138 | [0.776, 1.670] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.68ms | 42.16ms | 1.138 | [0.775, 1.672] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 133.19us | 136.47us | 1.007 | [0.902, 1.124] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.01ms | 174.69ms | 0.984 | [0.951, 1.018] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.82ms | 174.49ms | 0.984 | [0.951, 1.018] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 139.33us | 141.15us | 1.008 | [0.949, 1.072] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.44ms | 148.46ms | 0.859 | [0.561, 1.316] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.26ms | 148.29ms | 0.859 | [0.561, 1.316] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 126.34us | 125.50us | 1.006 | [0.962, 1.052] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 391.97ms | 391.34ms | 1.011 | [0.982, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 391.85ms | 391.23ms | 1.011 | [0.982, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 81.16us | 89.47us | 0.943 | [0.890, 0.998] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.63ms | 6.64ms | 1.072 | [0.840, 1.368] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.53ms | 6.53ms | 1.073 | [0.841, 1.370] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 62.51us | 68.65us | 0.946 | [0.855, 1.046] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 107.46ms | 106.56ms | 0.953 | [0.799, 1.136] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.80ms | 99.76ms | 0.966 | [0.841, 1.110] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.33ms | 2.26ms | 0.670 | [0.204, 2.201] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 367.18ms | 365.25ms | 0.997 | [0.746, 1.331] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 366.43ms | 364.56ms | 0.997 | [0.746, 1.332] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 289.63us | 234.39us | 1.232 | [1.084, 1.401] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.203s | 1.198s | 0.871 | [0.550, 1.381] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.203s | 1.197s | 0.872 | [0.552, 1.378] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 288.58us | 240.39us | 0.531 | [0.054, 5.174] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.829s | 1.799s | 1.018 | [0.990, 1.047] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.828s | 1.799s | 1.018 | [0.990, 1.046] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 435.39us | 359.82us | 2.715 | [0.670, 11.004] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.46ms | 152.67ms | 1.005 | [0.990, 1.021] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.17ms | 148.18ms | 1.006 | [0.989, 1.023] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.28ms | 1.28ms | 0.985 | [0.865, 1.122] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.30ms | 120.27ms | 1.011 | [0.976, 1.048] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.58ms | 119.54ms | 1.011 | [0.975, 1.048] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 245.28us | 208.90us | 1.132 | [1.011, 1.266] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 239.37ms | 236.47ms | 0.969 | [0.861, 1.092] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 238.94ms | 235.99ms | 0.970 | [0.861, 1.092] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 254.29us | 223.00us | 1.069 | [0.912, 1.254] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.94ms | 268.58ms | 1.054 | [0.937, 1.186] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.42ms | 268.15ms | 1.053 | [0.939, 1.180] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 401.38us | 333.84us | 1.682 | [0.644, 4.393] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 668.78ms | 657.40ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 665.42ms | 653.84ms | 1.002 | [0.950, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.35ms | 1.26ms | 1.021 | [0.886, 1.176] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.31ms | 324.62ms | 0.996 | [0.980, 1.012] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.70ms | 315.20ms | 0.995 | [0.972, 1.019] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.65ms | 3.58ms | 1.023 | [0.947, 1.105] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 32.29ms | 99.29ms | 0.813 | [0.163, 4.049] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.05ms | 17.11ms | 1.031 | [0.938, 1.135] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 13.38ms | 76.21ms | 0.764 | [0.017, 35.156] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 21.20ms | 2.36ms | 6.339 | [0.950, 42.315] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.25ms | 1.20ms | 1.373 | [0.703, 2.681] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 19.07ms | 485.46us | 24.412 | [3.223, 184.922] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.545s | 1.531s | 1.007 | [0.996, 1.017] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.545s | 1.531s | 1.006 | [0.995, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 1.60ms | 186.62us | 3.440 | [0.675, 17.521] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 570.36ms | 577.98ms | 0.996 | [0.976, 1.017] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 570.09ms | 577.74ms | 0.995 | [0.977, 1.014] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 188.36us | 174.53us | 1.775 | [0.448, 7.034] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.051s | 1.002 | [0.974, 1.032] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.036s | 1.049s | 1.003 | [0.974, 1.032] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 461.44us | 426.87us | 0.846 | [0.421, 1.701] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.12ms | 518.54ms | 1.006 | [0.982, 1.031] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.59ms | 518.04ms | 1.006 | [0.986, 1.027] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 397.05us | 297.24us | 1.054 | [0.472, 2.351] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.580s | 1.566s | 1.087 | [0.897, 1.316] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.579s | 1.565s | 1.087 | [0.897, 1.317] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 559.70us | 315.33us | 1.449 | [0.830, 2.531] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.52ms | 566.16ms | 1.074 | [0.856, 1.348] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.64ms | 565.50ms | 1.074 | [0.856, 1.348] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 502.57us | 274.54us | 1.803 | [1.695, 1.917] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.037s | 1.049s | 0.987 | [0.956, 1.018] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.037s | 1.049s | 0.987 | [0.956, 1.018] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 110.63us | 113.07us | 0.985 | [0.872, 1.113] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.02ms | 502.61ms | 1.027 | [0.955, 1.104] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.91ms | 502.48ms | 1.027 | [0.955, 1.104] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 92.61us | 97.29us | 0.970 | [0.849, 1.109] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 822.81ms | 875.73ms | 0.948 | [0.882, 1.020] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 822.67ms | 875.61ms | 0.948 | [0.882, 1.020] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 96.87us | 90.17us | 1.085 | [0.972, 1.211] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.11ms | 345.18ms | 0.924 | [0.743, 1.150] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.02ms | 345.05ms | 0.924 | [0.743, 1.150] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 71.52us | 75.36us | 0.930 | [0.812, 1.064] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.847s | 1.847s | 1.008 | [0.988, 1.028] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.846s | 1.846s | 1.008 | [0.988, 1.028] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 545.53us | 295.99us | 1.787 | [1.637, 1.950] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 336.33ms | 341.70ms | 1.018 | [0.925, 1.122] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 336.26ms | 341.62ms | 1.018 | [0.925, 1.122] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 62.65us | 60.13us | 1.031 | [0.812, 1.309] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.106s | 1.122s | 0.979 | [0.929, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.105s | 1.122s | 0.979 | [0.929, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 89.19us | 96.17us | 1.090 | [0.753, 1.577] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.156s | 1.159s | 0.998 | [0.977, 1.018] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.155s | 1.158s | 0.995 | [0.974, 1.015] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.13ms | 1.12ms | 1.577 | [0.460, 5.407] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 363.23ms | 350.95ms | 1.006 | [0.959, 1.056] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 361.73ms | 349.48ms | 1.005 | [0.960, 1.053] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 681.02us | 660.07us | 1.188 | [0.370, 3.812] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 497.12ms | 503.21ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 493.06ms | 499.53ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.98ms | 1.70ms | 1.307 | [0.918, 1.860] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 316.27ms | 315.68ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 312.19ms | 311.89ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.89ms | 1.68ms | 1.053 | [0.870, 1.275] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 255.72ms | 269.44ms | 0.983 | [0.805, 1.199] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 255.47ms | 269.22ms | 0.996 | [0.820, 1.208] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 209.59us | 191.64us | 0.355 | [0.029, 4.341] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.46ms | 96.72ms | 0.906 | [0.640, 1.283] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 98.21ms | 96.48ms | 0.906 | [0.639, 1.283] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 182.42us | 153.58us | 1.147 | [1.057, 1.245] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.083s | 1.069s | 1.013 | [0.897, 1.144] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.083s | 1.069s | 1.013 | [0.897, 1.145] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 201.49us | 178.16us | 1.082 | [0.928, 1.263] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.67ms | 205.72ms | 0.967 | [0.864, 1.082] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.45ms | 205.53ms | 0.966 | [0.861, 1.084] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 174.46us | 167.27us | 1.631 | [0.508, 5.244] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 622.42ms | 619.85ms | 0.989 | [0.950, 1.030] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 620.70ms | 618.18ms | 0.992 | [0.959, 1.025] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 206.03us | 173.00us | 1.109 | [0.727, 1.691] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.21ms | 72.22ms | 1.010 | [0.977, 1.044] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.07ms | 72.09ms | 1.010 | [0.978, 1.043] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 76.69us | 76.83us | 0.993 | [0.935, 1.054] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 197.76ms | 197.75ms | 1.046 | [0.881, 1.242] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 197.58ms | 197.59ms | 1.046 | [0.881, 1.242] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 80.46us | 78.78us | 1.032 | [0.853, 1.250] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 141.93ms | 143.34ms | 0.908 | [0.708, 1.164] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 132.90ms | 133.96ms | 0.905 | [0.698, 1.174] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 117.33us | 117.33us | 1.067 | [0.936, 1.217] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 174.01ms | 164.67ms | 1.019 | [0.936, 1.109] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 41.84us | 46.72us | 0.880 | [0.804, 0.964] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 170.28ms | 161.27ms | 1.017 | [0.932, 1.110] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 28.60ms | 21.48ms | 1.319 | [1.278, 1.361] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 98.92ms | 95.60ms | 1.119 | [0.900, 1.392] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 39.60us | 43.44us | 0.903 | [0.866, 0.941] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 95.21ms | 92.23ms | 1.120 | [0.894, 1.403] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.64ms | 4.67ms | 0.757 | [0.356, 1.611] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 85.27ms | 80.40ms | 0.996 | [0.839, 1.183] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 32.41us | 36.25us | 0.954 | [0.713, 1.275] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 83.79ms | 79.03ms | 0.996 | [0.837, 1.184] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 15.42ms | 10.76ms | 1.422 | [1.390, 1.455] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 262.05ms | 254.48ms | 1.018 | [1.000, 1.037] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 43.51us | 47.70us | 0.897 | [0.842, 0.955] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 256.56ms | 248.99ms | 1.019 | [1.002, 1.038] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 43.66ms | 36.02ms | 1.229 | [1.134, 1.332] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.62ms | 335.18ms | 0.972 | [0.888, 1.064] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 34.29us | 39.53us | 0.905 | [0.641, 1.278] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.01ms | 332.96ms | 0.971 | [0.887, 1.062] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 461.86us | 535.40us | 0.884 | [0.827, 0.944] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.23ms | 69.09ms | 0.824 | [0.483, 1.404] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 22.14us | 29.05us | 0.770 | [0.723, 0.819] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.99ms | 68.82ms | 0.824 | [0.483, 1.405] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.00ms | 2.92ms | 0.805 | [0.403, 1.606] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 179.06ms | 172.73ms | 1.050 | [0.993, 1.110] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 41.97us | 45.68us | 0.965 | [0.785, 1.186] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 149.40ms | 143.56ms | 1.056 | [0.997, 1.120] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 11.72ms | 8.65ms | 1.347 | [1.232, 1.472] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.72ms | 125.29ms | 0.863 | [0.485, 1.536] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 37.30us | 43.30us | 0.883 | [0.801, 0.973] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.69ms | 122.55ms | 0.861 | [0.481, 1.539] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.19ms | 0.968 | [0.885, 1.058] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.25ms | 57.95ms | 1.015 | [0.984, 1.046] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 85.69us | 85.28us | 1.002 | [0.964, 1.042] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.80ms | 52.58ms | 1.019 | [0.983, 1.056] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 257.57us | 240.04us | 1.089 | [1.045, 1.135] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.53ms | 163.44ms | 3.216 | [3.131, 3.304] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 23.75us | 31.36us | 0.792 | [0.688, 0.912] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.48ms | 163.38ms | 3.217 | [3.132, 3.305] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 63.70us | 98.90us | 0.597 | [0.519, 0.688] | SLOWER |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.78ms | 107.66ms | 5.088 | [5.063, 5.113] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 30.52us | 29.82us | 1.001 | [0.924, 1.085] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.65ms | 107.49ms | 5.094 | [5.070, 5.117] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 616.63us | 517.10us | 1.106 | [0.945, 1.294] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 192.13ms | 184.97ms | 1.020 | [0.984, 1.058] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 39.46us | 39.60us | 1.097 | [0.834, 1.443] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 161.53ms | 152.90ms | 1.035 | [0.992, 1.079] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 11.66ms | 8.38ms | 1.414 | [1.356, 1.474] | faster |

Sum of medians (total, common cases, group suite): A = 35.423s, B = 35.396s, saved = 27.04ms (1.001x)
Sum of medians (total, common cases, group expensive/): A = 15.778s, B = 15.864s, saved = -85221543.0ns (0.995x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.034s, B = 1.033s, saved = 1.16ms (1.001x)
Sum of medians (total, common cases, group refine/): A = 1.025s, B = 999.41ms, saved = 25.69ms (1.026x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.641s, B = 812.04ms, saved = 829.44ms (2.021x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.6 MiB | 90.7 MiB | 0.867 | 17.9% / 2.8% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.0 MiB | 0.993 | 2.3% / 1.6% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.4 MiB | 13.1 MiB | 0.976 | 2.3% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.3 MiB | 12.9 MiB | 0.974 | 2.6% / 1.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.0 MiB | 13.9 MiB | 0.997 | 3.5% / 1.9% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.2 MiB | 1.004 | 1.2% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.1 MiB | 0.998 | 1.6% / 1.3% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.994 | 2.3% / 3.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 181.9 MiB | 174.4 MiB | 0.959 | 5.6% / 7.6% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.2 MiB | 15.4 MiB | 1.016 | 8.1% / 4.0% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.3 MiB | 13.1 MiB | 0.982 | 3.6% / 2.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.4 MiB | 13.2 MiB | 0.983 | 3.1% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 13.0 MiB | 0.970 | 3.4% / 3.2% | MEM- |
| quad/dsg/equi-exp/b0/d3/L16 | 45.7 MiB | 45.7 MiB | 0.999 | 2.0% / 2.9% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.6 MiB | 20.2 MiB | 1.032 | 5.4% / 3.5% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.5 MiB | 29.3 MiB | 0.993 | 5.1% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.0 MiB | 26.9 MiB | 0.994 | 8.8% / 3.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 50.7 MiB | 1.002 | 0.4% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.1 MiB | 81.1 MiB | 1.000 | 0.4% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.5 MiB | 20.4 MiB | 1.046 | 2.2% / 2.5% | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.2 MiB | 29.2 MiB | 0.998 | 2.5% / 5.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.5 MiB | 27.5 MiB | 0.966 | 2.2% / 9.0% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 15.0 MiB | 15.1 MiB | 1.004 | 4.7% / 2.6% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.989 | 2.6% / 2.3% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 3.3% / 1.5% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.8 MiB | 0.999 | 1.3% / 2.3% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 1.003 | 4.9% / 1.8% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 1.7% / 1.5% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.7 MiB | 12.9 MiB | 1.017 | 1.4% / 2.5% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 1.002 | 2.5% / 1.9% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 16.1 MiB | 1.008 | 2.4% / 2.8% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.1 MiB | 1.010 | 3.7% / 2.6% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.1 MiB | 1.003 | 0.7% / 1.9% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.8 MiB | 13.0 MiB | 1.010 | 1.6% / 2.1% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.9 MiB | 1.002 | 3.2% / 0.8% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.8 MiB | 1.008 | 2.4% / 1.4% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.3 MiB | 23.0 MiB | 1.082 | 4.1% / 7.4% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.1 MiB | 0.961 | 4.6% / 1.4% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.2 MiB | 13.0 MiB | 0.985 | 6.0% / 1.0% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.2 MiB | 13.1 MiB | 0.991 | 2.1% / 3.6% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.5 MiB | 19.2 MiB | 1.039 | 3.4% / 6.2% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.3 MiB | 0.977 | 2.3% / 1.1% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.4 MiB | 12.5 MiB | 0.936 | 4.0% / 1.8% | MEM- |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.4 MiB | 16.4 MiB | 1.003 | 3.5% / 2.6% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.9 MiB | 13.2 MiB | 0.950 | 1.1% / 2.0% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 15.0 MiB | 1.004 | 0.7% / 2.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 0.999 | 2.2% / 2.3% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.2 MiB | 13.3 MiB | 1.008 | 1.6% / 1.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.3 MiB | 12.8 MiB | 0.964 | 1.2% / 1.5% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.6 MiB | 13.1 MiB | 0.965 | 3.6% / 1.4% | MEM- |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.0 MiB | 0.973 | 2.2% / 2.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.2 MiB | 0.976 | 2.9% / 1.6% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.2 MiB | 1.007 | 3.0% / 2.4% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.2 MiB | 1.005 | 2.1% / 1.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.8 MiB | 1.011 | 2.5% / 1.3% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.008 | 3.2% / 1.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.8 MiB | 0.995 | 2.3% / 1.3% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.9 MiB | 1.002 | 1.8% / 2.1% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.2 MiB | 13.2 MiB | 1.004 | 1.5% / 1.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.003 | 2.1% / 2.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.7 MiB | 12.8 MiB | 1.008 | 2.9% / 2.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 13.8 MiB | 0.986 | 2.3% / 1.9% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.1 MiB | 1.002 | 1.3% / 1.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.7 MiB | 0.993 | 0.4% / 1.9% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 14.0 MiB | 0.999 | 1.6% / 1.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 12.9 MiB | 0.971 | 1.5% / 1.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.7 MiB | 13.1 MiB | 0.959 | 2.8% / 3.2% | MEM- |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 12.8 MiB | 0.962 | 1.7% / 3.0% | MEM- |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.0 MiB | 14.1 MiB | 1.007 | 1.1% / 3.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.2 MiB | 21.2 MiB | 1.000 | 5.1% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.9 MiB | 13.8 MiB | 0.992 | 6.8% / 6.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.0 MiB | 14.4 MiB | 1.030 | 6.2% / 5.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.0 MiB | 60.0 MiB | 1.000 | 0.3% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 33.9 MiB | 0.959 | 0.4% / 0.5% | MEM- |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 33.6 MiB | 0.950 | 1.2% / 0.6% | MEM- |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.1 MiB | 0.998 | 1.5% / 1.0% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.5 MiB | 46.2 MiB | 0.993 | 0.2% / 0.5% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.5 MiB | 1.003 | 0.5% / 0.7% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.4 MiB | 0.998 | 2.5% / 1.4% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.0 MiB | 194.1 MiB | 1.000 | 0.2% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 29.4 MiB | 0.944 | 0.7% / 0.4% | MEM- |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.8 MiB | 41.9 MiB | 1.001 | 0.7% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 13.1 MiB | 1.022 | 2.4% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 15.2 MiB | 1.051 | 2.1% / 1.8% | MEM+ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.3 MiB | 1.000 | 0.5% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 0.993; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 21.3 MiB -> 23.0 MiB (1.082x); 2 MEM+, 10 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 4.0%, 0.4%, 0.4%, 0.6%
Round durations (s): 237, 270, 237, 237, 237 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 1217s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

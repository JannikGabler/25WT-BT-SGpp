A/B `e2e`: A=`WP-44-before` B=`WP-44-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.50ms | 250.52ms | 0.998 | [0.895, 1.114] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 237.35ms | 234.72ms | 0.995 | [0.890, 1.111] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.24ms | 15.77ms | 1.053 | [0.924, 1.199] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.38ms | 244.54ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.94ms | 244.12ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 375.88us | 374.42us | 0.990 | [0.867, 1.130] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.32ms | 492.05ms | 1.010 | [0.980, 1.041] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.80ms | 491.50ms | 1.010 | [0.980, 1.041] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 437.07us | 441.61us | 0.986 | [0.932, 1.044] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 893.65ms | 894.50ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 893.40ms | 894.27ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 204.50us | 196.05us | 1.028 | [0.864, 1.225] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.15ms | 240.11ms | 1.006 | [0.986, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.10ms | 238.08ms | 1.006 | [0.986, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.70ms | 1.70ms | 0.996 | [0.824, 1.204] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.83ms | 486.49ms | 1.017 | [0.977, 1.058] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.89ms | 481.69ms | 1.015 | [0.974, 1.058] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.58ms | 3.56ms | 1.181 | [0.746, 1.871] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.57ms | 207.85ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.51ms | 201.79ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.50ms | 4.49ms | 1.001 | [0.741, 1.353] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.383s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.382s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 452.99us | 465.98us | 0.987 | [0.888, 1.096] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 425.44ms | 432.67ms | 0.984 | [0.917, 1.057] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 374.93ms | 378.84ms | 0.987 | [0.921, 1.058] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 50.50ms | 52.38ms | 0.968 | [0.837, 1.118] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.56ms | 71.72ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.52ms | 70.64ms | 1.000 | [0.987, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.04ms | 1.06ms | 0.989 | [0.966, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.05ms | 318.83ms | 1.010 | [0.993, 1.027] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.51ms | 318.33ms | 1.010 | [0.993, 1.027] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 468.00us | 462.63us | 1.015 | [0.947, 1.087] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 690.83ms | 689.45ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 690.30ms | 688.92ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 446.76us | 443.29us | 1.013 | [0.940, 1.093] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.306s | 1.306s | 0.998 | [0.991, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.306s | 1.306s | 0.998 | [0.991, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 205.26us | 208.06us | 1.003 | [0.755, 1.333] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 84.31ms | 80.01ms | 1.057 | [1.051, 1.062] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 81.61ms | 77.28ms | 1.058 | [1.053, 1.062] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 630.53us | 602.58us | 1.315 | [0.730, 2.368] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.78ms | 185.97ms | 1.102 | [1.096, 1.107] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.92ms | 185.09ms | 1.102 | [1.098, 1.106] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 531.98us | 520.94us | 1.003 | [0.777, 1.294] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.183s | 1.076s | 1.102 | [1.093, 1.110] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.074s | 1.102 | [1.094, 1.110] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.18ms | 1.14ms | 1.027 | [0.819, 1.289] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.533s | 5.137s | 1.077 | [1.073, 1.081] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.531s | 5.135s | 1.077 | [1.073, 1.081] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.17ms | 1.10ms | 1.055 | [0.795, 1.401] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.188s | 1.127s | 1.054 | [1.050, 1.058] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.174s | 1.114s | 1.055 | [1.051, 1.059] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.76ms | 5.92ms | 0.970 | [0.831, 1.132] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.147s | 1.107s | 1.037 | [1.033, 1.041] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.120s | 1.080s | 1.038 | [1.035, 1.042] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.16ms | 13.46ms | 0.983 | [0.954, 1.012] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.41ms | 230.21ms | 1.073 | [1.069, 1.078] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.37ms | 229.17ms | 1.074 | [1.069, 1.079] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 684.17us | 682.49us | 0.990 | [0.921, 1.064] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.489s | 1.391s | 1.071 | [1.065, 1.077] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.487s | 1.389s | 1.071 | [1.065, 1.077] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.12ms | 1.35ms | 0.884 | [0.772, 1.013] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.059s | 6.674s | 1.058 | [1.052, 1.064] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 7.056s | 6.672s | 1.058 | [1.054, 1.063] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.22ms | 1.21ms | 0.984 | [0.644, 1.504] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.37ms | 83.56ms | 0.999 | [0.980, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.00ms | 83.23ms | 0.999 | [0.980, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 260.23us | 263.44us | 1.023 | [0.925, 1.132] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.70ms | 166.88ms | 1.003 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.50ms | 166.69ms | 1.003 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 150.02us | 149.04us | 1.004 | [0.932, 1.081] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.118s | 1.119s | 1.005 | [0.988, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.118s | 1.118s | 1.005 | [0.988, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 156.51us | 165.87us | 0.973 | [0.776, 1.220] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 980.91ms | 982.22ms | 0.998 | [0.985, 1.011] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 980.74ms | 982.05ms | 0.998 | [0.985, 1.011] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 142.75us | 139.47us | 1.008 | [0.955, 1.063] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.621s | 1.633s | 0.995 | [0.989, 1.002] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.621s | 1.633s | 0.995 | [0.989, 1.002] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 91.91us | 92.05us | 0.977 | [0.862, 1.108] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.14ms | 22.10ms | 1.005 | [0.989, 1.021] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.03ms | 21.99ms | 1.005 | [0.988, 1.021] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 74.45us | 72.49us | 1.038 | [0.725, 1.486] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.90ms | 108.16ms | 0.994 | [0.981, 1.008] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.77ms | 108.03ms | 0.994 | [0.981, 1.008] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 80.46us | 81.99us | 0.991 | [0.770, 1.275] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.44ms | 7.45ms | 1.032 | [0.967, 1.101] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.35ms | 7.36ms | 1.032 | [0.967, 1.101] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 63.90us | 61.25us | 1.010 | [0.868, 1.176] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.65ms | 50.21ms | 1.031 | [1.027, 1.035] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.25ms | 49.82ms | 1.031 | [1.027, 1.035] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 261.27us | 260.86us | 1.001 | [0.942, 1.063] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.17ms | 41.97ms | 1.032 | [1.024, 1.041] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.96ms | 41.73ms | 1.033 | [1.024, 1.041] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 128.79us | 128.23us | 0.990 | [0.913, 1.074] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 180.02ms | 175.33ms | 1.021 | [0.998, 1.044] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 179.82ms | 175.14ms | 1.021 | [0.998, 1.044] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 137.59us | 135.49us | 1.012 | [0.994, 1.030] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.35ms | 148.49ms | 1.056 | [0.959, 1.164] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.18ms | 148.32ms | 1.056 | [0.958, 1.164] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 125.85us | 123.06us | 1.046 | [0.977, 1.119] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 397.56ms | 391.05ms | 1.023 | [0.998, 1.049] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 397.45ms | 390.94ms | 1.023 | [0.998, 1.049] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 81.50us | 79.55us | 1.061 | [0.982, 1.146] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.81ms | 6.61ms | 1.367 | [0.624, 2.997] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.70ms | 6.51ms | 1.370 | [0.622, 3.021] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 59.78us | 60.06us | 1.057 | [0.901, 1.241] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 107.19ms | 107.59ms | 1.012 | [0.923, 1.109] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.55ms | 101.06ms | 1.013 | [0.919, 1.116] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.23ms | 2.28ms | 0.974 | [0.896, 1.059] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 365.50ms | 366.52ms | 1.033 | [0.941, 1.133] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 364.79ms | 365.80ms | 1.033 | [0.941, 1.134] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 265.05us | 269.66us | 0.996 | [0.876, 1.132] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.200s | 1.192s | 0.995 | [0.946, 1.047] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.199s | 1.191s | 0.995 | [0.946, 1.047] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 281.11us | 276.78us | 1.008 | [0.666, 1.526] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801s | 1.800s | 0.998 | [0.978, 1.019] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.800s | 1.800s | 0.998 | [0.978, 1.019] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 410.87us | 419.88us | 0.991 | [0.917, 1.070] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 154.77ms | 152.26ms | 0.953 | [0.813, 1.117] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 150.51ms | 148.05ms | 0.953 | [0.812, 1.118] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.21ms | 1.22ms | 0.862 | [0.542, 1.371] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.57ms | 121.76ms | 0.860 | [0.567, 1.304] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 120.85ms | 121.05ms | 0.860 | [0.566, 1.305] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 246.75us | 243.81us | 1.008 | [0.945, 1.074] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.79ms | 239.34ms | 0.885 | [0.638, 1.227] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 238.35ms | 238.91ms | 0.885 | [0.638, 1.227] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 254.57us | 251.15us | 0.870 | [0.566, 1.337] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 269.20ms | 270.00ms | 0.995 | [0.981, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 268.70ms | 269.51ms | 0.995 | [0.981, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 407.88us | 402.21us | 1.012 | [0.986, 1.039] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.61ms | 654.44ms | 0.986 | [0.935, 1.040] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.29ms | 651.12ms | 0.989 | [0.938, 1.044] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.34ms | 1.35ms | 0.756 | [0.356, 1.608] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.05ms | 322.84ms | 0.992 | [0.969, 1.016] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.40ms | 313.35ms | 0.996 | [0.972, 1.019] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.63ms | 3.60ms | 0.869 | [0.573, 1.318] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 101.99ms | 20.12ms | 1.926 | [0.633, 5.859] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.10ms | 1.003 | [0.953, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 80.12ms | 1.35ms | 5.178 | [0.319, 84.154] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 92.31ms | 16.24ms | 1.499 | [0.234, 9.583] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.38ms | 1.21ms | 0.698 | [0.287, 1.698] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 90.62ms | 14.60ms | 1.551 | [0.224, 10.715] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.533s | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.532s | 1.533s | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 207.36us | 196.05us | 0.996 | [0.695, 1.426] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.75ms | 569.66ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.52ms | 569.42ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 172.30us | 172.37us | 1.016 | [0.738, 1.400] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.035s | 1.001 | [0.987, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.035s | 1.035s | 1.001 | [0.987, 1.015] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 441.54us | 462.84us | 1.260 | [0.596, 2.662] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.79ms | 519.82ms | 1.000 | [0.976, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.24ms | 519.31ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 380.70us | 358.77us | 1.010 | [0.453, 2.253] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.563s | 1.000 | [0.992, 1.009] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.562s | 1.000 | [0.992, 1.009] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 550.28us | 540.22us | 1.004 | [0.964, 1.046] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.82ms | 551.68ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.96ms | 550.75ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 498.73us | 499.43us | 0.990 | [0.956, 1.025] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 97.78us | 103.57us | 0.979 | [0.866, 1.106] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.01ms | 503.02ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.89ms | 502.90ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 90.03us | 86.32us | 0.966 | [0.840, 1.112] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 820.63ms | 820.19ms | 1.007 | [0.979, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 820.51ms | 820.08ms | 1.007 | [0.979, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 94.70us | 90.51us | 0.942 | [0.784, 1.132] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.73ms | 345.63ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.63ms | 345.53ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 70.19us | 69.42us | 1.011 | [0.942, 1.085] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.843s | 1.845s | 0.995 | [0.982, 1.008] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.842s | 1.844s | 0.995 | [0.982, 1.008] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 557.54us | 550.77us | 1.011 | [0.959, 1.065] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.78ms | 331.94ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.71ms | 331.87ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 51.89us | 50.15us | 0.953 | [0.767, 1.185] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 0.998 | [0.966, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.103s | 1.104s | 0.998 | [0.966, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 86.60us | 86.60us | 0.992 | [0.800, 1.230] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.155s | 1.156s | 1.002 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.154s | 1.155s | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.13ms | 1.13ms | 1.281 | [0.638, 2.571] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 351.64ms | 351.08ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 350.15ms | 349.63ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 664.05us | 658.74us | 1.158 | [0.778, 1.724] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 497.36ms | 496.79ms | 1.011 | [0.988, 1.036] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 493.45ms | 492.87ms | 1.010 | [0.986, 1.034] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.93ms | 1.92ms | 1.155 | [0.788, 1.692] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 316.36ms | 316.08ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 312.31ms | 312.00ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.88ms | 1.93ms | 1.016 | [0.908, 1.137] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.95ms | 254.06ms | 1.007 | [0.825, 1.229] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 253.72ms | 253.84ms | 1.010 | [0.832, 1.225] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 191.92us | 187.87us | 0.566 | [0.107, 2.980] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.72ms | 98.38ms | 0.986 | [0.935, 1.041] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 98.46ms | 98.14ms | 0.986 | [0.935, 1.041] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 181.17us | 186.97us | 0.978 | [0.836, 1.143] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.064s | 1.064s | 0.993 | [0.879, 1.121] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.064s | 1.064s | 0.993 | [0.879, 1.122] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 190.81us | 192.90us | 0.577 | [0.122, 2.726] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.34ms | 207.37ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.11ms | 207.17ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 166.57us | 170.34us | 1.021 | [0.342, 3.054] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.55ms | 620.96ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.87ms | 619.45ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 213.37us | 233.69us | 0.949 | [0.748, 1.204] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.31ms | 72.17ms | 1.026 | [0.964, 1.093] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.18ms | 72.04ms | 1.026 | [0.964, 1.092] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 75.01us | 74.31us | 1.048 | [0.928, 1.184] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.19ms | 177.21ms | 1.000 | [0.912, 1.097] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.07ms | 177.09ms | 1.000 | [0.912, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 65.37us | 67.61us | 1.019 | [0.877, 1.184] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 139.73ms | 140.46ms | 0.998 | [0.970, 1.027] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 130.91ms | 131.91ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 118.24us | 116.63us | 1.006 | [0.968, 1.046] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 173.39ms | 173.68ms | 0.990 | [0.965, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 40.79us | 39.95us | 1.019 | [0.930, 1.116] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 169.66ms | 170.01ms | 0.989 | [0.964, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 28.56ms | 28.62ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 97.90ms | 97.68ms | 1.003 | [0.996, 1.011] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 37.57us | 37.30us | 1.001 | [0.959, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 94.37ms | 94.08ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.65ms | 4.67ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 85.48ms | 85.49ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 29.40us | 30.31us | 0.993 | [0.951, 1.037] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 84.03ms | 84.05ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 15.39ms | 15.45ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 258.46ms | 259.77ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 42.95us | 40.09us | 1.049 | [0.964, 1.142] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 253.48ms | 254.68ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 42.99ms | 43.20ms | 0.995 | [0.989, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.21ms | 335.17ms | 1.016 | [0.974, 1.060] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 34.36us | 33.87us | 1.021 | [0.952, 1.096] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.71ms | 332.48ms | 1.016 | [0.973, 1.061] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 452.99us | 461.80us | 1.010 | [0.949, 1.075] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 68.93ms | 68.96ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 21.93us | 22.56us | 0.986 | [0.900, 1.080] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.71ms | 68.73ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.99ms | 3.00ms | 0.998 | [0.976, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 177.71ms | 175.22ms | 1.010 | [0.986, 1.034] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.09us | 37.57us | 1.016 | [0.940, 1.098] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 148.60ms | 146.16ms | 1.013 | [0.989, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 12.19ms | 12.14ms | 1.002 | [0.988, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.12ms | 132.22ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 36.32us | 36.39us | 1.010 | [0.990, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.11ms | 129.22ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.14ms | 3.15ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.37ms | 58.53ms | 1.006 | [0.981, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 86.67us | 86.39us | 1.022 | [0.938, 1.113] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 54.03ms | 53.34ms | 1.006 | [0.975, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 251.92us | 256.25us | 1.016 | [0.934, 1.104] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.34ms | 530.76ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 21.58us | 22.49us | 0.979 | [0.726, 1.320] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.29ms | 530.71ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 59.71us | 65.02us | 0.948 | [0.756, 1.190] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.99ms | 548.07ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 30.03us | 30.03us | 0.926 | [0.706, 1.215] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.85ms | 547.93ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 598.47us | 623.12us | 0.982 | [0.934, 1.033] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 186.39ms | 188.17ms | 0.995 | [0.968, 1.023] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.48us | 37.22us | 1.041 | [0.886, 1.224] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 158.27ms | 159.78ms | 0.996 | [0.970, 1.024] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 12.15ms | 12.04ms | 0.997 | [0.964, 1.032] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 36.520s, B = 35.224s, saved = 1.295s (1.037x)
Sum of medians (total, common cases, group expensive/): A = 15.694s, B = 15.693s, saved = 1.02ms (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.011s, B = 1.011s, saved = -22887.0ns (1.000x)
Sum of medians (total, common cases, group refine/): A = 1.019s, B = 1.021s, saved = -1376137.0ns (0.999x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.634s, B = 1.633s, saved = 945.49us (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 105.7 MiB | 97.7 MiB | 0.924 | 17.0% / 16.9% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.007 | 0.6% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 1.004 | 2.0% / 3.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 1.000 | 1.8% / 2.6% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 13.9 MiB | 1.000 | 1.0% / 3.7% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.1 MiB | 0.995 | 1.6% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.1 MiB | 17.1 MiB | 0.998 | 1.1% / 0.9% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.2 MiB | 13.3 MiB | 1.012 | 2.7% / 0.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 174.4 MiB | 168.1 MiB | 0.964 | 9.8% / 11.9% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.8 MiB | 15.6 MiB | 1.053 | 3.8% / 3.1% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.3 MiB | 13.4 MiB | 1.006 | 0.7% / 1.2% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.3 MiB | 13.4 MiB | 1.007 | 2.3% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 13.2 MiB | 0.986 | 1.5% / 3.5% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.3 MiB | 45.7 MiB | 1.010 | 1.2% / 1.6% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.4 MiB | 19.6 MiB | 1.014 | 2.7% / 3.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.0 MiB | 29.1 MiB | 1.004 | 1.2% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.1 MiB | 27.3 MiB | 0.970 | 2.4% / 6.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 50.6 MiB | 0.999 | 0.4% / 0.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.2 MiB | 81.0 MiB | 0.998 | 0.4% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.6 MiB | 19.5 MiB | 0.999 | 0.8% / 1.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 29.0 MiB | 0.979 | 5.0% / 2.9% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.3 MiB | 28.8 MiB | 1.016 | 6.1% / 5.3% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 15.0 MiB | 15.1 MiB | 1.006 | 4.1% / 3.2% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.996 | 1.6% / 2.9% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.8 MiB | 0.998 | 0.8% / 3.0% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.6 MiB | 0.998 | 2.0% / 2.0% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 0.996 | 0.7% / 3.2% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.7 MiB | 12.8 MiB | 1.004 | 2.0% / 2.9% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.8 MiB | 0.993 | 1.7% / 3.3% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 0.998 | 2.9% / 2.4% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 15.9 MiB | 0.993 | 3.1% / 2.8% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.0 MiB | 0.993 | 1.4% / 1.7% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 1.7% / 2.7% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.9 MiB | 13.0 MiB | 1.005 | 1.8% / 1.6% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.7 MiB | 0.996 | 1.8% / 2.8% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 0.999 | 1.1% / 1.4% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.5 MiB | 22.3 MiB | 1.035 | 5.8% / 5.8% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.3 MiB | 0.983 | 2.8% / 1.9% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.4 MiB | 13.2 MiB | 0.990 | 2.1% / 2.8% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 13.2 MiB | 1.014 | 2.8% / 3.2% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 19.0 MiB | 18.9 MiB | 0.994 | 3.1% / 5.3% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.6 MiB | 1.000 | 1.3% / 1.3% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.4 MiB | 13.3 MiB | 0.996 | 1.8% / 4.8% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.2 MiB | 16.4 MiB | 1.007 | 2.5% / 4.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.8 MiB | 13.9 MiB | 1.003 | 1.5% / 2.4% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 15.0 MiB | 1.006 | 1.3% / 0.9% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 0.997 | 1.8% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.3 MiB | 13.3 MiB | 0.998 | 0.7% / 1.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.3 MiB | 13.3 MiB | 0.995 | 3.9% / 3.0% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.5 MiB | 13.5 MiB | 1.004 | 1.3% / 2.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.4 MiB | 13.4 MiB | 1.001 | 1.4% / 2.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.7 MiB | 13.6 MiB | 0.995 | 1.5% / 1.5% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.1 MiB | 1.000 | 3.3% / 1.9% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.1 MiB | 0.999 | 1.2% / 1.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 0.998 | 1.9% / 2.7% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.7 MiB | 1.000 | 2.3% / 1.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.7 MiB | 12.9 MiB | 1.015 | 2.1% / 1.3% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.7 MiB | 12.7 MiB | 1.004 | 1.9% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.1 MiB | 13.1 MiB | 0.997 | 2.2% / 1.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.8 MiB | 12.8 MiB | 0.999 | 2.2% / 1.8% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.000 | 1.3% / 1.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 13.8 MiB | 0.991 | 1.5% / 1.0% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.1 MiB | 0.996 | 2.6% / 1.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.7 MiB | 0.998 | 1.2% / 1.8% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.9 MiB | 14.0 MiB | 1.002 | 1.4% / 1.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.2 MiB | 0.996 | 1.9% / 0.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.5 MiB | 13.4 MiB | 0.995 | 3.2% / 2.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.3 MiB | 1.000 | 1.7% / 2.5% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.3 MiB | 14.1 MiB | 0.988 | 2.6% / 8.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.3 MiB | 21.3 MiB | 1.000 | 1.3% / 3.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.8 MiB | 13.9 MiB | 1.009 | 3.9% / 3.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.3 MiB | 13.9 MiB | 0.973 | 2.6% / 3.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.8 MiB | 59.9 MiB | 1.002 | 0.7% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 35.3 MiB | 0.999 | 0.6% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.3 MiB | 1.000 | 0.2% / 0.5% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.0 MiB | 0.998 | 1.5% / 0.6% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.5 MiB | 46.4 MiB | 0.998 | 0.5% / 0.4% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.4 MiB | 1.000 | 0.4% / 0.2% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.4 MiB | 0.998 | 1.9% / 1.6% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.3 MiB | 194.3 MiB | 1.000 | 0.5% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.2 MiB | 0.999 | 0.1% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.0 MiB | 41.9 MiB | 0.997 | 1.4% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 12.9 MiB | 1.008 | 2.7% / 2.1% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.5 MiB | 14.4 MiB | 0.999 | 2.1% / 0.7% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.7 MiB | 204.2 MiB | 0.998 | 0.4% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `quad/sg/cc-uq/b0/d3/L14` 14.8 MiB -> 15.6 MiB (1.053x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 2.0%
Round durations (s): 239, 239, 239, 239, 247 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1202s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

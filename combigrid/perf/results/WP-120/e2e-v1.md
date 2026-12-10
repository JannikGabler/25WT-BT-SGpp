A/B `e2e`: A=`WP-120-before` B=`WP-120-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.47ms | 258.44ms | 0.997 | [0.894, 1.113] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.38ms | 242.64ms | 0.997 | [0.892, 1.113] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.85ms | 15.94ms | 1.011 | [0.908, 1.125] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 247.67ms | 246.80ms | 1.003 | [0.991, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.60ms | 246.40ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.81ms | 357.17us | 5.481 | [3.409, 8.812] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.24ms | 492.23ms | 1.004 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.38ms | 491.65ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.67ms | 517.59us | 3.089 | [2.748, 3.473] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 898.14ms | 900.50ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 896.03ms | 900.28ms | 0.994 | [0.988, 1.000] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.13ms | 185.50us | 10.851 | [4.857, 24.245] | faster |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.58ms | 240.93ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.37ms | 238.44ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.47ms | 2.12ms | 0.706 | [0.584, 0.854] | SLOWER |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.76ms | 487.43ms | 1.007 | [0.995, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.22ms | 481.03ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.38ms | 5.15ms | 1.236 | [1.103, 1.385] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.92ms | 209.47ms | 1.017 | [1.004, 1.030] | faster |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.75ms | 201.92ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 8.40ms | 5.92ms | 1.419 | [1.050, 1.917] | faster |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.380s | 2.381s | 1.000 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.68ms | 532.12us | 3.669 | [2.291, 5.877] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 437.47ms | 435.17ms | 0.994 | [0.916, 1.079] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 376.84ms | 375.95ms | 0.990 | [0.896, 1.095] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 53.53ms | 51.67ms | 1.037 | [0.897, 1.198] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.14ms | 71.82ms | 1.006 | [0.985, 1.028] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.09ms | 70.75ms | 1.007 | [0.986, 1.028] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.01ms | 1.05ms | 0.958 | [0.941, 0.975] | SLOWER |
| quad/sg/cc-uq/b0/d5/L10 | total | 318.84ms | 318.40ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 316.99ms | 317.98ms | 0.996 | [0.992, 1.000] | SLOWER |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.80ms | 363.45us | 4.732 | [4.179, 5.357] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 686.12ms | 687.80ms | 1.001 | [0.993, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.53ms | 687.16ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.65ms | 526.32us | 3.068 | [2.760, 3.410] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.304s | 1.304s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.301s | 1.303s | 0.998 | [0.993, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.34ms | 206.31us | 12.069 | [9.083, 16.037] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | total | 86.18ms | 84.03ms | 1.024 | [1.017, 1.031] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 83.09ms | 80.89ms | 1.026 | [1.019, 1.033] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 571.23us | 647.08us | 0.907 | [0.741, 1.110] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.78ms | 196.57ms | 1.041 | [1.036, 1.046] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.84ms | 196.01ms | 1.039 | [1.036, 1.043] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 635.69us | 466.96us | 1.358 | [1.053, 1.752] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.135s | 1.040 | [1.036, 1.044] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.180s | 1.134s | 1.041 | [1.037, 1.044] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 656.71us | 1.11ms | 0.458 | [0.330, 0.637] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.534s | 5.373s | 1.028 | [1.023, 1.033] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.532s | 5.371s | 1.028 | [1.024, 1.033] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 399.98us | 1.21ms | 0.319 | [0.240, 0.424] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.192s | 1.163s | 1.025 | [1.022, 1.029] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.177s | 1.144s | 1.028 | [1.024, 1.032] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.48ms | 9.29ms | 0.695 | [0.596, 0.812] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.138s | 1.013 | [1.008, 1.018] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.125s | 1.105s | 1.017 | [1.012, 1.023] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.80ms | 17.36ms | 0.781 | [0.731, 0.835] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.99ms | 239.53ms | 1.034 | [1.022, 1.045] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.87ms | 238.57ms | 1.031 | [1.025, 1.037] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 740.45us | 567.25us | 1.758 | [0.747, 4.138] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.479s | 1.434s | 1.031 | [1.027, 1.035] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.477s | 1.433s | 1.032 | [1.028, 1.035] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 844.45us | 1.12ms | 0.560 | [0.306, 1.026] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.980s | 6.831s | 1.022 | [1.016, 1.028] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.979s | 6.828s | 1.022 | [1.018, 1.027] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 414.44us | 2.13ms | 0.263 | [0.145, 0.476] | SLOWER |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.01ms | 83.82ms | 1.008 | [0.990, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.57ms | 83.43ms | 1.008 | [0.990, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 329.09us | 336.49us | 0.957 | [0.876, 1.045] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.04ms | 166.80ms | 0.997 | [0.977, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.91ms | 166.64ms | 0.998 | [0.977, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 78.29us | 94.01us | 0.820 | [0.760, 0.885] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.123s | 1.122s | 1.012 | [0.969, 1.056] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.123s | 1.122s | 1.012 | [0.969, 1.056] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 145.48us | 147.36us | 0.970 | [0.774, 1.217] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 988.35ms | 985.24ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 988.18ms | 985.07ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 128.51us | 125.92us | 1.028 | [0.975, 1.085] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.631s | 1.632s | 0.998 | [0.988, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.631s | 1.632s | 0.998 | [0.988, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 86.74us | 95.19us | 0.907 | [0.806, 1.021] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.41ms | 22.11ms | 0.995 | [0.961, 1.030] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.32ms | 22.01ms | 0.995 | [0.961, 1.030] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 51.61us | 57.62us | 0.925 | [0.647, 1.324] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.20ms | 108.01ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.09ms | 107.90ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 68.37us | 69.07us | 0.988 | [0.768, 1.272] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.43ms | 7.42ms | 1.009 | [0.748, 1.362] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.35ms | 7.32ms | 1.010 | [0.746, 1.367] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 54.41us | 53.99us | 0.984 | [0.779, 1.241] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.90ms | 51.64ms | 1.055 | [0.925, 1.203] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.61ms | 51.34ms | 1.055 | [0.924, 1.205] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 159.10us | 163.57us | 0.958 | [0.897, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.20ms | 43.03ms | 1.005 | [0.995, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.02ms | 42.84ms | 1.005 | [0.996, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 86.81us | 87.16us | 1.034 | [0.924, 1.157] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.87ms | 177.40ms | 0.991 | [0.977, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.68ms | 177.22ms | 0.991 | [0.977, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 122.50us | 121.80us | 0.999 | [0.960, 1.038] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 152.07ms | 150.56ms | 1.010 | [1.007, 1.014] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.92ms | 150.41ms | 1.010 | [1.007, 1.014] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 109.58us | 108.46us | 1.011 | [0.992, 1.030] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 396.37ms | 393.27ms | 1.013 | [0.996, 1.030] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 396.28ms | 393.16ms | 1.013 | [0.996, 1.030] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 67.19us | 70.40us | 0.955 | [0.876, 1.041] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.62ms | 6.66ms | 0.998 | [0.984, 1.012] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.53ms | 6.57ms | 0.998 | [0.985, 1.012] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 49.59us | 50.49us | 1.015 | [0.874, 1.179] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.45ms | 106.00ms | 1.004 | [0.967, 1.043] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 98.90ms | 99.26ms | 1.006 | [0.965, 1.048] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.23ms | 2.32ms | 0.963 | [0.886, 1.047] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 366.97ms | 369.00ms | 0.997 | [0.972, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 366.29ms | 368.28ms | 0.997 | [0.971, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 225.45us | 248.00us | 0.892 | [0.785, 1.014] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.193s | 1.195s | 1.002 | [0.979, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.191s | 1.195s | 1.000 | [0.978, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.16ms | 252.61us | 8.480 | [5.604, 12.832] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.808s | 0.997 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.802s | 1.808s | 0.996 | [0.976, 1.017] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.75ms | 443.56us | 3.859 | [3.572, 4.170] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 151.59ms | 154.40ms | 0.979 | [0.974, 0.985] | SLOWER |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 147.33ms | 149.98ms | 0.980 | [0.974, 0.986] | SLOWER |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.18ms | 1.26ms | 0.933 | [0.868, 1.002] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 124.25ms | 122.91ms | 1.009 | [0.982, 1.037] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 123.57ms | 122.12ms | 1.010 | [0.983, 1.038] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 209.59us | 254.78us | 0.843 | [0.768, 0.924] | SLOWER |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.74ms | 237.39ms | 1.036 | [0.930, 1.156] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.28ms | 236.98ms | 1.027 | [0.919, 1.147] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.21ms | 231.94us | 10.636 | [7.365, 15.359] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.78ms | 270.83ms | 1.001 | [0.941, 1.065] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 271.19ms | 270.31ms | 0.996 | [0.938, 1.057] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.53ms | 417.09us | 4.378 | [2.620, 7.317] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 663.87ms | 664.85ms | 0.999 | [0.947, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 660.63ms | 660.41ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.67ms | 3.82ms | 0.701 | [0.687, 0.715] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.67ms | 329.04ms | 0.980 | [0.964, 0.996] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.86ms | 314.76ms | 1.002 | [0.978, 1.025] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.25ms | 13.51ms | 0.514 | [0.454, 0.581] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.74ms | 43.89ms | 0.449 | [0.417, 0.483] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.14ms | 35.05ms | 0.491 | [0.466, 0.518] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.43ms | 7.76ms | 0.297 | [0.247, 0.357] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.18ms | 9.98ms | 0.244 | [0.176, 0.336] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 6.68ms | 0.174 | [0.116, 0.261] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 822.87us | 1.19ms | 0.546 | [0.269, 1.107] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.534s | 1.532s | 1.001 | [0.994, 1.009] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.531s | 1.532s | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 2.28ms | 189.83us | 11.839 | [8.266, 16.955] | faster |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 570.24ms | 570.17ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 568.10ms | 569.93ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 2.14ms | 162.87us | 16.320 | [8.995, 29.611] | faster |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.035s | 1.001 | [0.987, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.035s | 0.999 | [0.985, 1.013] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.27ms | 442.44us | 5.788 | [4.117, 8.138] | faster |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.48ms | 520.03ms | 1.001 | [0.977, 1.026] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 518.29ms | 519.56ms | 0.998 | [0.977, 1.018] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 2.01ms | 302.76us | 6.614 | [2.965, 14.755] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.562s | 1.562s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.20ms | 711.61us | 1.683 | [1.615, 1.753] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.53ms | 551.01ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.11ms | 550.16ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.22ms | 655.67us | 1.877 | [1.813, 1.944] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.001 | [0.987, 1.015] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.001 | [0.987, 1.015] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 104.13us | 98.13us | 1.046 | [0.920, 1.189] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.83ms | 503.09ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.72ms | 502.99ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 89.19us | 77.24us | 1.124 | [1.033, 1.223] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 820.00ms | 819.75ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.86ms | 819.64ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 97.57us | 88.63us | 1.106 | [0.956, 1.279] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.41ms | 345.31ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.32ms | 345.21ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 64.11us | 66.35us | 0.940 | [0.845, 1.047] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.847s | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.843s | 1.846s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.19ms | 705.95us | 1.699 | [1.640, 1.760] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.86ms | 331.69ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.79ms | 331.61ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 65.86us | 50.84us | 1.249 | [1.031, 1.512] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.105s | 0.997 | [0.965, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.105s | 0.997 | [0.965, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 93.52us | 98.55us | 0.967 | [0.884, 1.058] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.154s | 1.153s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.151s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.74ms | 1.54ms | 1.153 | [1.078, 1.233] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.96ms | 350.09ms | 1.000 | [0.988, 1.011] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.48ms | 348.40ms | 1.000 | [0.989, 1.012] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 610.41us | 871.89us | 0.696 | [0.655, 0.739] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.12ms | 497.25ms | 0.996 | [0.972, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.46ms | 491.79ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.46ms | 5.27ms | 0.669 | [0.642, 0.698] | SLOWER |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.45ms | 316.88ms | 0.995 | [0.992, 0.999] | SLOWER |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.32ms | 311.14ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.81ms | 5.34ms | 0.716 | [0.705, 0.728] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 252.80ms | 252.45ms | 1.004 | [0.822, 1.225] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 250.32ms | 252.22ms | 0.992 | [0.817, 1.204] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.31ms | 182.22us | 15.918 | [9.634, 26.302] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.35ms | 98.05ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.20ms | 97.82ms | 0.982 | [0.976, 0.989] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.09ms | 170.41us | 12.097 | [11.149, 13.124] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.061s | 1.062s | 0.999 | [0.885, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.059s | 1.062s | 0.998 | [0.883, 1.127] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.18ms | 203.31us | 10.886 | [9.551, 12.408] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 209.33ms | 207.27ms | 1.008 | [0.997, 1.019] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 205.58ms | 207.05ms | 0.994 | [0.987, 1.000] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 3.38ms | 177.12us | 17.002 | [5.686, 50.840] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 622.72ms | 621.13ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.86ms | 619.61ms | 0.995 | [0.990, 1.001] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 2.94ms | 193.88us | 13.561 | [8.533, 21.553] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.23ms | 72.13ms | 0.978 | [0.913, 1.048] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.10ms | 72.01ms | 0.978 | [0.913, 1.048] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 73.12us | 73.12us | 0.973 | [0.843, 1.123] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.84ms | 177.28ms | 1.031 | [0.940, 1.131] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.71ms | 177.15ms | 1.031 | [0.940, 1.130] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 63.90us | 63.97us | 1.017 | [0.875, 1.182] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.73ms | 142.18ms | 1.003 | [0.975, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.49ms | 132.82ms | 1.003 | [0.974, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 112.72us | 109.37us | 0.998 | [0.955, 1.044] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 36.322s, B = 35.891s, saved = 430.71ms (1.012x)
Sum of medians (total, common cases, group expensive/): A = 15.687s, B = 15.687s, saved = 803.26us (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.014s, B = 1.013s, saved = 792.60us (1.001x)
Result sanity (rel. error vs exact): worst growth in `interp/dsg/cc/b0/d3/L9/p64`: A 4.52e-16 -> B 6.78e-16 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 102.9 MiB | 103.6 MiB | 1.007 | 17.6% / 16.6% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.2 MiB | 13.1 MiB | 0.992 | 2.6% / 1.0% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 0.996 | 3.3% / 1.2% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 0.999 | 1.4% / 2.1% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.6 MiB | 14.2 MiB | 1.045 | 0.8% / 2.0% | MEM+ |
| quad/sg/equi-exp/b1/d15/L6 | 18.8 MiB | 17.4 MiB | 0.926 | 0.6% / 1.6% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 20.8 MiB | 18.5 MiB | 0.887 | 1.0% / 1.6% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.007 | 3.1% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 176.9 MiB | 180.7 MiB | 1.021 | 16.7% / 8.8% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.8 MiB | 15.2 MiB | 1.025 | 6.1% / 3.6% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.2 MiB | 0.999 | 2.3% / 2.2% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.006 | 1.9% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.1 MiB | 0.995 | 4.1% / 2.6% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.9 MiB | 45.2 MiB | 0.985 | 2.1% / 2.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.9 MiB | 19.7 MiB | 1.041 | 3.4% / 5.5% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.9 MiB | 28.6 MiB | 0.990 | 6.2% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.3 MiB | 27.6 MiB | 1.009 | 4.7% / 4.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 51.8 MiB | 52.0 MiB | 1.003 | 0.6% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 84.7 MiB | 84.6 MiB | 0.999 | 0.1% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 19.4 MiB | 1.023 | 2.3% / 1.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.3 MiB | 28.9 MiB | 1.021 | 2.8% / 5.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.5 MiB | 28.6 MiB | 1.004 | 2.1% / 4.4% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.8 MiB | 14.9 MiB | 1.012 | 2.5% / 2.2% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.6 MiB | 12.7 MiB | 1.010 | 2.5% / 2.4% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 0.996 | 2.6% / 1.6% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.6 MiB | 0.998 | 1.3% / 2.4% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.7 MiB | 1.015 | 3.2% / 2.0% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.6 MiB | 12.7 MiB | 1.003 | 1.8% / 1.0% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.6 MiB | 12.7 MiB | 1.015 | 2.5% / 1.3% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.001 | 1.4% / 3.2% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 15.7 MiB | 0.974 | 4.4% / 3.6% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.0 MiB | 0.999 | 2.1% / 3.2% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.002 | 0.7% / 2.3% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.7 MiB | 0.994 | 0.9% / 2.0% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 1.002 | 1.8% / 1.8% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.7 MiB | 1.008 | 1.6% / 1.7% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.4 MiB | 21.9 MiB | 1.024 | 7.1% / 14.9% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.2 MiB | 0.987 | 2.0% / 1.8% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.2 MiB | 13.2 MiB | 1.005 | 0.9% / 2.8% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 12.9 MiB | 0.991 | 2.6% / 2.5% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.9 MiB | 18.6 MiB | 0.981 | 3.6% / 5.3% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.6 MiB | 1.010 | 1.0% / 2.2% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.4 MiB | 13.3 MiB | 1.069 | 3.5% / 5.5% | MEM+ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.3 MiB | 16.2 MiB | 0.996 | 2.7% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.7 MiB | 13.1 MiB | 0.955 | 1.9% / 0.4% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.3 MiB | 14.0 MiB | 0.915 | 1.2% / 1.5% | MEM- |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.6 MiB | 12.9 MiB | 0.948 | 2.9% / 1.9% | MEM- |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.8 MiB | 0.998 | 3.3% / 2.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.1 MiB | 0.992 | 4.1% / 3.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.4 MiB | 13.4 MiB | 1.000 | 3.1% / 0.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.3 MiB | 1.001 | 3.0% / 2.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.5 MiB | 1.003 | 1.8% / 1.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.8 MiB | 12.8 MiB | 1.001 | 1.1% / 2.4% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.9 MiB | 12.9 MiB | 0.999 | 1.0% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.6 MiB | 12.6 MiB | 1.000 | 2.8% / 1.3% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.8 MiB | 1.011 | 1.1% / 3.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.6 MiB | 1.000 | 2.0% / 3.1% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.8 MiB | 1.016 | 1.8% / 2.0% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.006 | 1.4% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.6 MiB | 12.7 MiB | 1.009 | 1.5% / 3.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.6 MiB | 12.6 MiB | 1.005 | 2.0% / 1.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 14.1 MiB | 1.007 | 1.3% / 1.1% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.3 MiB | 16.3 MiB | 1.000 | 1.1% / 1.5% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.4 MiB | 13.3 MiB | 0.995 | 2.2% / 2.6% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.6 MiB | 0.981 | 0.7% / 1.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.1 MiB | 13.3 MiB | 1.011 | 2.9% / 3.2% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.3 MiB | 1.005 | 1.7% / 3.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 13.1 MiB | 0.986 | 2.9% / 3.4% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.4 MiB | 14.2 MiB | 0.984 | 5.3% / 3.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.1 MiB | 21.1 MiB | 1.000 | 3.5% / 5.6% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.7 MiB | 14.1 MiB | 1.029 | 3.8% / 3.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.9 MiB | 13.8 MiB | 0.998 | 3.7% / 1.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.8 MiB | 59.8 MiB | 1.000 | 1.1% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `interplin/dsg/equi/b1/d8/L5/p256` 12.4 MiB -> 13.3 MiB (1.069x); 2 MEM+, 5 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 226, 226, 226, 226, 226 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1131s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

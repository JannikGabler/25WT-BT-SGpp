A/B `e2e`: A=`WP-127-before` B=`WP-127-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.35ms | 258.22ms | 1.005 | [0.900, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.29ms | 240.22ms | 1.007 | [0.902, 1.125] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.02ms | 17.69ms | 0.968 | [0.870, 1.078] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.82ms | 244.38ms | 1.002 | [0.990, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.40ms | 243.93ms | 1.002 | [0.991, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 376.72us | 370.30us | 1.006 | [0.882, 1.149] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.24ms | 495.75ms | 0.997 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.74ms | 495.18ms | 0.997 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 420.51us | 443.49us | 0.941 | [0.881, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 899.33ms | 892.84ms | 1.008 | [1.002, 1.014] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 899.09ms | 892.61ms | 1.008 | [1.002, 1.015] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 209.59us | 200.58us | 1.037 | [0.871, 1.235] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.05ms | 240.53ms | 0.993 | [0.978, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.96ms | 238.50ms | 0.993 | [0.978, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.70ms | 1.007 | [0.832, 1.218] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.87ms | 487.13ms | 0.986 | [0.946, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.01ms | 482.28ms | 0.986 | [0.946, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.62ms | 3.61ms | 1.004 | [0.896, 1.125] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.79ms | 207.68ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.73ms | 201.52ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.49ms | 4.51ms | 0.997 | [0.738, 1.347] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.385s | 2.387s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.385s | 2.387s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 445.73us | 439.30us | 1.182 | [0.719, 1.941] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 436.20ms | 420.73ms | 1.013 | [0.949, 1.082] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 380.98ms | 360.49ms | 1.024 | [0.945, 1.109] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.75ms | 59.07ms | 0.945 | [0.818, 1.092] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.66ms | 71.93ms | 0.999 | [0.985, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.59ms | 70.85ms | 0.999 | [0.987, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.04ms | 1.04ms | 0.980 | [0.935, 1.027] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 318.95ms | 318.97ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.43ms | 318.46ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 469.68us | 461.02us | 1.018 | [0.951, 1.091] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 693.67ms | 691.43ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 693.16ms | 690.89ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 440.28us | 450.12us | 0.974 | [0.893, 1.062] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.311s | 1.304s | 1.006 | [0.995, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.311s | 1.304s | 1.006 | [0.995, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 223.00us | 209.31us | 1.062 | [0.799, 1.411] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.66ms | 85.51ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.55ms | 82.39ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 643.79us | 614.32us | 0.822 | [0.447, 1.511] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.67ms | 205.16ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.89ms | 204.28ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 499.15us | 531.42us | 0.939 | [0.728, 1.211] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.180s | 1.190s | 0.992 | [0.983, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.178s | 1.188s | 0.992 | [0.983, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.02ms | 1.15ms | 0.933 | [0.727, 1.196] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.532s | 5.534s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.530s | 5.532s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.66ms | 1.19ms | 1.212 | [0.912, 1.609] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.189s | 1.190s | 0.997 | [0.992, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.175s | 1.176s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.54ms | 5.57ms | 0.908 | [0.714, 1.153] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.150s | 1.149s | 1.005 | [0.994, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.122s | 1.122s | 1.004 | [0.993, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.25ms | 13.19ms | 1.006 | [0.977, 1.037] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.18ms | 247.34ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.37ms | 246.27ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 686.05us | 684.02us | 1.005 | [0.935, 1.080] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.491s | 1.491s | 1.002 | [0.992, 1.012] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.490s | 1.489s | 1.002 | [0.992, 1.012] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.13ms | 1.15ms | 0.924 | [0.680, 1.257] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.060s | 7.058s | 0.997 | [0.991, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 7.057s | 7.056s | 0.997 | [0.992, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 999.42us | 1.20ms | 1.011 | [0.661, 1.545] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.46ms | 83.87ms | 0.995 | [0.977, 1.014] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.11ms | 83.50ms | 0.995 | [0.977, 1.014] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 254.22us | 266.79us | 0.957 | [0.876, 1.045] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.17ms | 167.41ms | 1.000 | [0.979, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.97ms | 167.20ms | 1.000 | [0.979, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 149.32us | 152.11us | 0.984 | [0.912, 1.063] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.119s | 1.120s | 1.005 | [0.986, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.119s | 1.120s | 1.005 | [0.986, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 159.10us | 167.97us | 0.977 | [0.779, 1.225] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 984.05ms | 984.03ms | 0.995 | [0.983, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 983.86ms | 983.84ms | 0.995 | [0.983, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 146.46us | 149.88us | 0.976 | [0.875, 1.090] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.631s | 1.628s | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.631s | 1.628s | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 92.61us | 94.01us | 1.032 | [0.906, 1.176] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.02ms | 22.12ms | 0.995 | [0.983, 1.007] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.91ms | 22.01ms | 0.995 | [0.983, 1.007] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 71.17us | 72.08us | 1.020 | [0.713, 1.459] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.04ms | 108.11ms | 0.939 | [0.790, 1.116] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.91ms | 107.98ms | 0.939 | [0.790, 1.116] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 83.04us | 81.50us | 1.007 | [0.783, 1.296] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.41ms | 7.50ms | 1.143 | [0.702, 1.860] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.32ms | 7.41ms | 1.144 | [0.699, 1.870] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 59.78us | 60.55us | 1.041 | [0.895, 1.212] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.71ms | 51.64ms | 0.964 | [0.868, 1.072] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.31ms | 51.24ms | 0.981 | [0.925, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 272.03us | 261.69us | 0.508 | [0.071, 3.624] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.32ms | 43.16ms | 0.985 | [0.940, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.11ms | 42.95ms | 0.985 | [0.940, 1.033] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 126.97us | 129.28us | 0.957 | [0.913, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 186.41ms | 180.72ms | 1.016 | [0.957, 1.080] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 186.20ms | 180.53ms | 1.016 | [0.956, 1.080] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 150.93us | 137.94us | 1.063 | [0.987, 1.145] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.26ms | 151.78ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.10ms | 151.62ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 121.59us | 124.95us | 0.969 | [0.956, 0.982] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 396.22ms | 395.47ms | 1.005 | [0.992, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 396.11ms | 395.36ms | 1.005 | [0.992, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 78.78us | 80.39us | 0.856 | [0.563, 1.301] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.75ms | 6.68ms | 1.013 | [0.984, 1.042] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.65ms | 6.56ms | 1.014 | [0.986, 1.042] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 59.78us | 60.76us | 0.982 | [0.960, 1.005] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 108.32ms | 106.92ms | 1.010 | [0.972, 1.049] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 101.60ms | 100.18ms | 1.011 | [0.970, 1.053] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.25ms | 2.37ms | 0.986 | [0.907, 1.072] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 367.22ms | 363.99ms | 1.010 | [0.985, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 366.44ms | 363.24ms | 1.010 | [0.984, 1.037] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 277.69us | 268.12us | 1.046 | [0.916, 1.194] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.215s | 1.194s | 1.036 | [0.987, 1.089] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.215s | 1.193s | 1.036 | [0.986, 1.088] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 295.71us | 269.10us | 1.644 | [0.507, 5.325] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.802s | 1.005 | [0.984, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.804s | 1.802s | 1.005 | [0.984, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 417.16us | 413.46us | 1.013 | [0.937, 1.094] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 153.06ms | 151.67ms | 0.989 | [0.939, 1.041] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.78ms | 147.25ms | 0.989 | [0.938, 1.042] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.24ms | 1.23ms | 0.971 | [0.849, 1.112] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.29ms | 121.75ms | 0.999 | [0.985, 1.014] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 120.57ms | 121.03ms | 0.999 | [0.985, 1.014] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 228.80us | 238.85us | 0.993 | [0.937, 1.053] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.56ms | 237.62ms | 1.001 | [0.952, 1.052] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 237.13ms | 237.19ms | 1.001 | [0.952, 1.052] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 251.99us | 254.78us | 0.987 | [0.925, 1.053] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 269.71ms | 269.62ms | 0.997 | [0.985, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.20ms | 269.10ms | 0.997 | [0.985, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 408.85us | 400.89us | 1.005 | [0.964, 1.048] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.17ms | 654.98ms | 1.003 | [0.951, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.57ms | 651.60ms | 1.002 | [0.950, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.59ms | 1.36ms | 1.176 | [1.157, 1.195] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.12ms | 323.15ms | 0.992 | [0.955, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.63ms | 313.49ms | 0.992 | [0.961, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.44ms | 3.65ms | 1.131 | [0.915, 1.399] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.18ms | 20.13ms | 1.311 | [0.514, 3.342] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.07ms | 17.13ms | 0.998 | [0.948, 1.050] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.49ms | 1.36ms | 1.729 | [0.124, 24.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 17.45ms | 15.27ms | 0.977 | [0.259, 3.686] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.977 | [0.903, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 15.58ms | 13.63ms | 1.012 | [0.238, 4.311] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.532s | 1.532s | 1.002 | [0.995, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.532s | 1.532s | 1.002 | [0.995, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 202.47us | 196.46us | 1.051 | [0.734, 1.506] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.89ms | 569.86ms | 0.995 | [0.983, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.65ms | 569.63ms | 0.995 | [0.983, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 173.76us | 169.09us | 0.987 | [0.717, 1.360] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.035s | 0.996 | [0.982, 1.011] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.035s | 1.035s | 0.996 | [0.982, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 449.92us | 456.41us | 1.002 | [0.905, 1.109] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.76ms | 519.92ms | 1.000 | [0.976, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.24ms | 519.41ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 354.93us | 385.31us | 0.936 | [0.420, 2.089] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.564s | 1.009 | [0.986, 1.034] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.563s | 1.009 | [0.986, 1.034] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 567.32us | 550.98us | 1.031 | [0.993, 1.070] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.11ms | 550.95ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.21ms | 550.07ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 535.75us | 510.19us | 1.059 | [1.022, 1.098] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 87.23us | 98.27us | 0.885 | [0.783, 1.000] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.88ms | 503.86ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.77ms | 503.75ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 81.16us | 83.46us | 0.976 | [0.855, 1.114] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 820.17ms | 819.75ms | 0.994 | [0.967, 1.022] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 820.06ms | 819.63ms | 0.994 | [0.967, 1.022] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 80.25us | 87.44us | 0.904 | [0.796, 1.027] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.32ms | 345.07ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.23ms | 344.97ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 68.79us | 69.70us | 0.973 | [0.862, 1.098] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.848s | 1.848s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.847s | 1.847s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 567.88us | 528.84us | 1.062 | [1.033, 1.093] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.96ms | 331.96ms | 1.009 | [0.981, 1.038] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.89ms | 331.87ms | 1.009 | [0.981, 1.038] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 50.21us | 51.61us | 0.979 | [0.808, 1.185] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.103s | 1.003 | [0.971, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.103s | 1.003 | [0.971, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 81.64us | 86.74us | 0.934 | [0.776, 1.124] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.156s | 1.156s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.154s | 1.154s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.15ms | 1.13ms | 1.021 | [0.979, 1.064] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 351.12ms | 351.92ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 349.69ms | 349.82ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 639.81us | 659.30us | 0.666 | [0.239, 1.858] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.89ms | 496.82ms | 1.001 | [0.978, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 492.75ms | 492.90ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 2.16ms | 1.92ms | 1.126 | [1.104, 1.150] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 316.38ms | 316.06ms | 0.997 | [0.989, 1.006] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 312.08ms | 312.01ms | 0.997 | [0.988, 1.006] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 2.16ms | 1.92ms | 1.136 | [1.109, 1.162] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.78ms | 253.77ms | 1.011 | [0.828, 1.234] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 253.55ms | 253.55ms | 1.011 | [0.833, 1.227] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 186.20us | 186.47us | 1.040 | [0.779, 1.390] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.42ms | 98.45ms | 1.006 | [0.988, 1.024] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 98.20ms | 98.22ms | 1.006 | [0.988, 1.024] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 169.36us | 170.76us | 0.993 | [0.915, 1.077] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.065s | 1.066s | 0.999 | [0.885, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.064s | 1.065s | 0.999 | [0.884, 1.129] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 206.52us | 206.24us | 1.024 | [0.898, 1.167] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.59ms | 207.81ms | 1.001 | [0.985, 1.016] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.37ms | 207.60ms | 1.001 | [0.985, 1.016] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 176.42us | 176.35us | 0.998 | [0.334, 2.985] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.41ms | 621.52ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.80ms | 620.07ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 240.60us | 221.60us | 1.018 | [0.762, 1.360] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.17ms | 71.96ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.04ms | 71.83ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 75.29us | 76.20us | 0.962 | [0.880, 1.053] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.14ms | 177.20ms | 1.002 | [0.914, 1.099] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.02ms | 177.07ms | 1.002 | [0.914, 1.099] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 66.63us | 66.70us | 1.006 | [0.865, 1.169] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 143.25ms | 142.61ms | 1.058 | [0.934, 1.199] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 133.77ms | 133.48ms | 1.061 | [0.930, 1.211] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 115.80us | 117.05us | 0.986 | [0.929, 1.046] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 195.41ms | 172.34ms | 1.136 | [1.130, 1.141] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 41.84us | 39.39us | 1.037 | [0.947, 1.136] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 191.67ms | 168.43ms | 1.140 | [1.134, 1.146] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 52.15ms | 28.47ms | 1.830 | [1.820, 1.840] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 98.74ms | 97.76ms | 1.008 | [0.994, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 36.74us | 37.16us | 0.994 | [0.962, 1.028] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 95.11ms | 94.14ms | 1.009 | [0.994, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.70ms | 4.66ms | 1.222 | [1.216, 1.228] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 95.38ms | 85.14ms | 1.122 | [1.110, 1.133] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 29.33us | 30.52us | 0.979 | [0.947, 1.011] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 93.94ms | 83.68ms | 1.124 | [1.112, 1.135] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 25.79ms | 15.39ms | 1.675 | [1.669, 1.681] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 299.92ms | 260.71ms | 1.142 | [1.108, 1.176] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 44.21us | 41.76us | 1.084 | [0.992, 1.183] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 293.07ms | 255.27ms | 1.139 | [1.105, 1.174] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 74.23ms | 43.13ms | 1.719 | [1.712, 1.726] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.66ms | 335.28ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 33.87us | 34.36us | 0.975 | [0.925, 1.028] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.01ms | 332.26ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 436.85us | 464.37us | 0.946 | [0.905, 0.990] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.82ms | 68.89ms | 1.013 | [1.007, 1.018] | faster |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 22.35us | 21.79us | 1.048 | [0.984, 1.115] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.58ms | 68.67ms | 1.013 | [1.007, 1.018] | faster |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.64ms | 3.02ms | 1.203 | [1.191, 1.216] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 187.67ms | 181.38ms | 1.043 | [1.019, 1.069] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.30us | 37.57us | 0.977 | [0.909, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 156.58ms | 150.14ms | 1.053 | [1.028, 1.078] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 20.18ms | 12.24ms | 1.659 | [1.635, 1.682] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.44ms | 132.11ms | 0.993 | [0.966, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 36.25us | 35.76us | 1.007 | [0.955, 1.061] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.44ms | 129.11ms | 0.994 | [0.969, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.71ms | 3.17ms | 1.151 | [1.116, 1.188] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.78ms | 59.16ms | 1.011 | [0.986, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 83.88us | 85.77us | 0.984 | [0.947, 1.024] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.97ms | 53.62ms | 1.009 | [0.978, 1.040] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 300.66us | 265.40us | 1.163 | [1.122, 1.204] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.93ms | 530.80ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 21.30us | 20.81us | 1.017 | [0.945, 1.096] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.88ms | 530.75ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 55.80us | 61.60us | 0.906 | [0.787, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.90ms | 547.95ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 27.94us | 29.33us | 0.868 | [0.641, 1.176] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.77ms | 547.76ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 589.11us | 601.26us | 0.975 | [0.909, 1.046] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 200.81ms | 191.93ms | 1.044 | [1.005, 1.083] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 40.09us | 41.14us | 0.917 | [0.740, 1.137] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 169.89ms | 161.23ms | 1.052 | [1.012, 1.094] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 18.43ms | 11.55ms | 1.580 | [1.532, 1.629] | faster |

Sum of medians (total, common cases, group suite): A = 36.431s, B = 36.384s, saved = 47.42ms (1.001x)
Sum of medians (total, common cases, group expensive/): A = 15.696s, B = 15.697s, saved = -630259.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.014s, B = 1.013s, saved = 691.91us (1.001x)
Sum of medians (total, common cases, group refine/): A = 1.094s, B = 1.020s, saved = 73.81ms (1.072x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.660s, B = 1.643s, saved = 16.21ms (1.010x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 106.3 MiB | 99.1 MiB | 0.932 | 18.4% / 15.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.4 MiB | 13.3 MiB | 0.996 | 2.4% / 2.5% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 13.3 MiB | 1.002 | 3.0% / 3.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.4 MiB | 13.5 MiB | 1.009 | 3.7% / 3.7% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 13.9 MiB | 0.998 | 1.4% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.2 MiB | 1.004 | 1.8% / 2.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.1 MiB | 0.997 | 1.7% / 1.6% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.4 MiB | 13.5 MiB | 1.009 | 2.3% / 2.7% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 172.3 MiB | 185.2 MiB | 1.075 | 12.3% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.1 MiB | 15.6 MiB | 1.031 | 5.5% / 5.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.5 MiB | 13.5 MiB | 0.997 | 1.7% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.4 MiB | 13.4 MiB | 1.002 | 4.0% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 13.5 MiB | 1.006 | 0.6% / 1.9% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.7 MiB | 45.7 MiB | 1.000 | 0.7% / 1.8% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.7 MiB | 19.7 MiB | 1.001 | 5.7% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.7 MiB | 29.6 MiB | 0.998 | 4.9% / 4.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.8 MiB | 28.1 MiB | 1.013 | 6.2% / 2.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.7 MiB | 50.6 MiB | 0.999 | 0.3% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.2 MiB | 81.2 MiB | 1.001 | 0.5% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 20.1 MiB | 19.8 MiB | 0.988 | 4.5% / 3.4% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.0 MiB | 29.5 MiB | 1.017 | 5.3% / 2.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 29.1 MiB | 28.7 MiB | 0.988 | 8.7% / 7.4% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 15.2 MiB | 15.1 MiB | 0.991 | 3.5% / 2.6% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.0 MiB | 1.000 | 1.3% / 2.6% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.010 | 2.1% / 1.0% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.9 MiB | 0.998 | 4.4% / 1.7% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 0.997 | 3.6% / 1.8% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.8 MiB | 12.8 MiB | 1.001 | 2.4% / 1.8% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.9 MiB | 1.000 | 1.1% / 1.8% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 1.003 | 1.5% / 2.0% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 16.1 MiB | 0.996 | 4.0% / 2.7% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.2 MiB | 13.2 MiB | 1.000 | 1.4% / 2.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.1 MiB | 1.010 | 1.3% / 1.5% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.1 MiB | 13.0 MiB | 0.993 | 2.1% / 1.6% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.8 MiB | 0.998 | 1.4% / 2.2% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 0.995 | 1.5% / 1.8% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.8 MiB | 22.1 MiB | 1.016 | 4.5% / 10.1% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.5 MiB | 0.992 | 2.4% / 1.9% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.4 MiB | 13.5 MiB | 1.009 | 1.1% / 1.9% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.3 MiB | 13.2 MiB | 0.993 | 2.9% / 1.0% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.9 MiB | 19.1 MiB | 1.012 | 5.3% / 2.4% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.7 MiB | 13.7 MiB | 1.001 | 1.9% / 1.5% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.5 MiB | 13.3 MiB | 0.988 | 1.2% / 2.4% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.4 MiB | 16.3 MiB | 0.999 | 2.4% / 1.7% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.9 MiB | 14.0 MiB | 1.012 | 2.3% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.0 MiB | 14.9 MiB | 0.995 | 0.8% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.3 MiB | 0.993 | 1.3% / 2.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.3 MiB | 13.3 MiB | 1.000 | 1.0% / 0.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.5 MiB | 13.5 MiB | 1.000 | 1.9% / 1.4% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.7 MiB | 13.7 MiB | 0.998 | 2.6% / 2.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.4 MiB | 13.5 MiB | 1.003 | 3.1% / 1.5% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.7 MiB | 13.8 MiB | 1.009 | 2.6% / 1.5% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.2 MiB | 0.998 | 1.9% / 2.9% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.3 MiB | 1.009 | 1.3% / 2.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 1.000 | 1.9% / 1.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.9 MiB | 0.996 | 1.0% / 2.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.9 MiB | 1.010 | 2.3% / 0.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.9 MiB | 1.011 | 2.6% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.1 MiB | 13.2 MiB | 1.000 | 1.3% / 2.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.9 MiB | 12.9 MiB | 1.000 | 0.9% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.7 MiB | 12.8 MiB | 1.006 | 3.9% / 2.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.9 MiB | 14.0 MiB | 1.005 | 0.6% / 1.1% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.2 MiB | 16.1 MiB | 0.998 | 1.6% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.7 MiB | 0.995 | 1.1% / 2.0% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 14.0 MiB | 0.999 | 0.7% / 1.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.2 MiB | 0.991 | 3.5% / 3.9% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.6 MiB | 13.6 MiB | 1.002 | 2.1% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.4 MiB | 13.3 MiB | 0.994 | 1.4% / 0.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.3 MiB | 14.1 MiB | 0.992 | 2.9% / 3.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.2 MiB | 21.2 MiB | 0.998 | 2.7% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 14.1 MiB | 1.008 | 3.5% / 4.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.2 MiB | 14.3 MiB | 1.006 | 3.5% / 4.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.0 MiB | 60.2 MiB | 1.003 | 0.3% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.4 MiB | 35.4 MiB | 0.999 | 0.4% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.2 MiB | 35.3 MiB | 1.001 | 0.9% / 1.2% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.2 MiB | 0.997 | 1.0% / 0.9% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.8 MiB | 46.5 MiB | 0.833 | 0.5% / 0.6% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.5 MiB | 0.999 | 0.7% / 0.7% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 1.002 | 0.9% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.4 MiB | 194.3 MiB | 1.000 | 0.5% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.3 MiB | 1.000 | 0.8% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 42.0 MiB | 1.003 | 1.2% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 12.9 MiB | 1.001 | 1.9% / 1.4% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 14.6 MiB | 1.009 | 2.3% / 2.2% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.5 MiB | 204.1 MiB | 0.998 | 0.7% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `quad/sg/cc-uq/b0/d2/L20` 172.3 MiB -> 185.2 MiB (1.075x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 243, 242, 242, 241, 241 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1209s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

A/B `e2e`: A=`WP-122-before` B=`WP-122-sat`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.09ms | 252.63ms | 0.995 | [0.892, 1.110] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 235.24ms | 236.07ms | 0.992 | [0.888, 1.108] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.82ms | 16.38ms | 1.041 | [0.925, 1.172] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.62ms | 244.95ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.18ms | 244.48ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 381.89us | 428.19us | 0.917 | [0.803, 1.046] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.11ms | 493.22ms | 0.996 | [0.986, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.63ms | 492.72ms | 0.996 | [0.986, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 409.13us | 446.77us | 0.912 | [0.861, 0.965] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | total | 899.77ms | 898.77ms | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 899.54ms | 898.53ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 204.98us | 213.43us | 0.952 | [0.799, 1.134] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.72ms | 240.21ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.65ms | 238.00ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.71ms | 1.84ms | 0.932 | [0.771, 1.127] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.65ms | 486.56ms | 0.998 | [0.985, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.71ms | 481.14ms | 0.998 | [0.984, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.64ms | 4.13ms | 0.926 | [0.796, 1.078] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.54ms | 208.67ms | 0.995 | [0.982, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.43ms | 202.11ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.52ms | 5.03ms | 0.899 | [0.666, 1.215] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.381s | 2.384s | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.381s | 2.384s | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 427.57us | 447.89us | 0.950 | [0.855, 1.055] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 441.41ms | 433.27ms | 1.035 | [0.972, 1.103] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 378.67ms | 372.06ms | 1.021 | [0.939, 1.110] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 59.09ms | 51.71ms | 1.096 | [0.948, 1.266] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.42ms | 72.42ms | 0.995 | [0.960, 1.030] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.27ms | 71.35ms | 0.994 | [0.960, 1.030] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.03ms | 1.05ms | 0.987 | [0.937, 1.040] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.44ms | 319.43ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.01ms | 318.96ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 376.16us | 409.69us | 0.909 | [0.837, 0.987] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | total | 685.92ms | 687.11ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 685.41ms | 686.60ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 395.02us | 440.28us | 0.923 | [0.856, 0.996] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.313s | 1.305s | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.313s | 1.305s | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 202.40us | 213.15us | 0.948 | [0.714, 1.260] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.72ms | 85.81ms | 0.996 | [0.990, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.61ms | 82.65ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 640.51us | 643.93us | 0.983 | [0.804, 1.203] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.57ms | 204.66ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.98ms | 203.98ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 492.45us | 566.69us | 0.868 | [0.672, 1.119] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.182s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.179s | 1.180s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 998.73us | 1.13ms | 0.683 | [0.380, 1.227] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.534s | 5.537s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.532s | 5.535s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.19ms | 1.30ms | 0.881 | [0.643, 1.205] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.190s | 1.192s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.177s | 1.175s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.48ms | 8.71ms | 0.668 | [0.562, 0.796] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.149s | 1.155s | 0.993 | [0.987, 1.000] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.122s | 1.123s | 0.997 | [0.990, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.24ms | 17.53ms | 0.745 | [0.721, 0.769] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.80ms | 246.92ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.12ms | 246.16ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 592.18us | 637.16us | 0.924 | [0.860, 0.993] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.478s | 1.478s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.477s | 1.476s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.11ms | 1.22ms | 0.870 | [0.632, 1.198] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.974s | 6.975s | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.972s | 6.973s | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.18ms | 1.46ms | 0.869 | [0.515, 1.464] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.05ms | 83.93ms | 0.993 | [0.965, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.56ms | 83.55ms | 0.993 | [0.965, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 336.28us | 326.30us | 1.084 | [0.951, 1.236] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.10ms | 166.91ms | 1.003 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.96ms | 166.77ms | 1.003 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 91.07us | 92.54us | 0.980 | [0.910, 1.055] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.121s | 1.120s | 0.996 | [0.984, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.120s | 1.120s | 0.996 | [0.984, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 143.73us | 145.90us | 0.983 | [0.784, 1.233] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 986.99ms | 987.90ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 986.82ms | 987.74ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 130.18us | 122.71us | 1.020 | [0.925, 1.124] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.628s | 1.633s | 0.998 | [0.989, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.628s | 1.633s | 0.998 | [0.989, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 81.30us | 85.91us | 0.940 | [0.889, 0.994] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.11ms | 22.14ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.02ms | 22.03ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 58.04us | 57.83us | 0.953 | [0.666, 1.364] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.21ms | 107.99ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.09ms | 107.87ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 70.33us | 72.64us | 0.968 | [0.752, 1.246] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.46ms | 7.47ms | 0.937 | [0.837, 1.048] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.37ms | 7.39ms | 0.936 | [0.835, 1.050] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 51.61us | 54.20us | 0.933 | [0.802, 1.086] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.74ms | 51.67ms | 1.005 | [0.965, 1.047] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.44ms | 51.40ms | 1.005 | [0.965, 1.047] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 165.38us | 169.57us | 0.981 | [0.949, 1.013] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.04ms | 43.21ms | 0.999 | [0.990, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.87ms | 43.03ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 91.07us | 91.14us | 0.995 | [0.948, 1.044] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 180.92ms | 180.47ms | 0.986 | [0.950, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 180.73ms | 180.27ms | 0.986 | [0.950, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 123.27us | 124.95us | 0.981 | [0.960, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.84ms | 153.17ms | 0.996 | [0.981, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.69ms | 153.01ms | 0.996 | [0.981, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 110.56us | 113.35us | 0.981 | [0.938, 1.027] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 398.39ms | 396.66ms | 1.009 | [0.993, 1.025] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 398.29ms | 396.56ms | 1.009 | [0.993, 1.025] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 70.05us | 74.66us | 0.924 | [0.834, 1.025] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.66ms | 6.66ms | 1.030 | [0.945, 1.123] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.55ms | 6.56ms | 1.030 | [0.943, 1.125] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 52.52us | 53.92us | 1.027 | [0.896, 1.178] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.16ms | 105.26ms | 1.030 | [0.957, 1.109] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 98.52ms | 98.57ms | 1.032 | [0.954, 1.116] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.25ms | 2.24ms | 1.014 | [0.933, 1.102] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 364.46ms | 367.16ms | 0.985 | [0.960, 1.010] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 363.77ms | 366.47ms | 0.985 | [0.959, 1.011] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 249.12us | 264.00us | 0.932 | [0.820, 1.059] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.198s | 1.192s | 1.003 | [0.980, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.198s | 1.191s | 1.003 | [0.981, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 261.41us | 266.86us | 0.974 | [0.644, 1.474] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.807s | 1.803s | 1.003 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.806s | 1.803s | 1.003 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 411.08us | 460.95us | 0.883 | [0.817, 0.954] | SLOWER |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 153.58ms | 152.11ms | 1.015 | [0.897, 1.150] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 149.28ms | 147.88ms | 1.016 | [0.893, 1.154] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.23ms | 1.19ms | 0.994 | [0.916, 1.079] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.86ms | 121.86ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.15ms | 121.14ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 220.21us | 236.48us | 0.931 | [0.873, 0.993] | SLOWER |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.36ms | 242.47ms | 0.984 | [0.965, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.94ms | 242.04ms | 0.984 | [0.965, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 234.46us | 248.84us | 0.929 | [0.863, 1.000] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.31ms | 270.78ms | 1.005 | [1.002, 1.009] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 271.83ms | 270.26ms | 1.006 | [1.002, 1.009] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 384.89us | 423.17us | 0.920 | [0.882, 0.960] | SLOWER |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.60ms | 654.41ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.74ms | 650.90ms | 1.000 | [0.948, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.50ms | 1.48ms | 1.036 | [0.991, 1.082] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.04ms | 323.43ms | 1.003 | [0.987, 1.020] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.57ms | 313.39ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.35ms | 4.32ms | 1.061 | [0.917, 1.227] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.23ms | 99.58ms | 0.503 | [0.177, 1.432] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.08ms | 17.09ms | 0.999 | [0.950, 1.051] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.50ms | 80.51ms | 0.146 | [0.012, 1.767] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 18.46ms | 107.77ms | 0.752 | [0.095, 5.970] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.23ms | 3.42ms | 0.824 | [0.162, 4.203] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 16.81ms | 101.86ms | 0.750 | [0.088, 6.363] | ~ (noise) |

Sum of medians (total, common cases): A = 36.316s, B = 36.485s, saved = -168523102.0ns (0.995x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 103.8 MiB | 105.4 MiB | 1.015 | 16.4% / 9.5% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.011 | 2.5% / 3.8% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 13.0 MiB | 1.013 | 2.0% / 2.7% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.1 MiB | 1.011 | 2.3% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.6 MiB | 14.0 MiB | 1.023 | 2.0% / 1.7% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.8 MiB | 16.9 MiB | 1.066 | 1.8% / 1.9% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 16.7 MiB | 17.9 MiB | 1.068 | 0.8% / 0.5% | MEM+ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 12.9 MiB | 0.985 | 2.2% / 3.7% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 177.3 MiB | 177.0 MiB | 0.998 | 11.8% / 14.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.0 MiB | 15.1 MiB | 1.002 | 6.5% / 4.1% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.2 MiB | 1.006 | 2.7% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 0.999 | 2.5% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 0.999 | 0.6% / 1.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.4 MiB | 45.8 MiB | 1.008 | 2.6% / 1.8% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.7 MiB | 19.6 MiB | 0.993 | 3.8% / 1.3% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.4 MiB | 29.0 MiB | 0.988 | 4.3% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.1 MiB | 27.9 MiB | 0.994 | 2.5% / 1.9% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.3 MiB | 52.2 MiB | 1.038 | 0.8% / 0.2% | MEM+ |
| quad/dsg/equi-exp/b1/d20/L6 | 80.8 MiB | 83.8 MiB | 1.038 | 0.5% / 0.2% | MEM+ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.8 MiB | 20.0 MiB | 1.008 | 3.1% / 0.5% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.2 MiB | 29.5 MiB | 1.010 | 2.3% / 5.2% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.9 MiB | 28.7 MiB | 0.994 | 7.9% / 6.3% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.9 MiB | 14.9 MiB | 0.999 | 2.3% / 1.5% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.7 MiB | 12.7 MiB | 1.001 | 1.1% / 3.4% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.7 MiB | 1.012 | 2.2% / 1.3% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.6 MiB | 1.011 | 4.2% / 1.3% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.6 MiB | 1.012 | 1.1% / 1.8% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.6 MiB | 12.6 MiB | 1.002 | 1.7% / 2.1% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.6 MiB | 12.6 MiB | 1.002 | 1.1% / 0.7% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.5 MiB | 1.007 | 1.4% / 0.8% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.7 MiB | 15.8 MiB | 1.009 | 2.7% / 4.7% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.9 MiB | 13.0 MiB | 1.006 | 0.5% / 1.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.8 MiB | 1.007 | 2.2% / 1.9% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.6 MiB | 1.001 | 0.9% / 1.4% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.5 MiB | 1.003 | 1.5% / 0.8% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.005 | 1.3% / 2.4% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.8 MiB | 22.2 MiB | 1.022 | 7.4% / 9.4% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.4 MiB | 1.014 | 2.9% / 1.6% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.0 MiB | 13.2 MiB | 1.009 | 3.1% / 2.4% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 13.0 MiB | 1.001 | 2.2% / 2.2% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.8 MiB | 18.7 MiB | 0.994 | 5.0% / 3.2% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.4 MiB | 0.999 | 2.8% / 4.0% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.2 MiB | 1.005 | 3.4% / 1.6% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.2 MiB | 16.0 MiB | 0.988 | 2.6% / 2.2% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.6 MiB | 1.006 | 4.7% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 14.9 MiB | 1.001 | 2.0% / 2.1% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.1 MiB | 13.2 MiB | 1.006 | 1.3% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.0 MiB | 13.0 MiB | 1.003 | 1.8% / 1.8% | ~ |

Peak memory (common cases): geomean B/A = 1.008; largest B/A: `quad/sg/equi-exp/b1/d20/L5` 16.7 MiB -> 17.9 MiB (1.068x); 4 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 156, 156, 156, 156, 156 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 778s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

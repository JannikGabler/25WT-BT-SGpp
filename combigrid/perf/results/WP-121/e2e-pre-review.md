A/B `e2e`: A=`WP-121-before` B=`WP-121-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.58ms | 257.84ms | 0.997 | [0.894, 1.113] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 240.14ms | 241.90ms | 0.998 | [0.894, 1.115] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.95ms | 15.94ms | 0.984 | [0.864, 1.120] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.40ms | 244.11ms | 1.000 | [0.989, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.96ms | 243.68ms | 1.000 | [0.989, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 378.68us | 376.02us | 1.011 | [0.886, 1.154] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.61ms | 492.09ms | 1.001 | [0.990, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.03ms | 491.56ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 502.57us | 463.95us | 1.096 | [1.011, 1.189] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.19ms | 891.98ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 891.97ms | 891.77ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 190.88us | 195.34us | 1.002 | [0.842, 1.193] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.28ms | 239.77ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.85ms | 237.81ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 2.08ms | 1.61ms | 1.294 | [1.070, 1.565] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 488.40ms | 485.86ms | 1.002 | [0.990, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.11ms | 480.85ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.09ms | 3.75ms | 1.350 | [1.205, 1.512] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 208.84ms | 208.07ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.43ms | 201.85ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 5.87ms | 4.61ms | 1.271 | [0.941, 1.718] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.386s | 2.385s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.386s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 541.75us | 474.08us | 1.143 | [1.029, 1.270] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 436.65ms | 437.20ms | 0.978 | [0.875, 1.094] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 377.61ms | 381.02ms | 0.968 | [0.853, 1.098] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 53.73ms | 51.25ms | 1.054 | [0.912, 1.218] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.98ms | 71.79ms | 1.004 | [0.990, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.91ms | 70.73ms | 1.004 | [0.991, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.04ms | 1.015 | [0.995, 1.035] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 318.79ms | 318.79ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.37ms | 318.37ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 374.77us | 359.19us | 1.049 | [0.980, 1.124] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 688.76ms | 690.65ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 688.15ms | 690.11ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 509.35us | 476.18us | 1.071 | [0.969, 1.184] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.300s | 1.300s | 0.998 | [0.992, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.299s | 1.300s | 0.998 | [0.992, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 197.79us | 194.93us | 1.007 | [0.758, 1.339] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.83ms | 83.61ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.79ms | 80.96ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 629.62us | 561.66us | 1.645 | [0.766, 3.534] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.69ms | 196.62ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 195.94ms | 196.02ms | 0.997 | [0.989, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 493.29us | 489.80us | 0.999 | [0.774, 1.289] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.135s | 1.135s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.133s | 1.133s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.39ms | 1.26ms | 0.984 | [0.501, 1.931] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.371s | 5.375s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.369s | 5.373s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.39ms | 962.48us | 1.289 | [0.971, 1.712] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.163s | 1.163s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.145s | 1.148s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.11ms | 6.00ms | 1.463 | [1.254, 1.708] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.138s | 1.136s | 1.003 | [0.998, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.105s | 1.107s | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 17.22ms | 13.56ms | 1.264 | [1.227, 1.302] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.94ms | 239.47ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.02ms | 238.81ms | 0.999 | [0.992, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 554.82us | 576.33us | 0.968 | [0.900, 1.040] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.434s | 1.434s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.432s | 1.432s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.17ms | 1.15ms | 1.163 | [1.016, 1.332] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.829s | 6.828s | 0.998 | [0.990, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.827s | 6.826s | 0.998 | [0.990, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 2.09ms | 1.00ms | 1.817 | [1.188, 2.777] | faster |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.19ms | 84.25ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.79ms | 83.82ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 327.69us | 324.27us | 0.988 | [0.888, 1.100] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 168.31ms | 166.53ms | 1.012 | [0.992, 1.033] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 168.16ms | 166.39ms | 1.012 | [0.992, 1.033] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 89.88us | 86.88us | 1.023 | [0.950, 1.102] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.119s | 1.119s | 1.004 | [0.993, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.118s | 1.119s | 1.004 | [0.993, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 147.50us | 132.21us | 1.095 | [0.873, 1.374] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 985.75ms | 985.23ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 985.58ms | 985.09ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 122.78us | 123.48us | 1.044 | [0.947, 1.150] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.633s | 1.635s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.633s | 1.634s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 77.17us | 84.51us | 0.994 | [0.829, 1.190] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.09ms | 22.01ms | 1.005 | [1.000, 1.011] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.99ms | 21.92ms | 1.005 | [1.000, 1.011] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 56.36us | 55.59us | 1.029 | [0.719, 1.473] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.13ms | 108.48ms | 0.977 | [0.917, 1.040] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.01ms | 108.36ms | 0.977 | [0.917, 1.040] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 69.21us | 69.56us | 0.988 | [0.768, 1.272] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.43ms | 7.43ms | 1.011 | [0.972, 1.052] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.33ms | 7.35ms | 1.010 | [0.971, 1.051] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 64.74us | 50.49us | 1.238 | [1.064, 1.441] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.61ms | 51.52ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.32ms | 51.25ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 162.03us | 164.06us | 0.961 | [0.906, 1.020] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.62ms | 42.81ms | 0.966 | [0.882, 1.057] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.45ms | 42.62ms | 0.966 | [0.881, 1.058] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 87.30us | 84.23us | 1.000 | [0.920, 1.086] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.84ms | 176.37ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.66ms | 176.18ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 123.97us | 124.04us | 1.007 | [0.948, 1.069] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 150.54ms | 150.42ms | 0.994 | [0.965, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 150.39ms | 150.28ms | 0.994 | [0.966, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 106.79us | 108.74us | 0.954 | [0.893, 1.020] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 394.13ms | 394.59ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 394.04ms | 394.49ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 65.30us | 66.42us | 0.933 | [0.818, 1.065] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.55ms | 6.62ms | 0.994 | [0.982, 1.006] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.46ms | 6.52ms | 0.994 | [0.983, 1.005] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 51.89us | 50.63us | 0.997 | [0.847, 1.173] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 107.62ms | 107.83ms | 1.107 | [0.804, 1.523] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.97ms | 101.27ms | 1.112 | [0.795, 1.555] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.26ms | 2.28ms | 0.995 | [0.915, 1.082] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 368.65ms | 365.31ms | 1.106 | [0.842, 1.453] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 367.96ms | 364.63ms | 1.106 | [0.842, 1.453] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 262.74us | 251.29us | 1.070 | [0.941, 1.216] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.196s | 1.189s | 1.005 | [0.982, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.196s | 1.188s | 1.005 | [0.983, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 244.58us | 254.43us | 0.949 | [0.627, 1.435] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.803s | 1.803s | 1.001 | [0.981, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.802s | 1.803s | 1.001 | [0.981, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 404.31us | 478.34us | 0.858 | [0.778, 0.947] | SLOWER |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.63ms | 152.23ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.30ms | 147.97ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.25ms | 1.18ms | 1.055 | [0.955, 1.165] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.06ms | 122.27ms | 1.000 | [0.923, 1.082] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.28ms | 121.58ms | 0.999 | [0.922, 1.082] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 239.62us | 220.63us | 1.129 | [1.036, 1.231] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.32ms | 241.41ms | 1.017 | [0.933, 1.109] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.89ms | 240.99ms | 1.017 | [0.933, 1.109] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 241.86us | 228.66us | 1.035 | [0.985, 1.087] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.92ms | 270.33ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.42ms | 269.84ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 388.87us | 377.70us | 1.028 | [0.977, 1.082] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.43ms | 654.51ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.11ms | 650.99ms | 1.001 | [0.948, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.74ms | 1.37ms | 2.002 | [1.979, 2.026] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.89ms | 322.55ms | 0.999 | [0.983, 1.015] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.70ms | 313.40ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.61ms | 3.44ms | 2.205 | [2.157, 2.254] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 29.09ms | 20.02ms | 1.508 | [0.321, 7.081] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.11ms | 17.05ms | 1.003 | [0.953, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 11.72ms | 1.20ms | 5.176 | [0.191, 140.180] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 14.13ms | 15.44ms | 1.159 | [0.309, 4.349] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.22ms | 1.20ms | 1.466 | [0.422, 5.096] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 12.74ms | 13.72ms | 1.158 | [0.301, 4.461] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.532s | 1.533s | 1.000 | [0.992, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.532s | 1.533s | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 184.73us | 194.02us | 0.976 | [0.681, 1.397] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.86ms | 569.68ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.62ms | 569.46ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 179.07us | 170.83us | 1.027 | [0.746, 1.414] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.035s | 1.000 | [0.986, 1.015] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.034s | 1.034s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 433.22us | 442.16us | 0.982 | [0.888, 1.087] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.76ms | 519.60ms | 1.000 | [0.976, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.25ms | 519.09ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 320.08us | 330.49us | 0.947 | [0.424, 2.112] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.564s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.563s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 722.85us | 521.01us | 1.409 | [1.359, 1.460] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.75ms | 551.02ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.90ms | 550.14ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 679.76us | 477.85us | 1.414 | [1.365, 1.464] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 90.93us | 94.28us | 0.973 | [0.829, 1.143] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.50ms | 503.05ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.40ms | 502.94ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 73.54us | 75.64us | 0.970 | [0.892, 1.056] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.35ms | 819.15ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.24ms | 819.06ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 91.70us | 76.76us | 1.116 | [0.999, 1.246] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.42ms | 345.20ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.33ms | 345.11ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 63.90us | 62.44us | 1.023 | [0.953, 1.098] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.845s | 0.998 | [0.993, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.844s | 0.998 | [0.993, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 734.45us | 529.46us | 1.400 | [1.342, 1.461] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.92ms | 331.87ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.86ms | 331.80ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 48.19us | 44.00us | 1.147 | [0.947, 1.389] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 88.98us | 87.23us | 1.070 | [0.976, 1.173] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.152s | 1.152s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.150s | 1.000 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.50ms | 1.13ms | 1.332 | [1.294, 1.371] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.02ms | 350.02ms | 1.002 | [0.993, 1.010] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.38ms | 348.52ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 842.14us | 713.14us | 1.192 | [1.123, 1.266] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.03ms | 495.16ms | 1.001 | [0.978, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.60ms | 491.46ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.17ms | 1.63ms | 1.947 | [1.907, 1.987] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 314.55ms | 315.34ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.04ms | 311.40ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.12ms | 1.68ms | 1.839 | [1.764, 1.918] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 252.27ms | 252.53ms | 0.999 | [0.818, 1.219] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 252.05ms | 252.30ms | 0.999 | [0.823, 1.212] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 178.37us | 190.18us | 0.941 | [0.704, 1.257] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 97.85ms | 98.03ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 97.63ms | 97.79ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 174.88us | 179.77us | 0.974 | [0.898, 1.057] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.061s | 1.061s | 1.000 | [0.886, 1.129] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.061s | 1.061s | 1.000 | [0.885, 1.130] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 185.08us | 182.77us | 1.019 | [0.894, 1.161] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 208.52ms | 206.86ms | 1.015 | [0.989, 1.041] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 208.32ms | 206.65ms | 1.015 | [0.989, 1.042] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 162.94us | 167.55us | 0.942 | [0.315, 2.817] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.22ms | 621.16ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.78ms | 619.66ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 180.40us | 189.69us | 0.853 | [0.539, 1.350] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.04ms | 72.03ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.92ms | 71.90ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 69.63us | 71.10us | 0.954 | [0.858, 1.060] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.34ms | 177.39ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.17ms | 177.27ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 64.60us | 61.95us | 1.069 | [0.920, 1.242] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 141.49ms | 140.19ms | 1.006 | [0.978, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 132.30ms | 131.16ms | 1.005 | [0.982, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 109.72us | 111.95us | 1.012 | [0.921, 1.112] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.844s, B = 35.827s, saved = 17.51ms (1.000x)
Sum of medians (total, common cases, group expensive/): A = 15.679s, B = 15.677s, saved = 1.43ms (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.012s, B = 1.011s, saved = 1.32ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 100.2 MiB | 103.6 MiB | 1.034 | 17.5% / 9.2% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.001 | 4.8% / 2.7% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 13.0 MiB | 0.986 | 3.3% / 1.7% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.1 MiB | 1.001 | 2.9% / 1.6% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.1 MiB | 13.5 MiB | 0.959 | 1.5% / 1.1% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 17.4 MiB | 16.2 MiB | 0.932 | 2.9% / 1.3% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 18.2 MiB | 16.9 MiB | 0.927 | 1.1% / 2.4% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 13.2 MiB | 13.1 MiB | 0.992 | 3.4% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 175.0 MiB | 172.4 MiB | 0.985 | 9.1% / 14.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 15.0 MiB | 0.980 | 6.0% / 6.1% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.1 MiB | 0.991 | 3.6% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 1.002 | 1.3% / 3.1% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.3 MiB | 1.007 | 2.1% / 2.3% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.2 MiB | 45.4 MiB | 1.006 | 2.0% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.4 MiB | 19.5 MiB | 1.007 | 3.7% / 3.6% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.2 MiB | 28.8 MiB | 0.987 | 3.8% / 4.2% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.5 MiB | 27.6 MiB | 1.001 | 6.1% / 3.1% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 52.0 MiB | 49.1 MiB | 0.945 | 0.4% / 0.4% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 84.6 MiB | 80.3 MiB | 0.948 | 0.2% / 0.4% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 19.8 MiB | 20.0 MiB | 1.010 | 3.6% / 2.6% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.1 MiB | 28.9 MiB | 0.992 | 3.0% / 6.0% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 29.3 MiB | 28.7 MiB | 0.979 | 5.7% / 9.3% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.8 MiB | 14.8 MiB | 1.005 | 3.8% / 2.7% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.7 MiB | 12.7 MiB | 1.003 | 1.4% / 1.6% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.6 MiB | 0.996 | 1.4% / 1.2% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.6 MiB | 1.002 | 1.7% / 1.2% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 1.001 | 3.1% / 1.0% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.5 MiB | 12.6 MiB | 1.009 | 1.6% / 3.0% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.6 MiB | 12.6 MiB | 0.999 | 1.6% / 1.8% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 0.995 | 2.4% / 2.8% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.6 MiB | 15.8 MiB | 1.009 | 5.5% / 3.5% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.0 MiB | 1.006 | 0.9% / 0.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.8 MiB | 0.998 | 0.9% / 2.3% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.7 MiB | 0.997 | 1.5% / 1.8% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 1.000 | 1.4% / 1.0% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.7 MiB | 1.012 | 1.4% / 1.2% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 23.0 MiB | 22.6 MiB | 0.983 | 8.4% / 15.2% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.3 MiB | 0.999 | 2.0% / 1.8% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.2 MiB | 1.007 | 3.1% / 4.2% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 13.0 MiB | 1.003 | 1.3% / 3.7% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.6 MiB | 18.5 MiB | 0.995 | 3.3% / 5.8% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.6 MiB | 1.002 | 3.0% / 2.6% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.2 MiB | 1.003 | 3.3% / 2.8% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.1 MiB | 1.004 | 2.1% / 1.6% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.3 MiB | 13.5 MiB | 1.013 | 1.2% / 2.2% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.7 MiB | 14.6 MiB | 0.994 | 2.8% / 0.4% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.0 MiB | 13.5 MiB | 1.041 | 3.0% / 5.1% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.9 MiB | 13.0 MiB | 1.005 | 4.5% / 0.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.3 MiB | 13.2 MiB | 0.991 | 3.2% / 2.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.6 MiB | 13.4 MiB | 0.990 | 2.6% / 2.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.1 MiB | 0.996 | 2.9% / 2.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.6 MiB | 1.006 | 2.5% / 2.3% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.8 MiB | 13.0 MiB | 1.011 | 2.3% / 2.3% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.0 MiB | 12.9 MiB | 0.991 | 1.0% / 0.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.6 MiB | 0.992 | 1.3% / 2.0% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.8 MiB | 1.010 | 2.2% / 2.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.6 MiB | 0.998 | 1.4% / 2.2% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.7 MiB | 0.993 | 1.2% / 1.1% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.8 MiB | 12.9 MiB | 1.005 | 2.5% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.6 MiB | 12.7 MiB | 1.001 | 1.4% / 1.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.5 MiB | 12.6 MiB | 1.006 | 4.6% / 0.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.1 MiB | 13.5 MiB | 0.962 | 2.5% / 2.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.2 MiB | 15.7 MiB | 0.971 | 1.4% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.3 MiB | 13.8 MiB | 1.041 | 1.4% / 1.3% | MEM+ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.5 MiB | 13.8 MiB | 1.026 | 0.8% / 0.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.1 MiB | 13.1 MiB | 1.000 | 2.1% / 2.0% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.2 MiB | 0.995 | 2.9% / 3.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.0 MiB | 1.001 | 1.2% / 1.5% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.0 MiB | 14.3 MiB | 1.021 | 7.7% / 2.9% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.1 MiB | 21.0 MiB | 0.995 | 1.9% / 2.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.8 MiB | 13.8 MiB | 0.999 | 3.5% / 5.9% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.9 MiB | 14.0 MiB | 1.007 | 4.5% / 3.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.7 MiB | 59.7 MiB | 0.999 | 0.7% / 0.5% | ~ |

Peak memory (common cases): geomean B/A = 0.997; largest B/A: `mivec/sg/cc-exp/b1/d15/S10/n300` 13.0 MiB -> 13.5 MiB (1.041x); 1 MEM+, 5 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 225, 225, 225, 225, 225 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1126s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

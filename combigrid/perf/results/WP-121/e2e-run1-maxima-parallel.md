A/B `e2e`: A=`WP-121-before` B=`WP-121-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 255.22ms | 253.52ms | 1.002 | [0.898, 1.118] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.50ms | 236.52ms | 1.006 | [0.901, 1.124] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.69ms | 15.71ms | 0.944 | [0.848, 1.051] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.25ms | 245.02ms | 0.998 | [0.986, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.80ms | 242.69ms | 1.005 | [0.994, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 365.62us | 1.70ms | 0.183 | [0.106, 0.316] | SLOWER |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.42ms | 492.18ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.88ms | 490.37ms | 1.003 | [0.992, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 530.86us | 1.70ms | 0.315 | [0.280, 0.355] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | total | 896.48ms | 892.32ms | 1.006 | [0.993, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 896.24ms | 890.00ms | 1.009 | [0.997, 1.022] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 186.61us | 2.13ms | 0.079 | [0.044, 0.141] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.45ms | 239.75ms | 1.003 | [0.999, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.98ms | 237.74ms | 1.001 | [0.993, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 2.07ms | 1.62ms | 1.278 | [1.057, 1.546] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.21ms | 485.89ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.92ms | 480.92ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.05ms | 3.72ms | 1.245 | [0.979, 1.585] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.30ms | 208.23ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.81ms | 202.06ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 5.90ms | 4.60ms | 1.276 | [0.944, 1.724] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.383s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 535.33us | 1.75ms | 0.324 | [0.285, 0.368] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | total | 437.63ms | 419.31ms | 1.059 | [0.999, 1.123] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 378.29ms | 359.48ms | 1.069 | [1.005, 1.138] | faster |
| quad/sg/cc-uq/b0/d2/L20 | generation | 57.46ms | 59.75ms | 0.991 | [0.858, 1.146] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.83ms | 71.85ms | 1.003 | [0.987, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.76ms | 70.76ms | 1.003 | [0.987, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.04ms | 1.05ms | 0.996 | [0.960, 1.035] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.00ms | 319.46ms | 0.997 | [0.993, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.57ms | 317.83ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 364.50us | 1.58ms | 0.237 | [0.217, 0.258] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | total | 686.78ms | 684.80ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 686.17ms | 683.04ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 532.33us | 1.71ms | 0.320 | [0.292, 0.350] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.303s | 1.305s | 0.998 | [0.992, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.303s | 1.303s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 206.24us | 2.27ms | 0.074 | [0.049, 0.112] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.92ms | 83.55ms | 1.003 | [0.992, 1.014] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.94ms | 80.50ms | 1.004 | [0.994, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 616.62us | 611.46us | 0.817 | [0.417, 1.599] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.83ms | 196.92ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 195.94ms | 195.77ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 479.25us | 785.01us | 0.664 | [0.515, 0.857] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.136s | 1.137s | 0.996 | [0.989, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.133s | 1.135s | 0.996 | [0.989, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.16ms | 1.05ms | 1.397 | [0.653, 2.991] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.375s | 5.373s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.372s | 5.371s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.35ms | 1.12ms | 1.265 | [0.953, 1.680] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.164s | 1.164s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.146s | 1.150s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.13ms | 6.03ms | 1.502 | [1.287, 1.754] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.137s | 1.136s | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.105s | 1.108s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 17.15ms | 13.71ms | 1.247 | [1.210, 1.285] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.11ms | 239.83ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.11ms | 238.84ms | 1.003 | [0.998, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 549.79us | 887.33us | 0.630 | [0.586, 0.677] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.435s | 1.434s | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.432s | 1.432s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.37ms | 1.17ms | 1.328 | [1.026, 1.718] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.828s | 6.824s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.825s | 6.822s | 1.001 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.36ms | 1.16ms | 1.164 | [0.761, 1.778] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.13ms | 84.24ms | 0.990 | [0.930, 1.052] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.74ms | 83.84ms | 0.990 | [0.930, 1.053] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 326.44us | 334.40us | 0.961 | [0.861, 1.072] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.61ms | 166.96ms | 1.001 | [0.981, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.47ms | 166.82ms | 1.001 | [0.981, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 90.16us | 85.91us | 0.992 | [0.887, 1.109] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.121s | 1.122s | 0.998 | [0.992, 1.003] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.121s | 1.122s | 0.997 | [0.992, 1.003] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 142.75us | 133.81us | 1.076 | [0.858, 1.349] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 983.26ms | 986.38ms | 0.997 | [0.985, 1.010] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 983.10ms | 986.23ms | 0.997 | [0.985, 1.010] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 124.60us | 121.59us | 1.006 | [0.945, 1.070] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.629s | 1.632s | 0.997 | [0.989, 1.005] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.629s | 1.632s | 0.997 | [0.989, 1.005] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 81.99us | 83.25us | 1.001 | [0.853, 1.174] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.06ms | 22.09ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.97ms | 21.99ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 56.57us | 55.31us | 1.077 | [0.752, 1.541] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.89ms | 108.06ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.78ms | 107.95ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 68.65us | 69.21us | 0.984 | [0.764, 1.266] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.44ms | 7.44ms | 0.991 | [0.953, 1.032] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.34ms | 7.35ms | 0.990 | [0.950, 1.030] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 63.00us | 49.10us | 1.257 | [1.080, 1.462] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.85ms | 51.56ms | 1.043 | [0.943, 1.153] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.59ms | 51.25ms | 1.043 | [0.943, 1.154] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 163.71us | 162.17us | 1.025 | [0.979, 1.074] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.71ms | 42.66ms | 0.991 | [0.961, 1.022] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.52ms | 42.48ms | 0.991 | [0.960, 1.023] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 87.37us | 84.86us | 1.050 | [0.954, 1.155] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.44ms | 176.50ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.26ms | 176.31ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 122.08us | 121.87us | 1.021 | [0.948, 1.099] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 150.37ms | 150.35ms | 0.999 | [0.980, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 150.19ms | 150.21ms | 0.999 | [0.980, 1.020] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 108.53us | 108.74us | 1.000 | [0.994, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 394.11ms | 394.91ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 394.02ms | 394.81ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 65.58us | 67.61us | 0.976 | [0.941, 1.012] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.67ms | 6.61ms | 1.008 | [0.996, 1.021] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.57ms | 6.52ms | 1.009 | [0.996, 1.021] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 51.54us | 49.03us | 1.014 | [0.962, 1.069] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 106.02ms | 106.43ms | 0.998 | [0.961, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 99.17ms | 99.87ms | 0.996 | [0.956, 1.038] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.30ms | 2.26ms | 1.029 | [0.944, 1.121] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 367.23ms | 367.82ms | 1.002 | [0.977, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 366.53ms | 367.13ms | 1.002 | [0.976, 1.029] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 251.85us | 252.82us | 1.010 | [0.889, 1.148] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.192s | 1.193s | 1.001 | [0.978, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.191s | 1.191s | 1.002 | [0.980, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 251.50us | 2.08ms | 0.107 | [0.071, 0.163] | SLOWER |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.805s | 1.804s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.805s | 1.802s | 1.000 | [0.980, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 418.77us | 1.68ms | 0.248 | [0.230, 0.268] | SLOWER |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.38ms | 152.23ms | 0.998 | [0.988, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.29ms | 147.99ms | 0.998 | [0.988, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.19ms | 1.25ms | 0.947 | [0.862, 1.039] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.27ms | 121.65ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.45ms | 120.95ms | 1.001 | [0.993, 1.010] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 231.59us | 211.62us | 1.138 | [1.038, 1.249] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 236.57ms | 238.98ms | 0.987 | [0.974, 1.001] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.16ms | 235.86ms | 0.997 | [0.983, 1.012] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 222.86us | 2.24ms | 0.089 | [0.060, 0.132] | SLOWER |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.98ms | 270.53ms | 1.001 | [0.992, 1.010] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.48ms | 268.08ms | 1.007 | [0.998, 1.016] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 391.25us | 1.64ms | 0.211 | [0.141, 0.316] | SLOWER |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.41ms | 654.24ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.11ms | 650.76ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.73ms | 1.38ms | 1.985 | [1.956, 2.015] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.57ms | 322.31ms | 0.997 | [0.981, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.44ms | 313.25ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.55ms | 3.41ms | 2.215 | [2.183, 2.248] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 101.65ms | 20.00ms | 2.262 | [0.388, 13.187] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.02ms | 1.089 | [0.880, 1.346] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 84.38ms | 1.29ms | 11.202 | [0.187, 672.804] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 14.39ms | 90.87ms | 0.500 | [0.080, 3.120] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.21ms | 1.055 | [0.278, 4.008] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 13.03ms | 83.47ms | 1.000 | [0.054, 18.378] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.533s | 1.000 | [0.992, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.533s | 1.531s | 1.001 | [0.994, 1.009] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 198.91us | 2.28ms | 0.124 | [0.051, 0.301] | SLOWER |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.81ms | 570.47ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.59ms | 568.00ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 165.10us | 2.19ms | 0.062 | [0.041, 0.093] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.035s | 1.000 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.035s | 1.033s | 1.002 | [0.988, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 437.55us | 2.25ms | 0.174 | [0.130, 0.233] | SLOWER |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.86ms | 520.38ms | 0.998 | [0.974, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.31ms | 518.07ms | 1.002 | [0.981, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 346.97us | 2.11ms | 0.152 | [0.068, 0.340] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.563s | 1.564s | 1.001 | [0.994, 1.007] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.562s | 1.563s | 1.001 | [0.994, 1.007] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 739.54us | 515.29us | 1.428 | [1.374, 1.483] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.08ms | 550.92ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.22ms | 550.04ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 670.12us | 486.44us | 1.392 | [1.340, 1.446] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 84.79us | 83.88us | 1.052 | [0.901, 1.230] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.78ms | 502.92ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.67ms | 502.81ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 74.31us | 76.34us | 0.951 | [0.817, 1.108] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 820.03ms | 819.44ms | 1.003 | [0.976, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.91ms | 819.34ms | 1.003 | [0.976, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 95.75us | 80.53us | 1.224 | [1.061, 1.412] | faster |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.46ms | 345.21ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.37ms | 345.10ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 64.32us | 62.51us | 0.991 | [0.891, 1.102] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.844s | 1.845s | 0.998 | [0.995, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.843s | 1.844s | 0.998 | [0.995, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 733.96us | 502.23us | 1.456 | [1.398, 1.515] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.59ms | 331.84ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.52ms | 331.77ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 50.42us | 43.86us | 1.153 | [0.952, 1.396] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 90.51us | 85.28us | 1.099 | [0.971, 1.246] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.153s | 1.151s | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.150s | 1.001 | [0.980, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.51ms | 1.13ms | 1.324 | [1.289, 1.361] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.97ms | 350.06ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.33ms | 348.57ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 832.57us | 707.70us | 1.170 | [1.102, 1.242] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 494.89ms | 495.31ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.50ms | 491.53ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.13ms | 1.63ms | 1.904 | [1.864, 1.946] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 314.78ms | 315.27ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.30ms | 311.33ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.11ms | 1.67ms | 1.859 | [1.845, 1.874] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 252.43ms | 252.52ms | 0.995 | [0.816, 1.214] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 252.20ms | 250.32ms | 1.005 | [0.828, 1.219] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 188.71us | 2.20ms | 0.078 | [0.052, 0.117] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 97.98ms | 98.41ms | 0.990 | [0.975, 1.006] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 97.73ms | 96.04ms | 1.018 | [1.013, 1.023] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 169.29us | 2.19ms | 0.065 | [0.037, 0.113] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.061s | 1.062s | 0.999 | [0.885, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.061s | 1.059s | 1.002 | [0.887, 1.132] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 192.97us | 4.04ms | 0.055 | [0.037, 0.080] | SLOWER |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.30ms | 207.68ms | 0.997 | [0.987, 1.008] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.08ms | 205.43ms | 1.009 | [1.002, 1.016] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 168.18us | 2.11ms | 0.069 | [0.023, 0.206] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 620.76ms | 621.54ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.21ms | 617.76ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 193.53us | 2.27ms | 0.071 | [0.034, 0.146] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.10ms | 72.12ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.98ms | 71.99ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 67.75us | 70.40us | 0.929 | [0.798, 1.080] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.01ms | 177.25ms | 0.999 | [0.911, 1.095] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 176.89ms | 177.09ms | 0.999 | [0.911, 1.095] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 63.49us | 60.55us | 1.007 | [0.867, 1.171] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.62ms | 140.86ms | 0.999 | [0.971, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.60ms | 131.67ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 111.33us | 118.17us | 0.932 | [0.830, 1.047] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.910s, B = 35.885s, saved = 25.04ms (1.001x)
Sum of medians (total, common cases, group expensive/): A = 15.677s, B = 15.682s, saved = -4532673.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.010s, B = 1.012s, saved = -1267193.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 91.9 MiB | 106.7 MiB | 1.161 | 17.8% / 11.3% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.0 MiB | 0.999 | 0.9% / 2.1% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 12.9 MiB | 0.986 | 2.0% / 3.9% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.1 MiB | 1.003 | 4.0% / 2.3% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.2 MiB | 13.4 MiB | 0.947 | 1.2% / 1.6% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 17.3 MiB | 16.0 MiB | 0.924 | 2.7% / 4.0% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 18.3 MiB | 16.8 MiB | 0.920 | 2.1% / 3.0% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.006 | 1.4% / 2.1% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 178.2 MiB | 174.0 MiB | 0.977 | 15.4% / 10.1% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.0 MiB | 15.0 MiB | 1.001 | 7.0% / 4.7% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.003 | 2.7% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 0.997 | 1.7% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 1.004 | 2.3% / 2.0% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.6 MiB | 1.010 | 2.0% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.4 MiB | 19.4 MiB | 1.001 | 3.6% / 2.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.2 MiB | 28.8 MiB | 0.988 | 3.6% / 5.5% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.5 MiB | 27.4 MiB | 0.996 | 5.3% / 5.5% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 52.0 MiB | 49.2 MiB | 0.947 | 0.3% / 0.6% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 84.7 MiB | 80.3 MiB | 0.948 | 0.2% / 0.2% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 19.3 MiB | 20.0 MiB | 1.033 | 2.6% / 1.2% | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.4 MiB | 28.8 MiB | 0.980 | 4.8% / 7.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.6 MiB | 29.2 MiB | 1.020 | 9.4% / 1.5% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.8 MiB | 14.7 MiB | 0.992 | 1.4% / 4.4% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.6 MiB | 12.8 MiB | 1.012 | 1.0% / 1.4% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 1.000 | 2.6% / 2.2% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.5 MiB | 0.996 | 2.4% / 1.2% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 1.004 | 1.2% / 1.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.6 MiB | 12.5 MiB | 0.992 | 1.5% / 2.0% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.6 MiB | 12.6 MiB | 1.007 | 2.1% / 1.1% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.001 | 1.9% / 2.4% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.7 MiB | 15.9 MiB | 1.010 | 2.6% / 4.5% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.1 MiB | 1.007 | 1.7% / 0.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 1.000 | 1.1% / 0.9% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.7 MiB | 12.8 MiB | 1.006 | 2.0% / 0.6% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.7 MiB | 1.011 | 1.7% / 0.5% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.002 | 2.2% / 3.9% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 22.6 MiB | 21.0 MiB | 0.929 | 15.1% / 12.3% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.3 MiB | 0.991 | 3.4% / 3.3% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.2 MiB | 1.006 | 2.0% / 1.0% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 13.1 MiB | 1.002 | 1.9% / 1.7% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.6 MiB | 19.0 MiB | 1.018 | 4.9% / 5.5% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.5 MiB | 0.999 | 1.7% / 1.1% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.2 MiB | 12.5 MiB | 0.945 | 2.2% / 3.1% | MEM- |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.0 MiB | 16.1 MiB | 1.006 | 1.7% / 2.1% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.2 MiB | 13.5 MiB | 1.022 | 3.0% / 2.6% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.6 MiB | 14.6 MiB | 0.999 | 2.5% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.1 MiB | 13.1 MiB | 0.996 | 2.9% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.9 MiB | 13.0 MiB | 1.007 | 1.7% / 2.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.1 MiB | 13.3 MiB | 1.012 | 2.0% / 1.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.5 MiB | 13.4 MiB | 0.997 | 1.3% / 0.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.3 MiB | 0.999 | 3.9% / 1.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.4 MiB | 0.997 | 1.2% / 1.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.8 MiB | 12.9 MiB | 1.009 | 2.2% / 1.7% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.0 MiB | 13.0 MiB | 1.004 | 2.0% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.5 MiB | 12.5 MiB | 1.000 | 0.7% / 2.1% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.7 MiB | 1.004 | 1.1% / 0.9% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.6 MiB | 1.006 | 1.2% / 1.0% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.7 MiB | 12.6 MiB | 0.991 | 1.6% / 2.5% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.8 MiB | 13.0 MiB | 1.017 | 1.4% / 2.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.5 MiB | 12.7 MiB | 1.011 | 2.1% / 2.8% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.6 MiB | 12.5 MiB | 0.993 | 2.0% / 1.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 13.7 MiB | 0.979 | 2.4% / 0.4% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.2 MiB | 15.7 MiB | 0.967 | 0.8% / 1.3% | MEM- |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.3 MiB | 13.9 MiB | 1.043 | 1.7% / 4.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.5 MiB | 13.8 MiB | 1.019 | 1.0% / 1.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 13.3 MiB | 1.006 | 4.5% / 2.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.2 MiB | 0.994 | 1.7% / 3.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.1 MiB | 13.1 MiB | 0.996 | 2.4% / 1.8% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.3 MiB | 14.3 MiB | 1.000 | 2.7% / 5.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.1 MiB | 21.2 MiB | 1.007 | 1.8% / 5.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 13.9 MiB | 0.996 | 4.0% / 2.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.8 MiB | 14.0 MiB | 1.018 | 5.8% / 2.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.7 MiB | 59.8 MiB | 1.001 | 0.7% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 0.998; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 91.9 MiB -> 106.7 MiB (1.161x); 1 MEM+, 7 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 225, 225, 225, 225, 225 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1126s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

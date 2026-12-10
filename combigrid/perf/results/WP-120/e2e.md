A/B `e2e`: A=`WP-120-before` B=`WP-120-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.59ms | 256.66ms | 1.002 | [0.898, 1.118] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.28ms | 239.77ms | 1.007 | [0.902, 1.126] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.93ms | 17.22ms | 0.932 | [0.837, 1.037] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 247.48ms | 246.88ms | 0.998 | [0.976, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.64ms | 246.45ms | 0.991 | [0.970, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.72ms | 369.53us | 5.490 | [3.331, 9.047] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.39ms | 492.05ms | 1.000 | [0.989, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.77ms | 491.47ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.50ms | 511.17us | 3.292 | [2.276, 4.762] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 898.49ms | 900.10ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 896.49ms | 899.87ms | 0.997 | [0.991, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.07ms | 190.60us | 12.106 | [8.246, 17.772] | faster |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.61ms | 240.95ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.55ms | 238.44ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.47ms | 2.13ms | 0.665 | [0.549, 0.804] | SLOWER |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.98ms | 487.70ms | 1.009 | [0.996, 1.022] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.29ms | 481.32ms | 1.000 | [0.986, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.34ms | 5.15ms | 1.489 | [0.893, 2.483] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.02ms | 209.50ms | 1.018 | [1.005, 1.031] | faster |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.98ms | 201.98ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 8.29ms | 5.92ms | 1.400 | [1.036, 1.892] | faster |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.386s | 2.387s | 1.007 | [0.984, 1.032] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.386s | 1.007 | [0.983, 1.031] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.79ms | 565.50us | 3.528 | [2.192, 5.677] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.29ms | 429.80ms | 1.031 | [1.002, 1.060] | faster |
| quad/sg/cc-uq/b0/d2/L20 | operator | 383.82ms | 378.57ms | 1.039 | [1.004, 1.075] | faster |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.96ms | 51.41ms | 1.041 | [0.900, 1.202] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.02ms | 72.35ms | 0.999 | [0.980, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.99ms | 71.23ms | 1.000 | [0.981, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.02ms | 1.06ms | 0.963 | [0.899, 1.030] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.25ms | 318.61ms | 1.005 | [0.995, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.04ms | 318.21ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.86ms | 358.70us | 6.268 | [4.123, 9.529] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 686.67ms | 685.13ms | 0.999 | [0.987, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.96ms | 684.53ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.61ms | 520.87us | 3.582 | [2.429, 5.284] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.304s | 1.305s | 0.998 | [0.992, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.300s | 1.305s | 0.996 | [0.990, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 3.54ms | 205.54us | 14.910 | [10.843, 20.502] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | total | 86.19ms | 83.86ms | 1.027 | [1.022, 1.032] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 83.00ms | 80.78ms | 1.028 | [1.022, 1.033] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 628.01us | 645.26us | 0.727 | [0.372, 1.418] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.76ms | 196.88ms | 1.040 | [1.035, 1.046] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.72ms | 196.06ms | 1.040 | [1.036, 1.044] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 622.35us | 488.26us | 1.261 | [0.977, 1.627] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.135s | 1.040 | [1.036, 1.043] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.179s | 1.133s | 1.040 | [1.037, 1.044] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 618.16us | 1.32ms | 0.451 | [0.226, 0.897] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.535s | 5.374s | 1.030 | [1.026, 1.034] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.534s | 5.372s | 1.030 | [1.026, 1.034] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 414.09us | 1.39ms | 0.295 | [0.222, 0.392] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.192s | 1.164s | 1.024 | [1.020, 1.027] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.177s | 1.145s | 1.027 | [1.023, 1.030] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.43ms | 9.36ms | 0.692 | [0.593, 0.808] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.153s | 1.139s | 1.012 | [1.008, 1.016] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.124s | 1.106s | 1.016 | [1.012, 1.020] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.91ms | 17.47ms | 0.793 | [0.769, 0.817] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.60ms | 239.74ms | 1.029 | [1.025, 1.033] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.48ms | 238.75ms | 1.028 | [1.025, 1.032] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 728.16us | 545.53us | 1.328 | [1.235, 1.427] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.482s | 1.437s | 1.031 | [1.027, 1.035] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.481s | 1.435s | 1.032 | [1.028, 1.036] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 365.13us | 1.11ms | 0.396 | [0.225, 0.698] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.982s | 6.826s | 1.023 | [1.017, 1.029] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.981s | 6.823s | 1.024 | [1.019, 1.028] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 400.61us | 2.13ms | 0.252 | [0.142, 0.447] | SLOWER |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.87ms | 84.02ms | 0.995 | [0.977, 1.014] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.42ms | 83.63ms | 0.995 | [0.977, 1.014] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 347.18us | 330.07us | 1.029 | [0.889, 1.192] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.36ms | 167.16ms | 1.000 | [0.980, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.24ms | 167.00ms | 1.000 | [0.980, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 76.76us | 93.03us | 0.820 | [0.762, 0.883] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.119s | 1.121s | 0.998 | [0.993, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.119s | 1.121s | 0.998 | [0.993, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 151.76us | 151.34us | 1.019 | [0.812, 1.278] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 988.84ms | 988.17ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 988.66ms | 988.01ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 138.15us | 127.95us | 1.083 | [0.962, 1.220] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.629s | 1.628s | 0.999 | [0.989, 1.009] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.629s | 1.628s | 0.999 | [0.989, 1.009] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 84.23us | 98.27us | 0.892 | [0.821, 0.970] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.07ms | 22.10ms | 0.997 | [0.989, 1.006] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.98ms | 22.00ms | 0.997 | [0.989, 1.006] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 51.96us | 56.78us | 0.887 | [0.620, 1.270] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.18ms | 107.98ms | 1.006 | [0.960, 1.054] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.07ms | 107.86ms | 1.006 | [0.960, 1.054] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 68.16us | 71.94us | 0.971 | [0.754, 1.250] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.52ms | 7.42ms | 1.011 | [0.958, 1.068] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.43ms | 7.33ms | 1.013 | [0.958, 1.071] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 51.33us | 62.37us | 0.829 | [0.712, 0.964] | SLOWER |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.82ms | 51.58ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.52ms | 51.29ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 159.66us | 164.47us | 0.972 | [0.947, 0.999] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.22ms | 42.64ms | 1.016 | [1.001, 1.030] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.05ms | 42.49ms | 1.016 | [1.002, 1.030] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 83.74us | 88.63us | 0.925 | [0.838, 1.020] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.00ms | 177.06ms | 0.990 | [0.960, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.81ms | 176.85ms | 0.990 | [0.960, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 123.90us | 122.64us | 0.982 | [0.915, 1.053] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 152.19ms | 150.67ms | 1.005 | [0.995, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 152.04ms | 150.53ms | 1.005 | [0.995, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 111.74us | 108.95us | 1.033 | [0.991, 1.078] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 395.77ms | 393.75ms | 1.005 | [1.001, 1.009] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 395.67ms | 393.64ms | 1.005 | [1.001, 1.009] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 66.77us | 70.96us | 0.948 | [0.843, 1.065] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.61ms | 6.76ms | 0.977 | [0.947, 1.008] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.52ms | 6.67ms | 0.977 | [0.947, 1.009] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 49.03us | 52.03us | 0.935 | [0.913, 0.958] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 108.05ms | 106.51ms | 1.002 | [0.965, 1.041] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 101.45ms | 100.00ms | 1.002 | [0.961, 1.044] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.25ms | 2.35ms | 0.995 | [0.888, 1.115] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 369.23ms | 367.13ms | 1.004 | [0.979, 1.030] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 368.55ms | 366.42ms | 1.004 | [0.978, 1.031] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 236.69us | 257.15us | 0.910 | [0.801, 1.035] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.192s | 1.195s | 0.996 | [0.973, 1.019] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.190s | 1.195s | 0.994 | [0.972, 1.016] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.23ms | 258.55us | 9.637 | [6.369, 14.583] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.805s | 1.000 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.801s | 1.804s | 0.999 | [0.979, 1.019] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.65ms | 446.28us | 4.206 | [2.755, 6.421] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.54ms | 153.41ms | 0.979 | [0.912, 1.051] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.27ms | 149.23ms | 0.978 | [0.909, 1.052] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.21ms | 1.19ms | 1.022 | [0.912, 1.146] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.92ms | 121.93ms | 1.009 | [0.982, 1.038] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 122.23ms | 121.16ms | 1.010 | [0.982, 1.039] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 207.29us | 241.02us | 0.859 | [0.813, 0.908] | SLOWER |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 239.45ms | 237.69ms | 1.008 | [1.002, 1.013] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 237.12ms | 237.28ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.16ms | 228.52us | 8.962 | [7.604, 10.563] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.72ms | 270.91ms | 1.006 | [1.001, 1.012] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 271.03ms | 270.41ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.49ms | 405.92us | 3.783 | [3.692, 3.876] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 663.93ms | 664.37ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 660.71ms | 661.08ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.69ms | 2.72ms | 0.990 | [0.979, 1.002] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.59ms | 322.81ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.69ms | 314.67ms | 1.002 | [0.979, 1.026] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.25ms | 7.63ms | 0.952 | [0.941, 0.964] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.75ms | 102.11ms | 0.194 | [0.186, 0.203] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.11ms | 17.16ms | 0.998 | [0.949, 1.050] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.46ms | 83.73ms | 0.030 | [0.028, 0.031] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.17ms | 17.38ms | 0.092 | [0.032, 0.265] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.807 | [0.456, 1.430] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 821.96us | 16.00ms | 0.038 | [0.013, 0.113] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.533s | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.531s | 1.533s | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 2.38ms | 188.99us | 14.883 | [10.324, 21.457] | faster |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 570.63ms | 569.80ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 568.46ms | 569.57ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 2.16ms | 170.06us | 14.504 | [9.898, 21.253] | faster |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.036s | 0.999 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.035s | 0.997 | [0.983, 1.011] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.37ms | 453.76us | 5.918 | [3.885, 9.014] | faster |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.34ms | 520.03ms | 1.002 | [0.977, 1.027] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 517.75ms | 519.45ms | 0.997 | [0.977, 1.018] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 2.14ms | 319.87us | 7.291 | [3.269, 16.266] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.562s | 1.563s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.19ms | 746.53us | 1.583 | [1.517, 1.652] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.62ms | 550.94ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.21ms | 550.06ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.21ms | 685.91us | 1.774 | [1.713, 1.837] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.030s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.029s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 109.79us | 97.71us | 1.163 | [0.951, 1.424] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.97ms | 503.11ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.85ms | 503.01ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 86.81us | 78.22us | 1.114 | [0.985, 1.261] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.90ms | 819.67ms | 1.001 | [0.974, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.78ms | 819.54ms | 1.001 | [0.974, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 92.12us | 95.40us | 0.946 | [0.847, 1.056] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.37ms | 345.59ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.28ms | 345.49ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 64.88us | 68.51us | 0.950 | [0.885, 1.019] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.847s | 1.847s | 1.002 | [0.998, 1.006] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.846s | 1.846s | 1.001 | [0.997, 1.006] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.20ms | 741.71us | 1.617 | [1.570, 1.666] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.91ms | 331.74ms | 1.006 | [0.989, 1.025] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.84ms | 331.67ms | 1.006 | [0.989, 1.025] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 56.92us | 54.41us | 1.074 | [0.887, 1.301] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.103s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 90.37us | 92.96us | 0.993 | [0.907, 1.087] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.153s | 1.152s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.150s | 1.150s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.73ms | 1.53ms | 1.126 | [1.096, 1.157] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.00ms | 350.04ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.57ms | 348.35ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 592.53us | 865.05us | 0.686 | [0.646, 0.728] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.41ms | 498.06ms | 1.003 | [0.939, 1.071] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.75ms | 492.13ms | 1.004 | [0.939, 1.073] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.47ms | 3.15ms | 0.980 | [0.701, 1.371] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.65ms | 314.97ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.55ms | 311.47ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.78ms | 3.11ms | 1.217 | [1.208, 1.226] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 252.40ms | 252.92ms | 0.997 | [0.817, 1.217] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 250.25ms | 252.71ms | 0.990 | [0.816, 1.201] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.17ms | 180.96us | 11.553 | [8.648, 15.433] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.22ms | 98.00ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.17ms | 97.75ms | 0.985 | [0.979, 0.990] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 1.92ms | 179.49us | 11.090 | [10.194, 12.066] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.060s | 1.061s | 1.001 | [0.886, 1.130] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.058s | 1.060s | 0.999 | [0.884, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.17ms | 193.32us | 11.646 | [7.908, 17.149] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 211.08ms | 207.77ms | 1.020 | [0.987, 1.055] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 206.49ms | 207.54ms | 1.008 | [0.974, 1.043] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.14ms | 181.94us | 14.109 | [4.718, 42.190] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 623.89ms | 620.92ms | 1.008 | [0.995, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 618.05ms | 619.37ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 3.71ms | 204.42us | 16.176 | [10.260, 25.503] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.27ms | 72.06ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.15ms | 71.94ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 73.26us | 71.52us | 0.986 | [0.884, 1.099] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.29ms | 177.61ms | 0.987 | [0.901, 1.083] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.12ms | 177.45ms | 0.987 | [0.901, 1.083] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 61.95us | 64.81us | 0.967 | [0.832, 1.124] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.79ms | 141.70ms | 0.996 | [0.967, 1.024] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.78ms | 132.79ms | 0.996 | [0.973, 1.019] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 112.44us | 108.67us | 1.043 | [0.982, 1.107] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 36.328s, B = 35.941s, saved = 386.91ms (1.011x)
Sum of medians (total, common cases, group expensive/): A = 15.689s, B = 15.688s, saved = 668.83us (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.014s, B = 1.012s, saved = 1.96ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `interp/dsg/cc/b0/d3/L9/p64`: A 4.52e-16 -> B 6.78e-16 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 90.8 MiB | 106.9 MiB | 1.177 | 22.7% / 19.5% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.2 MiB | 1.008 | 1.1% / 2.2% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.2 MiB | 1.009 | 2.5% / 2.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.1 MiB | 0.999 | 1.9% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.6 MiB | 14.1 MiB | 1.041 | 2.8% / 2.9% | MEM+ |
| quad/sg/equi-exp/b1/d15/L6 | 18.9 MiB | 17.2 MiB | 0.912 | 1.0% / 2.3% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 20.9 MiB | 18.3 MiB | 0.877 | 0.6% / 1.1% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 13.2 MiB | 13.1 MiB | 0.997 | 2.4% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 170.0 MiB | 184.0 MiB | 1.082 | 10.2% / 14.8% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.1 MiB | 15.4 MiB | 1.021 | 5.9% / 2.7% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.2 MiB | 0.996 | 2.6% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.1 MiB | 0.993 | 1.8% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 13.1 MiB | 0.978 | 2.2% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.6 MiB | 45.2 MiB | 0.992 | 2.2% / 3.5% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 19.6 MiB | 1.047 | 2.2% / 3.8% | MEM+ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.8 MiB | 29.2 MiB | 1.013 | 5.8% / 3.8% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.1 MiB | 27.3 MiB | 0.973 | 4.0% / 5.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 51.9 MiB | 52.0 MiB | 1.003 | 0.6% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 84.6 MiB | 84.8 MiB | 1.003 | 0.1% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 19.4 MiB | 1.026 | 2.5% / 1.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.0 MiB | 28.9 MiB | 0.997 | 3.1% / 4.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.2 MiB | 28.8 MiB | 1.021 | 5.8% / 3.5% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.7 MiB | 14.8 MiB | 1.005 | 1.6% / 1.4% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.6 MiB | 12.8 MiB | 1.014 | 2.4% / 2.3% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.8 MiB | 1.013 | 1.8% / 1.3% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.6 MiB | 1.010 | 2.1% / 2.0% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 0.999 | 1.1% / 1.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.7 MiB | 12.7 MiB | 1.004 | 1.4% / 2.5% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.6 MiB | 12.5 MiB | 0.993 | 2.0% / 1.7% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.7 MiB | 1.012 | 2.6% / 1.6% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.8 MiB | 15.8 MiB | 0.999 | 5.2% / 4.3% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.0 MiB | 0.997 | 1.4% / 3.2% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.006 | 1.4% / 1.1% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.7 MiB | 12.7 MiB | 0.998 | 1.6% / 2.3% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 0.998 | 2.0% / 2.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.004 | 1.4% / 1.3% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.9 MiB | 22.0 MiB | 1.005 | 7.9% / 10.0% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.3 MiB | 0.985 | 1.6% / 0.9% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.3 MiB | 13.2 MiB | 0.988 | 2.0% / 3.0% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 13.1 MiB | 1.006 | 2.9% / 2.1% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.5 MiB | 19.1 MiB | 1.034 | 3.6% / 6.3% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.5 MiB | 1.003 | 1.7% / 2.8% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.4 MiB | 13.1 MiB | 1.055 | 3.5% / 2.8% | MEM+ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.2 MiB | 16.2 MiB | 0.998 | 4.0% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.4 MiB | 0.982 | 1.6% / 2.8% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.3 MiB | 14.6 MiB | 0.950 | 1.3% / 1.0% | MEM- |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.6 MiB | 13.1 MiB | 0.961 | 1.6% / 2.3% | MEM- |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.9 MiB | 12.9 MiB | 0.998 | 3.0% / 0.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.2 MiB | 1.003 | 2.6% / 2.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.4 MiB | 13.5 MiB | 1.003 | 1.8% / 2.9% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.4 MiB | 1.019 | 3.5% / 3.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.6 MiB | 1.006 | 1.8% / 0.7% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.7 MiB | 12.8 MiB | 1.004 | 1.6% / 3.5% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.0 MiB | 12.9 MiB | 0.996 | 1.3% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.5 MiB | 12.6 MiB | 1.008 | 2.6% / 1.4% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.7 MiB | 1.001 | 3.1% / 1.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.6 MiB | 1.002 | 1.5% / 2.2% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.5 MiB | 12.8 MiB | 1.028 | 0.9% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.8 MiB | 12.9 MiB | 1.008 | 1.5% / 1.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.7 MiB | 12.7 MiB | 1.004 | 1.5% / 0.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.6 MiB | 12.6 MiB | 1.000 | 3.4% / 1.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 14.0 MiB | 1.002 | 1.3% / 3.0% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.3 MiB | 1.008 | 0.8% / 0.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.4 MiB | 13.3 MiB | 0.991 | 1.7% / 1.0% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.5 MiB | 0.974 | 1.4% / 1.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 13.0 MiB | 0.986 | 1.9% / 2.0% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.4 MiB | 1.013 | 3.7% / 2.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 12.9 MiB | 0.980 | 1.7% / 2.7% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.4 MiB | 14.0 MiB | 0.972 | 5.0% / 3.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.1 MiB | 21.2 MiB | 1.003 | 1.4% / 5.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.7 MiB | 13.9 MiB | 1.013 | 2.2% / 4.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.8 MiB | 13.8 MiB | 1.001 | 2.8% / 2.8% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.9 MiB | 59.9 MiB | 1.001 | 1.3% / 0.7% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 90.8 MiB -> 106.9 MiB (1.177x); 3 MEM+, 4 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 227, 226, 226, 227, 226 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1133s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

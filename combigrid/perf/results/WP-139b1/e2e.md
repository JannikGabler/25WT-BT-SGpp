A/B `e2e`: A=`WP-139b1-before` B=`WP-139b1-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.12ms | 265.40ms | 0.956 | [0.857, 1.067] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 237.21ms | 243.86ms | 0.964 | [0.863, 1.077] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.98ms | 17.01ms | 0.964 | [0.857, 1.085] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.70ms | 245.47ms | 0.999 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.32ms | 245.07ms | 0.999 | [0.987, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 329.51us | 336.49us | 1.116 | [0.735, 1.694] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.68ms | 492.56ms | 1.003 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 493.11ms | 492.11ms | 1.003 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 344.60us | 350.04us | 1.048 | [0.851, 1.291] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 904.31ms | 910.25ms | 0.994 | [0.988, 1.000] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 904.10ms | 910.04ms | 0.994 | [0.987, 1.000] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 179.28us | 174.95us | 1.002 | [0.842, 1.194] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 244.00ms | 244.27ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 241.92ms | 242.20ms | 0.999 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.72ms | 1.219 | [0.699, 2.126] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 492.81ms | 492.73ms | 1.001 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 487.92ms | 487.64ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.65ms | 3.64ms | 0.980 | [0.875, 1.098] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.37ms | 209.63ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.32ms | 203.55ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.51ms | 4.52ms | 0.997 | [0.738, 1.347] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.388s | 2.386s | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.388s | 2.386s | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 376.65us | 376.86us | 1.000 | [0.900, 1.111] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 441.96ms | 443.28ms | 1.015 | [0.876, 1.176] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 380.10ms | 383.32ms | 1.004 | [0.842, 1.197] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 59.25ms | 51.40ms | 1.056 | [0.899, 1.240] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.42ms | 71.26ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.35ms | 70.20ms | 1.002 | [0.989, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.06ms | 1.06ms | 1.007 | [0.976, 1.039] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 313.99ms | 314.54ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 313.56ms | 314.10ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 395.72us | 389.78us | 0.974 | [0.900, 1.053] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 695.68ms | 690.85ms | 1.007 | [1.001, 1.013] | faster |
| quad/sg/cc-uq/b0/d7/L7 | operator | 695.16ms | 690.38ms | 1.007 | [1.001, 1.013] | faster |
| quad/sg/cc-uq/b0/d7/L7 | generation | 370.30us | 369.39us | 1.029 | [0.909, 1.164] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.308s | 1.307s | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.308s | 1.307s | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 188.71us | 188.92us | 0.952 | [0.717, 1.265] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 82.99ms | 83.42ms | 0.993 | [0.986, 1.000] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 79.80ms | 80.44ms | 0.992 | [0.988, 0.996] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 640.79us | 589.39us | 1.209 | [0.707, 2.065] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.57ms | 185.62ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.76ms | 184.85ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 432.73us | 432.73us | 0.991 | [0.768, 1.279] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.081s | 1.082s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.080s | 1.081s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.21ms | 1.25ms | 0.988 | [0.890, 1.098] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.197s | 5.199s | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.196s | 5.197s | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.14ms | 1.27ms | 0.947 | [0.713, 1.257] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.128s | 1.130s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.110s | 1.111s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 11.01ms | 11.13ms | 0.992 | [0.850, 1.158] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.084s | 1.082s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.051s | 1.049s | 1.002 | [0.999, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 19.91ms | 20.35ms | 0.988 | [0.948, 1.029] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 227.28ms | 224.92ms | 1.010 | [1.006, 1.013] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 226.56ms | 224.05ms | 1.010 | [1.006, 1.014] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 514.94us | 521.64us | 0.996 | [0.927, 1.071] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.389s | 1.386s | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.387s | 1.384s | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.19ms | 1.19ms | 0.977 | [0.853, 1.118] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.686s | 6.681s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.684s | 6.680s | 1.001 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.32ms | 1.53ms | 0.948 | [0.620, 1.448] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.10ms | 83.38ms | 1.008 | [0.975, 1.042] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 82.73ms | 83.08ms | 1.008 | [0.975, 1.041] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 274.89us | 268.96us | 1.083 | [0.950, 1.233] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.25ms | 166.85ms | 1.003 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.07ms | 166.65ms | 1.003 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 143.94us | 148.13us | 0.999 | [0.928, 1.076] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.101s | 1.102s | 1.022 | [0.975, 1.070] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.101s | 1.102s | 1.022 | [0.975, 1.070] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 170.97us | 183.26us | 0.947 | [0.755, 1.188] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 970.07ms | 971.10ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 969.88ms | 970.92ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 140.52us | 149.60us | 0.966 | [0.905, 1.030] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.609s | 1.612s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.609s | 1.612s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 79.13us | 108.53us | 0.720 | [0.602, 0.861] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 12.59ms | 12.41ms | 0.888 | [0.612, 1.289] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 12.48ms | 12.28ms | 0.888 | [0.610, 1.293] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 79.20us | 87.44us | 0.906 | [0.633, 1.297] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.31ms | 104.16ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 104.17ms | 104.02ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 71.03us | 81.16us | 0.837 | [0.651, 1.078] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 5.45ms | 5.44ms | 0.990 | [0.943, 1.039] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 5.34ms | 5.33ms | 0.993 | [0.945, 1.042] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 62.44us | 73.05us | 0.877 | [0.754, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.24ms | 50.43ms | 1.001 | [0.983, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 49.90ms | 50.08ms | 1.001 | [0.983, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 182.56us | 183.61us | 0.986 | [0.915, 1.063] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.27ms | 42.41ms | 0.994 | [0.977, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.07ms | 42.21ms | 0.993 | [0.977, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 139.12us | 123.97us | 1.082 | [1.006, 1.165] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.23ms | 176.41ms | 1.003 | [0.972, 1.035] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.03ms | 176.22ms | 1.003 | [0.972, 1.035] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 134.09us | 133.61us | 1.000 | [0.909, 1.100] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.60ms | 149.46ms | 0.994 | [0.990, 0.998] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.45ms | 149.32ms | 0.994 | [0.990, 0.998] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 112.58us | 112.72us | 0.992 | [0.956, 1.030] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 392.24ms | 395.65ms | 0.991 | [0.988, 0.995] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 392.13ms | 395.55ms | 0.991 | [0.988, 0.995] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 69.56us | 70.96us | 0.947 | [0.887, 1.010] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 2.68ms | 2.75ms | 0.951 | [0.896, 1.010] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 2.58ms | 2.66ms | 0.952 | [0.893, 1.014] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 57.69us | 57.34us | 0.966 | [0.860, 1.084] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 108.24ms | 107.51ms | 0.999 | [0.962, 1.038] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 101.59ms | 100.91ms | 0.999 | [0.959, 1.041] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.29ms | 2.25ms | 0.999 | [0.919, 1.086] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 364.72ms | 362.92ms | 1.004 | [0.974, 1.035] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 364.00ms | 362.23ms | 1.004 | [0.974, 1.035] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 244.30us | 234.53us | 1.016 | [0.894, 1.155] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.194s | 1.194s | 1.001 | [0.978, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.193s | 1.194s | 1.001 | [0.979, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 229.92us | 234.11us | 0.991 | [0.655, 1.499] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.803s | 1.806s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.803s | 1.806s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 337.33us | 341.59us | 0.975 | [0.902, 1.053] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.89ms | 152.50ms | 1.030 | [0.958, 1.107] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.69ms | 148.26ms | 1.031 | [0.957, 1.110] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.19ms | 1.23ms | 0.993 | [0.902, 1.094] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 119.16ms | 120.32ms | 0.989 | [0.944, 1.035] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 118.40ms | 119.59ms | 0.988 | [0.944, 1.035] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 206.94us | 205.33us | 1.002 | [0.952, 1.054] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 235.62ms | 235.46ms | 1.003 | [0.967, 1.040] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.17ms | 235.01ms | 1.003 | [0.967, 1.040] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 219.58us | 216.58us | 1.000 | [0.947, 1.056] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 269.34ms | 269.42ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 268.92ms | 269.01ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 313.52us | 315.75us | 0.985 | [0.944, 1.027] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 659.28ms | 661.20ms | 0.997 | [0.946, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 655.62ms | 657.71ms | 0.997 | [0.945, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.26ms | 1.27ms | 0.984 | [0.934, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 329.65ms | 330.65ms | 0.995 | [0.978, 1.011] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 320.22ms | 320.99ms | 0.995 | [0.971, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.67ms | 3.57ms | 1.058 | [0.986, 1.135] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.06ms | 94.25ms | 0.540 | [0.095, 3.085] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.22ms | 17.43ms | 0.980 | [0.932, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.17ms | 70.05ms | 0.201 | [0.002, 19.429] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.56ms | 2.23ms | 1.391 | [0.067, 28.849] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.22ms | 1.22ms | 1.238 | [0.669, 2.293] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 420.37us | 417.16us | 1.279 | [0.017, 97.855] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.532s | 1.530s | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.532s | 1.530s | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 174.18us | 185.64us | 0.956 | [0.667, 1.369] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 567.80ms | 568.39ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 567.60ms | 568.20ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 153.23us | 153.16us | 0.982 | [0.713, 1.353] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.033s | 1.034s | 0.999 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.034s | 0.999 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 403.82us | 415.00us | 1.063 | [0.757, 1.491] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 517.53ms | 518.55ms | 0.999 | [0.974, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 517.07ms | 518.06ms | 0.999 | [0.978, 1.019] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 329.30us | 337.96us | 0.994 | [0.445, 2.216] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.564s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.563s | 1.563s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 347.74us | 323.01us | 1.187 | [0.922, 1.528] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.88ms | 550.77ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.24ms | 550.13ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 280.55us | 283.20us | 0.991 | [0.919, 1.069] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.001 | [0.988, 1.015] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.002 | [0.988, 1.015] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 93.94us | 119.64us | 0.787 | [0.697, 0.890] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.70ms | 502.87ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.59ms | 502.75ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 73.47us | 78.43us | 0.937 | [0.847, 1.036] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.79ms | 819.75ms | 1.003 | [0.975, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.68ms | 819.64ms | 1.003 | [0.975, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 80.88us | 82.13us | 0.970 | [0.869, 1.083] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.49ms | 345.42ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.37ms | 345.30ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 71.10us | 72.08us | 0.967 | [0.814, 1.148] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.846s | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.845s | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 382.87us | 311.77us | 0.946 | [0.542, 1.652] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.98ms | 331.88ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.90ms | 331.79ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 57.83us | 62.44us | 0.945 | [0.780, 1.144] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 96.17us | 92.54us | 1.035 | [0.900, 1.192] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.158s | 1.156s | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.156s | 1.155s | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.04ms | 1.01ms | 1.024 | [0.994, 1.055] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 348.85ms | 348.76ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 347.18ms | 347.06ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 1.00ms | 1.01ms | 1.014 | [0.955, 1.077] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 497.75ms | 497.90ms | 0.996 | [0.972, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 494.01ms | 493.98ms | 0.996 | [0.972, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.69ms | 1.70ms | 1.002 | [0.973, 1.031] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.88ms | 315.77ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 312.03ms | 311.94ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.69ms | 1.72ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.93ms | 251.91ms | 1.000 | [0.820, 1.220] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 251.72ms | 251.70ms | 1.000 | [0.824, 1.214] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 170.76us | 165.03us | 1.027 | [0.768, 1.371] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.52ms | 96.44ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.33ms | 96.25ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 153.09us | 147.01us | 1.022 | [0.942, 1.109] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.063s | 1.064s | 0.999 | [0.885, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.063s | 1.064s | 0.999 | [0.884, 1.129] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 174.25us | 168.94us | 0.993 | [0.872, 1.132] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 205.91ms | 205.99ms | 0.992 | [0.972, 1.013] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 205.72ms | 205.80ms | 0.992 | [0.972, 1.013] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 152.53us | 152.11us | 1.020 | [0.341, 3.051] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 618.66ms | 619.58ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 616.95ms | 617.96ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 169.22us | 172.30us | 0.985 | [0.866, 1.120] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.17ms | 72.13ms | 1.021 | [0.958, 1.089] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.03ms | 71.98ms | 1.021 | [0.958, 1.089] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 73.89us | 80.32us | 0.912 | [0.859, 0.968] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.22ms | 177.32ms | 0.999 | [0.911, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.08ms | 177.19ms | 0.999 | [0.911, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 65.86us | 65.72us | 1.033 | [0.889, 1.200] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 141.18ms | 142.42ms | 0.989 | [0.961, 1.018] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.81ms | 133.01ms | 0.988 | [0.966, 1.012] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 115.87us | 117.47us | 0.985 | [0.948, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 159.19ms | 167.36ms | 0.946 | [0.931, 0.961] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 41.91us | 44.42us | 0.924 | [0.789, 1.081] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 156.25ms | 163.55ms | 0.950 | [0.935, 0.966] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.57ms | 21.21ms | 1.018 | [0.975, 1.062] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 96.21ms | 97.79ms | 0.976 | [0.950, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 40.51us | 42.12us | 0.853 | [0.688, 1.056] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 92.53ms | 94.06ms | 0.976 | [0.952, 1.001] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.66ms | 4.67ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 80.41ms | 80.98ms | 0.995 | [0.984, 1.006] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 33.45us | 34.78us | 0.878 | [0.695, 1.108] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.92ms | 79.06ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.67ms | 10.53ms | 1.017 | [0.992, 1.042] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 259.81ms | 265.32ms | 0.977 | [0.956, 0.998] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 44.70us | 45.89us | 0.978 | [0.908, 1.054] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 253.33ms | 258.61ms | 0.978 | [0.957, 0.999] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 36.26ms | 35.60ms | 1.001 | [0.942, 1.063] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.91ms | 335.90ms | 0.994 | [0.986, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 35.27us | 37.22us | 0.965 | [0.921, 1.011] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.26ms | 332.83ms | 0.994 | [0.988, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 547.27us | 550.00us | 0.972 | [0.928, 1.018] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.09ms | 68.94ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 26.68us | 26.68us | 0.992 | [0.912, 1.079] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.86ms | 68.71ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.91ms | 2.92ms | 0.996 | [0.986, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 173.55ms | 172.55ms | 1.007 | [0.977, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 35.27us | 38.69us | 0.932 | [0.866, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 142.55ms | 142.96ms | 1.003 | [0.978, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.53ms | 8.43ms | 1.001 | [0.959, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.70ms | 128.07ms | 0.991 | [0.986, 0.995] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 41.07us | 41.42us | 0.979 | [0.922, 1.040] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.61ms | 124.98ms | 0.990 | [0.986, 0.994] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.17ms | 3.15ms | 1.016 | [0.982, 1.052] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.13ms | 58.20ms | 0.980 | [0.944, 1.019] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 82.48us | 85.14us | 0.943 | [0.868, 1.024] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.53ms | 52.54ms | 0.978 | [0.937, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 227.33us | 239.97us | 0.973 | [0.894, 1.060] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.48ms | 161.84ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 24.30us | 25.84us | 0.941 | [0.894, 0.991] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.42ms | 161.78ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 97.78us | 101.41us | 0.965 | [0.838, 1.111] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.42ms | 107.44ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 28.15us | 28.63us | 0.917 | [0.729, 1.153] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.29ms | 107.27ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 531.70us | 588.34us | 0.947 | [0.820, 1.093] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 181.34ms | 185.22ms | 0.984 | [0.934, 1.038] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 40.02us | 37.23us | 1.025 | [0.872, 1.205] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 150.59ms | 153.13ms | 0.977 | [0.923, 1.035] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.34ms | 8.35ms | 1.003 | [0.972, 1.034] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 239.24ms | 240.36ms | 0.992 | [0.971, 1.013] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.93ms | 72.44ms | 1.001 | [0.985, 1.017] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 49.59us | 50.42us | 1.032 | [0.887, 1.200] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 159.57ms | 162.33ms | 0.987 | [0.971, 1.004] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.66ms | 21.26ms | 1.031 | [1.002, 1.060] | faster |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 210.63ms | 214.60ms | 0.987 | [0.955, 1.020] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.87ms | 41.80ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 36.25us | 39.60us | 0.858 | [0.636, 1.159] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 140.55ms | 142.71ms | 0.985 | [0.956, 1.016] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.81ms | 8.82ms | 1.016 | [0.969, 1.065] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.77ms | 194.54ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.95ms | 32.87ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 29.33us | 24.86us | 1.159 | [0.877, 1.532] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.74ms | 161.55ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 90.37us | 122.08us | 0.733 | [0.674, 0.797] | SLOWER |

Sum of medians (total, common cases, group suite): A = 35.247s, B = 35.340s, saved = -93513457.0ns (0.997x)
Sum of medians (total, common cases, group expensive/): A = 15.678s, B = 15.680s, saved = -1727751.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.009s, B = 1.011s, saved = -2222336.0ns (0.998x)
Sum of medians (total, common cases, group refine/): A = 1.239s, B = 1.257s, saved = -17806137.0ns (0.986x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.214s, B = 1.222s, saved = -8448020.0ns (0.993x)
Result sanity (rel. error vs exact): worst growth in `interp/dsg/equi/b0/d3/L5/p64`: A 1.97e-02 -> B 4.23e-02 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 96.2 MiB | 92.1 MiB | 0.957 | 12.6% / 16.8% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.0 MiB | 0.998 | 1.8% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.001 | 2.1% / 1.4% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 12.9 MiB | 1.000 | 1.2% / 1.3% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.1 MiB | 14.0 MiB | 0.992 | 1.7% / 0.8% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.2 MiB | 16.2 MiB | 1.003 | 1.1% / 0.7% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.1 MiB | 17.1 MiB | 1.003 | 1.6% / 1.1% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.994 | 1.6% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 172.0 MiB | 171.6 MiB | 0.997 | 10.8% / 7.8% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.4 MiB | 15.5 MiB | 1.002 | 5.2% / 4.4% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.000 | 0.8% / 0.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.990 | 1.1% / 0.8% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 12.9 MiB | 0.996 | 2.5% / 1.6% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.4 MiB | 46.8 MiB | 1.030 | 1.4% / 2.4% | MEM+ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.8 MiB | 19.9 MiB | 1.004 | 3.0% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.8 MiB | 28.8 MiB | 1.002 | 1.8% / 4.9% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.5 MiB | 26.1 MiB | 0.986 | 4.1% / 9.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 34.4 MiB | 34.3 MiB | 0.997 | 0.8% / 1.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 52.5 MiB | 52.5 MiB | 0.999 | 0.2% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.8 MiB | 19.7 MiB | 0.995 | 4.2% / 1.1% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.8 MiB | 28.8 MiB | 0.997 | 2.8% / 3.2% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.3 MiB | 28.0 MiB | 1.024 | 6.3% / 9.3% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.4 MiB | 14.5 MiB | 1.010 | 3.9% / 2.4% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.993 | 1.1% / 2.4% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.8 MiB | 0.992 | 2.0% / 2.0% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.8 MiB | 0.992 | 3.1% / 0.6% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 13.0 MiB | 1.010 | 1.9% / 1.3% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 2.8% / 1.2% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.8 MiB | 12.8 MiB | 0.995 | 1.2% / 0.4% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 0.996 | 1.0% / 1.6% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 16.0 MiB | 1.001 | 2.7% / 2.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.2 MiB | 13.2 MiB | 1.002 | 2.2% / 1.0% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.0 MiB | 1.001 | 1.4% / 2.1% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 12.9 MiB | 0.998 | 2.0% / 2.4% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 13.0 MiB | 12.8 MiB | 0.988 | 1.6% / 1.4% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.8 MiB | 0.994 | 0.8% / 0.5% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.8 MiB | 22.2 MiB | 1.018 | 10.6% / 6.7% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.1 MiB | 0.997 | 1.6% / 1.6% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.0 MiB | 13.0 MiB | 0.999 | 3.2% / 3.1% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 13.2 MiB | 1.007 | 0.9% / 3.3% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.8 MiB | 19.2 MiB | 1.024 | 2.8% / 4.0% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.2 MiB | 0.990 | 1.4% / 1.4% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.7 MiB | 12.7 MiB | 1.000 | 3.0% / 4.1% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.4 MiB | 16.5 MiB | 1.005 | 2.0% / 2.6% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.2 MiB | 13.3 MiB | 1.005 | 1.2% / 1.9% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.8 MiB | 14.9 MiB | 1.004 | 0.9% / 0.6% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 1.000 | 1.7% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.3 MiB | 13.2 MiB | 0.992 | 1.7% / 1.9% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.0 MiB | 13.0 MiB | 1.002 | 0.5% / 2.2% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.1 MiB | 13.0 MiB | 0.991 | 1.5% / 1.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.0 MiB | 13.1 MiB | 1.010 | 1.8% / 1.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.2 MiB | 0.999 | 0.7% / 0.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.3 MiB | 13.3 MiB | 1.000 | 1.5% / 1.6% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.3 MiB | 13.2 MiB | 0.996 | 1.7% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.005 | 3.0% / 3.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.9 MiB | 1.000 | 1.6% / 1.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.9 MiB | 12.9 MiB | 0.999 | 2.1% / 1.2% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 13.0 MiB | 12.9 MiB | 0.994 | 2.1% / 1.3% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.2 MiB | 13.2 MiB | 0.997 | 0.8% / 0.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.9 MiB | 12.9 MiB | 0.999 | 1.9% / 1.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.9 MiB | 12.8 MiB | 0.993 | 3.0% / 1.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 14.0 MiB | 0.997 | 0.7% / 1.5% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 14.5 MiB | 14.6 MiB | 1.002 | 0.7% / 1.1% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.9 MiB | 13.7 MiB | 0.990 | 1.0% / 0.8% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 13.8 MiB | 0.989 | 2.6% / 0.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 12.9 MiB | 0.998 | 2.7% / 1.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.0 MiB | 1.004 | 2.6% / 1.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 12.8 MiB | 0.990 | 2.8% / 2.5% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 13.9 MiB | 14.0 MiB | 1.007 | 4.3% / 8.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.1 MiB | 21.4 MiB | 1.012 | 1.0% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 13.8 MiB | 0.986 | 2.6% / 5.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.0 MiB | 14.1 MiB | 1.004 | 1.7% / 4.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.1 MiB | 60.1 MiB | 0.999 | 0.8% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.3 MiB | 35.4 MiB | 1.166 | 0.4% / 0.3% | MEM+ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.004 | 0.1% / 0.4% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.2 MiB | 0.995 | 0.5% / 1.2% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 51.7 MiB | 54.8 MiB | 1.060 | 0.8% / 0.3% | MEM+ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.6 MiB | 38.5 MiB | 0.998 | 0.5% / 0.5% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.6 MiB | 14.5 MiB | 0.995 | 0.9% / 2.2% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.2 MiB | 1.000 | 0.3% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.3 MiB | 1.001 | 0.5% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.8 MiB | 42.0 MiB | 1.005 | 1.1% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.0 MiB | 0.996 | 2.8% / 2.0% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.2 MiB | 15.3 MiB | 1.005 | 2.5% / 4.1% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.3 MiB | 204.5 MiB | 1.001 | 0.4% / 0.1% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.4 MiB | 46.4 MiB | 1.002 | 0.4% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.7 MiB | 196.8 MiB | 1.000 | 0.2% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 13.2 MiB | 0.995 | 2.9% / 1.9% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap` 30.3 MiB -> 35.4 MiB (1.166x); 3 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.2%, 0.1%, 0.1%
Round durations (s): 238, 238, 238, 238, 239 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1191s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

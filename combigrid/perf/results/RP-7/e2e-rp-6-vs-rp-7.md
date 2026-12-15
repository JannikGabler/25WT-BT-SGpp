A/B `e2e`: A=`rp-6` B=`rp-7`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 331.22ms | 252.72ms | 1.285 | [1.151, 1.434] | faster |
| quad/sg/equi-exp/b0/d2/L20 | operator | 293.61ms | 237.11ms | 1.213 | [1.085, 1.355] | faster |
| quad/sg/equi-exp/b0/d2/L20 | generation | 37.57ms | 15.51ms | 2.376 | [2.134, 2.645] | faster |
| quad/sg/equi-exp/b0/d5/L10 | total | 247.40ms | 244.46ms | 1.013 | [1.001, 1.024] | faster |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.78ms | 244.04ms | 1.006 | [0.995, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.58ms | 371.00us | 4.729 | [3.155, 7.087] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 496.84ms | 492.43ms | 1.009 | [0.999, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 495.18ms | 491.87ms | 1.007 | [0.997, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.37ms | 430.50us | 3.168 | [2.923, 3.434] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 905.35ms | 893.28ms | 1.023 | [1.003, 1.044] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 903.49ms | 893.05ms | 1.021 | [1.001, 1.041] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.23ms | 197.58us | 11.807 | [6.710, 20.775] | faster |
| quad/sg/equi-exp/b1/d10/L7 | total | 241.32ms | 239.93ms | 1.017 | [0.999, 1.036] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 239.13ms | 237.84ms | 1.017 | [0.998, 1.036] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.53ms | 1.73ms | 0.892 | [0.737, 1.078] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 490.41ms | 486.15ms | 0.995 | [0.957, 1.034] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.32ms | 481.35ms | 0.986 | [0.948, 1.025] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.43ms | 3.56ms | 1.813 | [1.618, 2.031] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.94ms | 207.57ms | 1.026 | [1.013, 1.039] | faster |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.48ms | 201.50ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 8.24ms | 4.46ms | 1.907 | [1.411, 2.576] | faster |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.396s | 2.384s | 1.005 | [0.997, 1.013] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.395s | 2.383s | 1.005 | [0.996, 1.013] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.41ms | 436.23us | 3.142 | [2.751, 3.589] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 437.16ms | 431.70ms | 0.975 | [0.898, 1.058] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 353.01ms | 379.80ms | 0.925 | [0.853, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 68.41ms | 51.22ms | 1.362 | [1.141, 1.626] | faster |
| quad/sg/cc-uq/b0/d3/L14 | total | 75.72ms | 72.16ms | 1.043 | [1.028, 1.058] | faster |
| quad/sg/cc-uq/b0/d3/L14 | operator | 74.36ms | 71.11ms | 1.040 | [1.026, 1.054] | faster |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.25ms | 1.02ms | 1.216 | [1.183, 1.249] | faster |
| quad/sg/cc-uq/b0/d5/L10 | total | 321.30ms | 320.73ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.73ms | 320.20ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.51ms | 468.77us | 3.245 | [2.926, 3.598] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 690.51ms | 695.86ms | 0.992 | [0.987, 0.997] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | operator | 687.75ms | 695.35ms | 0.990 | [0.985, 0.995] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.51ms | 428.40us | 3.968 | [2.564, 6.139] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.310s | 1.315s | 0.997 | [0.979, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.305s | 1.315s | 0.994 | [0.977, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 3.43ms | 198.00us | 14.303 | [7.722, 26.493] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | total | 93.06ms | 84.87ms | 1.098 | [1.091, 1.105] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 90.15ms | 82.40ms | 1.098 | [1.090, 1.106] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 762.10us | 527.44us | 1.496 | [0.617, 3.627] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 202.86ms | 204.56ms | 0.991 | [0.987, 0.996] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 202.05ms | 203.77ms | 0.991 | [0.987, 0.995] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 469.33us | 518.29us | 0.921 | [0.714, 1.188] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.150s | 1.187s | 0.968 | [0.936, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.149s | 1.186s | 0.963 | [0.939, 0.988] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 179.00us | 1.09ms | 0.456 | [0.027, 7.726] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.403s | 5.533s | 0.976 | [0.973, 0.980] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.402s | 5.531s | 0.976 | [0.973, 0.980] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 456.34us | 1.19ms | 0.311 | [0.208, 0.464] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.162s | 1.189s | 0.978 | [0.974, 0.982] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.148s | 1.175s | 0.978 | [0.974, 0.981] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 4.08ms | 5.55ms | 0.729 | [0.625, 0.851] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.134s | 1.148s | 0.988 | [0.984, 0.993] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.107s | 1.121s | 0.988 | [0.983, 0.993] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 10.78ms | 13.11ms | 0.827 | [0.803, 0.852] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.35ms | 246.86ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.36ms | 245.80ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 627.66us | 676.97us | 0.928 | [0.864, 0.997] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.448s | 1.490s | 0.972 | [0.969, 0.976] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.447s | 1.487s | 0.973 | [0.969, 0.977] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 225.17us | 1.35ms | 0.180 | [0.153, 0.212] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.874s | 7.051s | 0.974 | [0.968, 0.980] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.873s | 7.049s | 0.974 | [0.970, 0.978] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 647.22us | 1.20ms | 0.543 | [0.355, 0.830] | SLOWER |
| interp/sg/cc/b0/d2/L12/p64 | total | 128.00ms | 83.69ms | 1.528 | [1.500, 1.557] | faster |
| interp/sg/cc/b0/d2/L12/p64 | operator | 127.74ms | 83.37ms | 1.531 | [1.503, 1.560] | faster |
| interp/sg/cc/b0/d2/L12/p64 | generation | 210.64us | 258.62us | 0.822 | [0.753, 0.898] | SLOWER |
| interp/sg/cc/b0/d3/L9/p64 | total | 186.47ms | 166.72ms | 1.116 | [1.093, 1.139] | faster |
| interp/sg/cc/b0/d3/L9/p64 | operator | 186.34ms | 166.50ms | 1.116 | [1.094, 1.139] | faster |
| interp/sg/cc/b0/d3/L9/p64 | generation | 88.28us | 165.17us | 0.555 | [0.514, 0.600] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.134s | 1.121s | 0.989 | [0.939, 1.041] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.134s | 1.121s | 0.989 | [0.939, 1.041] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 69.00us | 166.08us | 0.414 | [0.330, 0.519] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | total | 1.006s | 982.61ms | 1.023 | [1.010, 1.037] | faster |
| interp/sg/cc/b0/d7/L4/p16 | operator | 1.006s | 982.43ms | 1.023 | [1.010, 1.037] | faster |
| interp/sg/cc/b0/d7/L4/p16 | generation | 62.02us | 141.64us | 0.467 | [0.415, 0.525] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.600s | 1.625s | 0.984 | [0.977, 0.992] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.600s | 1.625s | 0.984 | [0.977, 0.992] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | generation | 35.27us | 92.12us | 0.388 | [0.321, 0.468] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 34.05ms | 22.10ms | 1.542 | [1.533, 1.550] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 33.97ms | 21.98ms | 1.546 | [1.537, 1.554] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 41.28us | 74.17us | 0.547 | [0.382, 0.782] | SLOWER |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 117.44ms | 109.88ms | 1.043 | [0.942, 1.155] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 117.36ms | 109.75ms | 1.043 | [0.942, 1.155] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 37.71us | 82.48us | 0.469 | [0.365, 0.604] | SLOWER |
| interp/sg/equi/b0/d3/L5/p64 | total | 11.85ms | 7.44ms | 1.579 | [1.520, 1.640] | faster |
| interp/sg/equi/b0/d3/L5/p64 | operator | 11.77ms | 7.34ms | 1.590 | [1.530, 1.652] | faster |
| interp/sg/equi/b0/d3/L5/p64 | generation | 33.45us | 62.02us | 0.521 | [0.447, 0.606] | SLOWER |
| interp/dsg/cc/b0/d2/L12/p64 | total | 52.20ms | 51.65ms | 1.013 | [1.009, 1.017] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.81ms | 51.22ms | 1.013 | [1.010, 1.017] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 223.28us | 261.97us | 0.854 | [0.838, 0.869] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.05ms | 44.08ms | 0.975 | [0.945, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.90ms | 43.85ms | 0.977 | [0.946, 1.009] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 60.76us | 128.02us | 0.485 | [0.459, 0.512] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | total | 174.85ms | 178.52ms | 0.968 | [0.936, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.74ms | 178.33ms | 0.968 | [0.937, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 48.40us | 135.42us | 0.368 | [0.341, 0.397] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.75ms | 151.70ms | 1.000 | [0.983, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.68ms | 151.53ms | 1.001 | [0.984, 1.018] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 41.97us | 123.90us | 0.333 | [0.316, 0.352] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 398.16ms | 395.53ms | 1.012 | [0.993, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 398.11ms | 395.42ms | 1.012 | [0.993, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 32.41us | 78.99us | 0.415 | [0.395, 0.437] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.54ms | 6.67ms | 1.064 | [0.842, 1.344] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.47ms | 6.56ms | 1.070 | [0.846, 1.354] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 26.26us | 61.39us | 0.424 | [0.401, 0.448] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 110.81ms | 105.14ms | 1.050 | [1.011, 1.091] | faster |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 104.29ms | 98.56ms | 1.054 | [1.011, 1.098] | faster |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.24ms | 2.22ms | 1.008 | [0.924, 1.099] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 359.20ms | 366.58ms | 0.977 | [0.953, 1.003] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 358.68ms | 365.85ms | 0.978 | [0.952, 1.004] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 78.29us | 265.95us | 0.293 | [0.258, 0.333] | SLOWER |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.203s | 1.197s | 1.005 | [0.983, 1.029] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.199s | 1.197s | 1.003 | [0.981, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 3.34ms | 282.44us | 10.400 | [6.671, 16.212] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.855s | 1.800s | 1.030 | [1.010, 1.052] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.853s | 1.800s | 1.030 | [1.009, 1.051] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.43ms | 405.22us | 3.503 | [2.910, 4.217] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 156.17ms | 152.06ms | 1.027 | [1.022, 1.032] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 150.89ms | 147.81ms | 1.021 | [1.016, 1.026] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.23ms | 1.24ms | 0.986 | [0.901, 1.079] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.06ms | 121.04ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 120.48ms | 120.32ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 127.18us | 239.13us | 0.544 | [0.518, 0.570] | SLOWER |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.41ms | 236.19ms | 1.013 | [0.996, 1.030] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 234.66ms | 235.73ms | 0.999 | [0.985, 1.014] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 3.70ms | 258.62us | 12.790 | [8.437, 19.391] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.61ms | 269.49ms | 1.009 | [1.001, 1.016] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.65ms | 268.97ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.41ms | 390.62us | 4.937 | [2.601, 9.372] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 689.22ms | 654.25ms | 1.061 | [1.006, 1.119] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 684.57ms | 650.95ms | 1.061 | [1.006, 1.119] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.65ms | 1.33ms | 2.212 | [1.636, 2.991] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 380.49ms | 322.96ms | 1.179 | [1.160, 1.199] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 372.86ms | 313.41ms | 1.191 | [1.163, 1.219] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.10ms | 3.53ms | 1.980 | [1.902, 2.062] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 26.08ms | 20.12ms | 0.681 | [0.226, 2.049] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 23.51ms | 17.09ms | 1.381 | [1.313, 1.453] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.38ms | 1.33ms | 0.349 | [0.021, 5.680] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 3.04ms | 16.11ms | 0.141 | [0.043, 0.469] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 2.13ms | 1.22ms | 1.112 | [0.315, 3.925] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 763.85us | 14.45ms | 0.040 | [0.012, 0.136] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.536s | 1.532s | 1.002 | [0.995, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.534s | 1.532s | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 2.21ms | 191.08us | 12.231 | [8.541, 17.517] | faster |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 571.23ms | 569.52ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.05ms | 569.29ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 2.08ms | 168.11us | 11.623 | [8.439, 16.008] | faster |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.037s | 1.035s | 1.002 | [0.987, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.034s | 1.035s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.20ms | 445.80us | 5.355 | [3.517, 8.154] | faster |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.77ms | 519.85ms | 0.995 | [0.970, 1.019] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 518.61ms | 519.28ms | 0.990 | [0.967, 1.014] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 2.00ms | 352.42us | 6.634 | [2.974, 14.799] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 2.159s | 1.564s | 1.340 | [1.231, 1.458] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 2.158s | 1.563s | 1.339 | [1.231, 1.458] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.14ms | 518.29us | 2.198 | [2.154, 2.242] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 881.36ms | 550.77ms | 1.601 | [1.595, 1.607] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 880.04ms | 549.93ms | 1.601 | [1.595, 1.607] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.11ms | 485.12us | 2.264 | [2.161, 2.373] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.072s | 1.026s | 1.045 | [1.030, 1.059] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.072s | 1.026s | 1.045 | [1.030, 1.059] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 57.55us | 91.56us | 0.622 | [0.524, 0.739] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.95ms | 503.12ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.88ms | 503.01ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 42.46us | 80.25us | 0.527 | [0.484, 0.573] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 822.15ms | 819.38ms | 1.007 | [0.979, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 822.09ms | 819.28ms | 1.007 | [0.979, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 39.11us | 78.22us | 0.470 | [0.400, 0.552] | SLOWER |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 344.86ms | 345.56ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 344.80ms | 345.47ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 33.38us | 67.81us | 0.477 | [0.422, 0.540] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 2.479s | 1.845s | 1.343 | [1.338, 1.348] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 2.477s | 1.844s | 1.343 | [1.338, 1.348] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.14ms | 532.26us | 2.148 | [2.070, 2.230] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 398.03ms | 331.95ms | 1.199 | [1.190, 1.208] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 397.98ms | 331.89ms | 1.199 | [1.191, 1.208] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 35.27us | 50.01us | 0.672 | [0.555, 0.813] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.293s | 1.104s | 1.167 | [1.130, 1.206] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.293s | 1.104s | 1.167 | [1.130, 1.206] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 43.86us | 81.16us | 0.543 | [0.467, 0.630] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.152s | 1.155s | 0.997 | [0.977, 1.018] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.150s | 1.154s | 0.996 | [0.976, 1.017] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.82ms | 1.13ms | 1.682 | [1.509, 1.874] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.84ms | 351.23ms | 0.996 | [0.987, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.57ms | 349.80ms | 0.996 | [0.993, 1.000] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 310.02us | 644.14us | 0.485 | [0.456, 0.515] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 667.51ms | 496.39ms | 1.345 | [1.313, 1.377] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 663.95ms | 492.50ms | 1.348 | [1.316, 1.381] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.37ms | 1.91ms | 1.772 | [1.736, 1.808] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 333.66ms | 316.05ms | 1.056 | [1.052, 1.060] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 330.05ms | 312.06ms | 1.059 | [1.055, 1.062] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.24ms | 1.90ms | 1.704 | [1.665, 1.744] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 257.79ms | 255.25ms | 1.015 | [0.832, 1.239] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 255.51ms | 255.02ms | 1.005 | [0.828, 1.219] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.20ms | 183.26us | 14.271 | [7.473, 27.253] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.96ms | 98.55ms | 1.008 | [0.992, 1.025] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.91ms | 98.32ms | 0.985 | [0.979, 0.990] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.00ms | 178.30us | 13.291 | [8.548, 20.666] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.067s | 1.065s | 1.007 | [0.892, 1.137] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.064s | 1.065s | 1.005 | [0.889, 1.135] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.28ms | 202.26us | 12.770 | [8.445, 19.311] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.76ms | 207.27ms | 1.004 | [0.993, 1.014] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 205.57ms | 207.07ms | 0.993 | [0.986, 1.000] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.06ms | 157.63us | 14.204 | [4.750, 42.474] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 577.56ms | 620.93ms | 0.929 | [0.925, 0.934] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 572.03ms | 619.23ms | 0.924 | [0.921, 0.927] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 3.14ms | 205.96us | 13.470 | [6.600, 27.492] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 70.38ms | 72.26ms | 0.974 | [0.968, 0.980] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 70.27ms | 72.09ms | 0.975 | [0.969, 0.981] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 42.88us | 74.52us | 0.585 | [0.538, 0.636] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 243.59ms | 177.47ms | 1.372 | [1.251, 1.505] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 243.43ms | 177.31ms | 1.372 | [1.252, 1.505] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 34.78us | 66.70us | 0.519 | [0.447, 0.603] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 152.07ms | 142.00ms | 1.079 | [1.048, 1.110] | faster |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 143.04ms | 133.18ms | 1.084 | [1.058, 1.109] | faster |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 56.22us | 121.31us | 0.449 | [0.419, 0.482] | SLOWER |

Sum of medians (total, common cases, group suite): A = 36.330s, B = 36.379s, saved = -48779543.0ns (0.999x)
Sum of medians (total, common cases, group expensive/): A = 17.751s, B = 15.692s, saved = 2.059s (1.131x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.044s, B = 1.013s, saved = 30.94ms (1.031x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b1/d15/L7`: A 4.21e-10 -> B 8.38e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 126.9 MiB | 91.3 MiB | 0.720 | 24.6% / 18.9% | MEM- |
| quad/sg/equi-exp/b0/d5/L10 | 12.7 MiB | 13.4 MiB | 1.054 | 1.8% / 3.3% | MEM+ |
| quad/sg/equi-exp/b0/d7/L7 | 12.7 MiB | 13.3 MiB | 1.044 | 2.3% / 1.9% | MEM+ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 13.4 MiB | 1.036 | 1.6% / 1.6% | MEM+ |
| quad/sg/equi-exp/b1/d10/L7 | 13.4 MiB | 13.9 MiB | 1.044 | 1.6% / 1.8% | MEM+ |
| quad/sg/equi-exp/b1/d15/L6 | 18.4 MiB | 16.1 MiB | 0.875 | 1.8% / 1.5% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 20.2 MiB | 17.2 MiB | 0.849 | 1.8% / 2.3% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 13.3 MiB | 1.030 | 1.4% / 2.7% | MEM+ |
| quad/sg/cc-uq/b0/d2/L20 | 190.2 MiB | 170.4 MiB | 0.896 | 9.3% / 3.8% | MEM- |
| quad/sg/cc-uq/b0/d3/L14 | 15.2 MiB | 15.4 MiB | 1.013 | 3.2% / 3.6% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 12.9 MiB | 13.4 MiB | 1.040 | 3.2% / 2.1% | MEM+ |
| quad/sg/cc-uq/b0/d7/L7 | 12.9 MiB | 13.4 MiB | 1.038 | 2.1% / 1.9% | MEM+ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.4 MiB | 1.031 | 1.4% / 1.9% | MEM+ |
| quad/dsg/equi-exp/b0/d3/L16 | 43.6 MiB | 45.6 MiB | 1.046 | 2.9% / 2.1% | MEM+ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.2 MiB | 19.6 MiB | 1.080 | 1.4% / 4.5% | MEM+ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.4 MiB | 29.7 MiB | 1.010 | 12.2% / 7.3% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 30.2 MiB | 28.1 MiB | 0.930 | 1.7% / 6.8% | MEM- |
| quad/dsg/equi-exp/b1/d15/L7 | 51.7 MiB | 50.6 MiB | 0.980 | 0.6% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 82.9 MiB | 81.1 MiB | 0.978 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.4 MiB | 19.8 MiB | 1.071 | 1.5% / 2.3% | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.7 MiB | 30.1 MiB | 1.048 | 5.4% / 5.3% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 30.3 MiB | 27.6 MiB | 0.909 | 7.8% / 6.7% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 15.1 MiB | 1.034 | 2.5% / 4.0% | MEM+ |
| interp/sg/cc/b0/d3/L9/p64 | 12.3 MiB | 12.9 MiB | 1.046 | 2.6% / 1.7% | MEM+ |
| interp/sg/cc/b0/d5/L6/p64 | 12.2 MiB | 12.9 MiB | 1.061 | 1.9% / 2.1% | MEM+ |
| interp/sg/cc/b0/d7/L4/p16 | 12.2 MiB | 12.8 MiB | 1.050 | 1.0% / 2.0% | MEM+ |
| interp/sg/cc/b0/d10/L2/p8 | 12.3 MiB | 12.9 MiB | 1.047 | 1.4% / 4.1% | MEM+ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.1 MiB | 12.9 MiB | 1.060 | 2.3% / 1.7% | MEM+ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.3 MiB | 12.8 MiB | 1.043 | 2.6% / 1.4% | MEM+ |
| interp/sg/equi/b0/d3/L5/p64 | 12.2 MiB | 12.9 MiB | 1.052 | 3.5% / 1.2% | MEM+ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.3 MiB | 16.2 MiB | 1.058 | 3.1% / 3.4% | MEM+ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 13.1 MiB | 1.025 | 3.0% / 0.7% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.5 MiB | 13.0 MiB | 1.040 | 0.8% / 2.9% | MEM+ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.9 MiB | 1.030 | 1.4% / 2.6% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.8 MiB | 1.036 | 1.9% / 2.4% | MEM+ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.8 MiB | 1.032 | 1.7% / 0.8% | MEM+ |
| interplin/sg/equi/b1/d2/L16/p16384 | 20.4 MiB | 22.1 MiB | 1.082 | 5.8% / 5.5% | MEM+ |
| interplin/sg/equi/b1/d5/L8/p1024 | 12.8 MiB | 13.5 MiB | 1.055 | 2.4% / 1.4% | MEM+ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.7 MiB | 13.4 MiB | 1.056 | 1.9% / 2.4% | MEM+ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.7 MiB | 13.3 MiB | 1.047 | 1.7% / 2.0% | MEM+ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 21.3 MiB | 18.8 MiB | 0.881 | 4.8% / 2.4% | MEM- |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.7 MiB | 1.029 | 0.7% / 1.7% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.4 MiB | 13.4 MiB | 1.073 | 2.0% / 2.8% | MEM+ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.0 MiB | 16.5 MiB | 1.033 | 1.9% / 3.4% | MEM+ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.4 MiB | 13.9 MiB | 1.033 | 3.8% / 2.4% | MEM+ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.0 MiB | 14.9 MiB | 0.991 | 3.6% / 2.0% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.2 MiB | 13.4 MiB | 1.015 | 2.0% / 0.9% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.6 MiB | 13.3 MiB | 1.052 | 0.5% / 1.8% | MEM+ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 12.9 MiB | 13.4 MiB | 1.033 | 2.0% / 0.6% | MEM+ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.5 MiB | 1.028 | 1.7% / 2.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.5 MiB | 1.034 | 2.5% / 2.9% | MEM+ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.8 MiB | 1.034 | 1.5% / 0.6% | MEM+ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.5 MiB | 13.2 MiB | 1.056 | 2.4% / 1.4% | MEM+ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.7 MiB | 13.1 MiB | 1.037 | 1.3% / 1.5% | MEM+ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.1 MiB | 12.8 MiB | 1.061 | 2.9% / 1.2% | MEM+ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.5 MiB | 12.8 MiB | 1.025 | 0.8% / 1.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.1 MiB | 12.7 MiB | 1.050 | 3.4% / 1.8% | MEM+ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.4 MiB | 12.8 MiB | 1.032 | 2.0% / 0.7% | MEM+ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.5 MiB | 13.2 MiB | 1.058 | 1.8% / 1.4% | MEM+ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.1 MiB | 12.9 MiB | 1.069 | 2.1% / 1.8% | MEM+ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.1 MiB | 12.8 MiB | 1.053 | 2.5% / 2.4% | MEM+ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.7 MiB | 13.9 MiB | 1.010 | 1.3% / 2.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 15.9 MiB | 16.1 MiB | 1.011 | 1.0% / 0.6% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.2 MiB | 13.8 MiB | 1.047 | 2.5% / 1.6% | MEM+ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.5 MiB | 13.9 MiB | 1.032 | 0.9% / 1.3% | MEM+ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.6 MiB | 13.4 MiB | 1.060 | 3.7% / 1.0% | MEM+ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.5 MiB | 1.038 | 3.1% / 1.2% | MEM+ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.7 MiB | 13.4 MiB | 1.060 | 3.2% / 2.0% | MEM+ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.2 MiB | 14.2 MiB | 0.997 | 3.3% / 3.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 20.7 MiB | 21.1 MiB | 1.017 | 0.5% / 2.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.4 MiB | 14.2 MiB | 1.059 | 2.7% / 3.6% | MEM+ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.3 MiB | 14.1 MiB | 1.064 | 5.9% / 2.5% | MEM+ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.3 MiB | 60.2 MiB | 1.015 | 0.4% / 0.9% | ~ |

Peak memory (common cases): geomean B/A = 1.021; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 20.4 MiB -> 22.1 MiB (1.082x); 49 MEM+, 6 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.4%, 0.1%
Round durations (s): 232, 232, 232, 233, 232 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1160s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

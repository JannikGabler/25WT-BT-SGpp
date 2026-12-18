A/B `e2e`: A=`rp-7` B=`rp-8`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.19ms | 254.49ms | 1.008 | [0.903, 1.125] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 240.04ms | 237.57ms | 1.011 | [0.905, 1.129] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.96ms | 16.00ms | 0.973 | [0.872, 1.087] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.47ms | 245.35ms | 0.991 | [0.976, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.03ms | 244.97ms | 0.991 | [0.976, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 372.18us | 323.57us | 1.106 | [0.969, 1.263] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.07ms | 495.15ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 493.56ms | 494.74ms | 0.998 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 428.34us | 334.33us | 1.291 | [1.220, 1.367] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 894.35ms | 907.08ms | 0.982 | [0.966, 0.999] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 894.11ms | 906.87ms | 0.982 | [0.966, 0.998] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | generation | 204.84us | 174.46us | 1.184 | [0.994, 1.410] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.04ms | 243.85ms | 1.007 | [0.945, 1.073] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.97ms | 241.80ms | 1.004 | [0.949, 1.063] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.71ms | 1.68ms | 1.277 | [0.673, 2.423] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 488.12ms | 495.64ms | 0.990 | [0.928, 1.056] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 483.23ms | 490.82ms | 0.990 | [0.927, 1.056] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.62ms | 3.58ms | 1.006 | [0.898, 1.127] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.44ms | 209.41ms | 0.991 | [0.979, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.34ms | 203.34ms | 0.991 | [0.982, 1.000] | SLOWER |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.56ms | 4.54ms | 0.991 | [0.734, 1.340] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.382s | 2.393s | 0.997 | [0.988, 1.005] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.381s | 2.392s | 0.996 | [0.988, 1.005] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 437.55us | 365.55us | 1.223 | [1.101, 1.359] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.16ms | 441.95ms | 1.004 | [0.923, 1.091] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 376.65ms | 379.26ms | 0.999 | [0.923, 1.080] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 58.75ms | 51.70ms | 1.044 | [0.892, 1.221] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.68ms | 71.32ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.64ms | 70.26ms | 1.005 | [0.993, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.03ms | 1.04ms | 0.985 | [0.941, 1.030] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.16ms | 315.17ms | 1.010 | [1.002, 1.019] | faster |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.65ms | 314.72ms | 1.010 | [1.002, 1.018] | faster |
| quad/sg/cc-uq/b0/d5/L10 | generation | 461.30us | 367.22us | 1.293 | [1.177, 1.420] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 692.12ms | 692.77ms | 0.994 | [0.974, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 691.59ms | 692.33ms | 0.993 | [0.974, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 446.77us | 361.78us | 1.562 | [0.811, 3.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.308s | 1.308s | 0.996 | [0.980, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.307s | 1.308s | 0.996 | [0.980, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 201.63us | 181.31us | 1.074 | [0.808, 1.427] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.70ms | 82.87ms | 1.031 | [1.025, 1.037] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.67ms | 79.96ms | 1.032 | [1.027, 1.037] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 639.04us | 654.97us | 0.979 | [0.800, 1.197] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.61ms | 185.34ms | 1.104 | [1.098, 1.109] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.71ms | 184.53ms | 1.104 | [1.100, 1.108] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 533.17us | 436.79us | 1.202 | [0.932, 1.551] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.179s | 1.081s | 1.092 | [1.087, 1.096] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.178s | 1.079s | 1.092 | [1.088, 1.096] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.20ms | 1.14ms | 1.115 | [0.948, 1.310] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.535s | 5.200s | 1.065 | [1.061, 1.069] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.533s | 5.198s | 1.065 | [1.061, 1.069] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.19ms | 1.28ms | 0.887 | [0.668, 1.178] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.188s | 1.128s | 1.054 | [1.050, 1.058] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.175s | 1.110s | 1.059 | [1.055, 1.063] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.72ms | 11.17ms | 0.511 | [0.438, 0.597] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.151s | 1.082s | 1.064 | [1.060, 1.068] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.123s | 1.049s | 1.070 | [1.066, 1.074] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.38ms | 20.13ms | 0.693 | [0.626, 0.766] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.09ms | 227.37ms | 1.086 | [1.082, 1.090] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.02ms | 226.45ms | 1.085 | [1.081, 1.089] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 686.40us | 514.59us | 1.321 | [1.229, 1.420] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.489s | 1.384s | 1.076 | [1.072, 1.080] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.487s | 1.382s | 1.076 | [1.072, 1.080] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.16ms | 1.17ms | 1.040 | [0.818, 1.323] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.059s | 6.679s | 1.057 | [1.051, 1.063] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 7.057s | 6.677s | 1.057 | [1.052, 1.062] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.11ms | 1.36ms | 0.773 | [0.506, 1.182] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.41ms | 83.07ms | 1.004 | [0.986, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.03ms | 82.68ms | 1.005 | [0.986, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 258.83us | 302.83us | 0.897 | [0.782, 1.030] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 168.55ms | 166.61ms | 1.010 | [0.990, 1.031] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 168.36ms | 166.42ms | 1.010 | [0.990, 1.031] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 152.11us | 146.39us | 1.013 | [0.941, 1.091] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.121s | 1.101s | 1.029 | [0.987, 1.074] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.121s | 1.101s | 1.029 | [0.987, 1.074] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 170.27us | 159.38us | 1.052 | [0.839, 1.319] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 984.18ms | 967.84ms | 1.015 | [1.002, 1.029] | faster |
| interp/sg/cc/b0/d7/L4/p16 | operator | 984.01ms | 967.67ms | 1.015 | [1.002, 1.029] | faster |
| interp/sg/cc/b0/d7/L4/p16 | generation | 136.12us | 138.01us | 0.984 | [0.933, 1.038] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.626s | 1.616s | 1.008 | [1.000, 1.016] | faster |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.626s | 1.616s | 1.008 | [1.000, 1.016] | faster |
| interp/sg/cc/b0/d10/L2/p8 | generation | 94.14us | 93.73us | 0.962 | [0.877, 1.056] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.21ms | 22.25ms | 0.996 | [0.990, 1.001] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.11ms | 22.14ms | 0.996 | [0.990, 1.001] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 72.84us | 73.40us | 1.002 | [0.700, 1.434] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.02ms | 106.16ms | 1.018 | [1.005, 1.032] | faster |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.90ms | 106.03ms | 1.018 | [1.005, 1.032] | faster |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 81.30us | 80.60us | 1.031 | [0.801, 1.327] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.44ms | 7.46ms | 0.942 | [0.800, 1.109] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.35ms | 7.36ms | 0.942 | [0.797, 1.113] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 59.02us | 65.72us | 0.954 | [0.813, 1.119] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.52ms | 50.11ms | 1.056 | [1.000, 1.114] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.11ms | 49.78ms | 1.055 | [0.999, 1.114] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 261.07us | 181.66us | 1.421 | [1.317, 1.533] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.05ms | 42.03ms | 1.026 | [0.983, 1.072] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.83ms | 41.83ms | 1.026 | [0.982, 1.071] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 126.76us | 126.20us | 1.016 | [0.940, 1.098] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 179.25ms | 174.50ms | 1.032 | [1.019, 1.045] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 179.06ms | 174.30ms | 1.032 | [1.020, 1.045] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 135.56us | 141.50us | 0.962 | [0.912, 1.015] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.28ms | 148.61ms | 1.062 | [0.942, 1.197] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.12ms | 148.45ms | 1.062 | [0.942, 1.197] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 123.20us | 116.84us | 1.091 | [1.003, 1.186] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | total | 396.16ms | 392.36ms | 1.011 | [0.986, 1.037] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 396.06ms | 392.27ms | 1.011 | [0.986, 1.037] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 78.64us | 72.98us | 1.086 | [1.056, 1.117] | faster |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.63ms | 6.62ms | 1.003 | [0.993, 1.013] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.54ms | 6.52ms | 1.003 | [0.993, 1.012] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 59.78us | 60.06us | 1.035 | [0.920, 1.164] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.73ms | 106.79ms | 0.997 | [0.960, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 99.05ms | 100.14ms | 0.997 | [0.957, 1.039] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.32ms | 2.29ms | 1.002 | [0.922, 1.089] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 373.03ms | 367.11ms | 1.006 | [0.979, 1.034] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 372.32ms | 366.44ms | 1.006 | [0.979, 1.034] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 266.44us | 234.46us | 1.129 | [0.993, 1.284] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.198s | 1.191s | 1.030 | [0.949, 1.118] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.197s | 1.191s | 1.030 | [0.949, 1.118] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 274.75us | 234.81us | 1.148 | [0.759, 1.737] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801s | 1.807s | 0.996 | [0.976, 1.017] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.801s | 1.806s | 0.996 | [0.976, 1.017] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 409.97us | 340.06us | 1.220 | [1.130, 1.318] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 151.59ms | 152.59ms | 0.993 | [0.983, 1.003] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 147.32ms | 148.30ms | 0.992 | [0.982, 1.003] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.27ms | 1.23ms | 1.032 | [0.932, 1.143] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.27ms | 119.73ms | 1.027 | [1.004, 1.050] | faster |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.57ms | 119.00ms | 1.027 | [1.004, 1.050] | faster |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 242.84us | 206.66us | 1.131 | [1.035, 1.236] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 236.63ms | 236.97ms | 0.990 | [0.960, 1.022] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.20ms | 236.50ms | 0.991 | [0.960, 1.022] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 248.98us | 217.69us | 1.126 | [1.069, 1.186] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 269.54ms | 270.09ms | 0.992 | [0.975, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.03ms | 269.66ms | 0.992 | [0.974, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 409.83us | 336.91us | 1.212 | [1.129, 1.301] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.40ms | 661.51ms | 0.988 | [0.937, 1.042] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.07ms | 657.96ms | 0.988 | [0.937, 1.043] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.34ms | 1.24ms | 1.074 | [1.039, 1.110] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.91ms | 329.46ms | 0.976 | [0.961, 0.993] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.35ms | 320.04ms | 0.976 | [0.953, 0.999] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.55ms | 3.53ms | 0.999 | [0.961, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.17ms | 97.81ms | 0.209 | [0.191, 0.228] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.06ms | 17.21ms | 0.992 | [0.943, 1.043] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.33ms | 72.72ms | 0.023 | [0.012, 0.041] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 11.42ms | 2.10ms | 9.768 | [2.213, 43.107] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.24ms | 1.21ms | 2.023 | [0.591, 6.926] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 9.73ms | 420.23us | 53.484 | [9.270, 308.587] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.530s | 1.003 | [0.995, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.533s | 1.530s | 1.002 | [0.995, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 197.51us | 181.03us | 1.079 | [0.753, 1.545] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.64ms | 567.57ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.39ms | 567.38ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 175.02us | 150.30us | 1.148 | [0.833, 1.581] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.033s | 1.002 | [0.987, 1.017] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.034s | 1.032s | 1.002 | [0.988, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 449.92us | 415.20us | 1.098 | [0.992, 1.215] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.56ms | 517.24ms | 1.004 | [0.980, 1.029] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.00ms | 516.78ms | 1.004 | [0.984, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 358.77us | 339.64us | 1.100 | [0.493, 2.453] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.564s | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.563s | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 532.75us | 309.47us | 1.694 | [1.474, 1.947] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.73ms | 550.43ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.86ms | 549.82ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 497.48us | 277.48us | 1.723 | [1.616, 1.837] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 0.999 | [0.985, 1.013] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 0.999 | [0.985, 1.013] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 97.78us | 102.67us | 0.995 | [0.880, 1.124] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.80ms | 502.80ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.69ms | 502.71ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 79.76us | 75.36us | 1.054 | [0.920, 1.206] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.86ms | 819.63ms | 1.001 | [0.973, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.72ms | 819.52ms | 1.001 | [0.973, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 89.19us | 85.42us | 1.057 | [0.931, 1.200] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.57ms | 345.31ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.48ms | 345.21ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 67.68us | 67.82us | 1.013 | [0.905, 1.135] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.844s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.844s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 547.41us | 310.65us | 1.616 | [1.312, 1.990] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.87ms | 331.89ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.79ms | 331.81ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 48.68us | 56.22us | 0.831 | [0.686, 1.007] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 78.78us | 81.92us | 0.932 | [0.851, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.156s | 1.158s | 0.998 | [0.978, 1.019] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.155s | 1.156s | 0.998 | [0.978, 1.019] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.11ms | 1.11ms | 1.004 | [0.973, 1.037] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 351.29ms | 348.67ms | 1.007 | [0.999, 1.016] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 349.88ms | 346.96ms | 1.008 | [1.005, 1.012] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 627.73us | 1.03ms | 0.609 | [0.574, 0.647] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.93ms | 497.80ms | 0.998 | [0.975, 1.022] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 492.99ms | 494.04ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.92ms | 1.69ms | 1.136 | [1.113, 1.160] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 316.25ms | 315.75ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 312.17ms | 311.91ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.86ms | 1.69ms | 1.105 | [1.077, 1.133] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.42ms | 252.42ms | 1.003 | [0.822, 1.224] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 253.18ms | 252.21ms | 1.003 | [0.826, 1.217] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 189.76us | 169.85us | 1.127 | [0.843, 1.505] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.55ms | 96.51ms | 1.019 | [1.010, 1.029] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 98.31ms | 96.31ms | 1.019 | [1.014, 1.024] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 182.56us | 152.32us | 1.168 | [1.076, 1.267] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.064s | 1.063s | 1.005 | [0.890, 1.134] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.063s | 1.063s | 1.005 | [0.889, 1.135] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 193.25us | 165.10us | 1.169 | [1.025, 1.332] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 208.01ms | 205.85ms | 1.013 | [1.002, 1.024] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.80ms | 205.64ms | 1.013 | [1.005, 1.020] | faster |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 170.76us | 148.34us | 1.144 | [0.383, 3.421] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.30ms | 619.06ms | 1.004 | [1.000, 1.008] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.78ms | 617.42ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 190.81us | 172.30us | 1.334 | [0.921, 1.932] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.09ms | 72.23ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.96ms | 72.10ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 75.01us | 75.22us | 0.998 | [0.940, 1.060] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.26ms | 177.25ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.09ms | 177.12ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 66.21us | 67.75us | 0.976 | [0.840, 1.135] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.38ms | 140.24ms | 1.003 | [0.974, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.59ms | 131.53ms | 1.001 | [0.977, 1.024] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 122.50us | 116.77us | 1.072 | [0.984, 1.167] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 170.62ms | 159.09ms | 1.075 | [1.064, 1.086] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 40.02us | 45.82us | 0.877 | [0.801, 0.960] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 166.91ms | 155.69ms | 1.074 | [1.063, 1.086] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 28.54ms | 21.33ms | 1.335 | [1.326, 1.343] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 97.41ms | 92.70ms | 1.052 | [1.041, 1.063] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 37.30us | 42.88us | 0.874 | [0.847, 0.902] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 93.80ms | 89.35ms | 1.051 | [1.040, 1.062] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.65ms | 4.64ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 85.36ms | 79.29ms | 1.063 | [1.028, 1.099] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 28.15us | 35.83us | 0.723 | [0.535, 0.978] | SLOWER |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 83.85ms | 77.98ms | 1.063 | [1.027, 1.099] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 15.37ms | 10.59ms | 1.453 | [1.447, 1.459] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 259.80ms | 252.44ms | 1.033 | [1.024, 1.043] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 39.39us | 47.70us | 0.849 | [0.762, 0.947] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 254.32ms | 246.46ms | 1.035 | [1.025, 1.045] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 43.09ms | 36.08ms | 1.200 | [1.187, 1.212] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.70ms | 333.91ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 33.80us | 40.65us | 0.839 | [0.791, 0.890] | SLOWER |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 331.61ms | 331.88ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 450.83us | 540.15us | 0.832 | [0.796, 0.870] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 68.96ms | 69.23ms | 0.981 | [0.938, 1.026] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 21.65us | 28.21us | 0.765 | [0.665, 0.880] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.74ms | 68.99ms | 0.981 | [0.938, 1.026] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.99ms | 2.89ms | 1.036 | [1.021, 1.052] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 180.33ms | 172.48ms | 1.051 | [1.000, 1.104] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.85us | 39.74us | 1.122 | [0.730, 1.725] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 148.56ms | 141.39ms | 1.059 | [1.001, 1.121] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 12.23ms | 8.51ms | 1.431 | [1.397, 1.466] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.13ms | 123.97ms | 1.063 | [1.051, 1.075] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 35.76us | 42.74us | 0.914 | [0.663, 1.260] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.11ms | 121.16ms | 1.063 | [1.050, 1.075] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.13ms | 3.15ms | 0.995 | [0.987, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.36ms | 57.96ms | 1.025 | [1.000, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 87.02us | 86.32us | 1.010 | [0.971, 1.050] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.95ms | 52.59ms | 1.029 | [0.997, 1.061] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 246.89us | 225.73us | 1.100 | [1.046, 1.156] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.64ms | 161.78ms | 3.281 | [3.269, 3.294] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 21.65us | 26.68us | 0.775 | [0.704, 0.853] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.59ms | 161.71ms | 3.282 | [3.270, 3.295] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 60.55us | 100.64us | 0.571 | [0.496, 0.658] | SLOWER |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.70ms | 107.45ms | 5.090 | [5.070, 5.111] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 27.73us | 29.05us | 0.973 | [0.896, 1.057] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.57ms | 107.29ms | 5.097 | [5.077, 5.118] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 589.53us | 584.01us | 1.065 | [0.903, 1.257] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 189.74ms | 182.33ms | 1.030 | [1.010, 1.050] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 39.18us | 39.95us | 0.999 | [0.838, 1.191] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 159.89ms | 150.52ms | 1.049 | [1.022, 1.076] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 11.57ms | 8.42ms | 1.384 | [1.341, 1.428] | faster |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | (not in A) | 238.19ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | (not in A) | 210.03ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | (not in A) | 194.71ms | - | - | new case |

Sum of medians (total, common cases, group suite): A = 36.387s, B = 35.349s, saved = 1.038s (1.029x)
Sum of medians (total, common cases, group expensive/): A = 15.693s, B = 15.675s, saved = 17.67ms (1.001x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.011s, B = 1.009s, saved = 2.26ms (1.002x)
Sum of medians (total, common cases, group refine/): A = 1.017s, B = 986.66ms, saved = 30.20ms (1.031x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.640s, B = 805.96ms, saved = 833.94ms (2.035x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 106.0 MiB | 91.9 MiB | 0.867 | 19.7% / 10.2% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.3 MiB | 13.0 MiB | 0.976 | 2.0% / 1.9% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 13.0 MiB | 0.985 | 1.6% / 2.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.3 MiB | 12.9 MiB | 0.965 | 3.4% / 2.1% | MEM- |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 13.9 MiB | 1.003 | 1.3% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.1 MiB | 0.999 | 1.0% / 1.6% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.2 MiB | 1.000 | 0.6% / 1.5% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.4 MiB | 13.0 MiB | 0.974 | 1.8% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 174.6 MiB | 173.5 MiB | 0.993 | 16.2% / 10.5% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.4 MiB | 15.3 MiB | 0.990 | 5.9% / 6.0% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.3 MiB | 13.0 MiB | 0.978 | 2.9% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.3 MiB | 13.1 MiB | 0.986 | 1.2% / 1.3% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 12.9 MiB | 0.966 | 1.6% / 1.6% | MEM- |
| quad/dsg/equi-exp/b0/d3/L16 | 45.5 MiB | 45.9 MiB | 1.010 | 1.5% / 2.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.7 MiB | 19.6 MiB | 0.996 | 3.6% / 2.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.7 MiB | 28.6 MiB | 0.995 | 3.2% / 4.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.9 MiB | 26.2 MiB | 0.939 | 5.2% / 5.7% | MEM- |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 34.3 MiB | 0.677 | 0.3% / 0.3% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 81.1 MiB | 52.5 MiB | 0.646 | 0.4% / 0.6% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 19.7 MiB | 19.8 MiB | 1.005 | 3.6% / 6.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.7 MiB | 29.1 MiB | 0.977 | 5.8% / 5.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.6 MiB | 27.5 MiB | 0.961 | 8.7% / 6.7% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.9 MiB | 14.6 MiB | 0.982 | 4.1% / 4.7% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.998 | 2.1% / 1.3% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.009 | 1.0% / 1.3% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.9 MiB | 1.005 | 1.3% / 1.9% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.7 MiB | 12.8 MiB | 1.004 | 1.9% / 3.6% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.8 MiB | 12.8 MiB | 1.006 | 1.2% / 0.8% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.7 MiB | 12.8 MiB | 1.007 | 2.1% / 1.7% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.8 MiB | 0.995 | 5.1% / 2.7% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.2 MiB | 15.8 MiB | 0.977 | 2.2% / 1.2% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.001 | 1.6% / 2.0% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 13.0 MiB | 1.002 | 1.6% / 3.2% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.9 MiB | 13.0 MiB | 1.004 | 2.4% / 1.5% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.9 MiB | 1.005 | 2.0% / 0.8% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.9 MiB | 1.007 | 1.6% / 1.9% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.7 MiB | 22.0 MiB | 1.015 | 6.7% / 9.5% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.0 MiB | 0.962 | 1.1% / 1.9% | MEM- |
| interplin/sg/equi/b1/d8/L5/p256 | 13.4 MiB | 13.1 MiB | 0.978 | 3.2% / 2.6% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.3 MiB | 13.1 MiB | 0.989 | 1.8% / 1.8% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.7 MiB | 19.0 MiB | 1.015 | 3.8% / 5.5% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.7 MiB | 13.3 MiB | 0.968 | 2.6% / 1.6% | MEM- |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.3 MiB | 12.7 MiB | 0.957 | 1.7% / 2.1% | MEM- |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.4 MiB | 16.3 MiB | 0.992 | 2.4% / 3.3% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.9 MiB | 13.2 MiB | 0.949 | 1.1% / 0.9% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 14.9 MiB | 0.997 | 1.1% / 2.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 1.004 | 1.2% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.4 MiB | 13.4 MiB | 1.002 | 0.9% / 0.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.4 MiB | 13.0 MiB | 0.964 | 2.4% / 0.9% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.6 MiB | 13.0 MiB | 0.958 | 3.7% / 2.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.4 MiB | 13.1 MiB | 0.976 | 2.8% / 2.2% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.8 MiB | 13.1 MiB | 0.950 | 0.7% / 2.5% | MEM- |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.2 MiB | 1.005 | 1.8% / 0.5% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.2 MiB | 1.010 | 3.1% / 2.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.8 MiB | 1.008 | 1.1% / 2.7% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 1.002 | 2.2% / 1.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.8 MiB | 1.001 | 2.9% / 2.5% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.8 MiB | 0.997 | 1.1% / 1.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.1 MiB | 13.2 MiB | 1.007 | 0.8% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.003 | 2.7% / 4.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.8 MiB | 12.9 MiB | 1.009 | 1.4% / 1.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 13.9 MiB | 0.993 | 1.0% / 1.9% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.0 MiB | 14.5 MiB | 0.905 | 0.9% / 1.4% | MEM- |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.7 MiB | 0.996 | 1.8% / 2.7% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 13.8 MiB | 0.989 | 1.6% / 1.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 12.9 MiB | 0.973 | 1.2% / 2.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.5 MiB | 12.9 MiB | 0.959 | 5.8% / 2.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 12.9 MiB | 0.975 | 1.5% / 1.3% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.3 MiB | 14.1 MiB | 0.986 | 2.9% / 2.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.2 MiB | 21.2 MiB | 0.998 | 1.2% / 1.6% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.2 MiB | 13.9 MiB | 0.979 | 5.1% / 6.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.0 MiB | 14.2 MiB | 1.014 | 2.5% / 5.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.0 MiB | 60.2 MiB | 1.004 | 1.0% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 33.9 MiB | 0.959 | 0.8% / 0.6% | MEM- |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 33.6 MiB | 0.951 | 0.4% / 0.4% | MEM- |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.0 MiB | 22.1 MiB | 1.003 | 1.4% / 0.8% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.5 MiB | 46.2 MiB | 0.995 | 1.4% / 0.5% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.2 MiB | 38.5 MiB | 1.008 | 0.9% / 0.9% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.5 MiB | 1.006 | 2.1% / 1.6% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 193.9 MiB | 194.0 MiB | 1.000 | 0.2% / 0.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 29.5 MiB | 0.942 | 0.8% / 1.7% | MEM- |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.7 MiB | 41.8 MiB | 1.002 | 1.8% / 1.1% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 13.0 MiB | 1.008 | 2.1% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 15.1 MiB | 1.051 | 1.4% / 4.1% | MEM+ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.3 MiB | 1.000 | 0.2% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | (not in A) | 46.9 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | (not in A) | 196.7 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | (not in A) | 13.1 MiB | - | - | new case |

Peak memory (common cases): geomean B/A = 0.978; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.4 MiB -> 15.1 MiB (1.051x); 1 MEM+, 15 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 242, 239, 240, 240, 240 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1200s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

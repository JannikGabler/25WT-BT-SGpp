A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.31ms | 251.26ms | 1.005 | [0.901, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 237.02ms | 235.77ms | 1.003 | [0.898, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.60ms | 15.46ms | 1.032 | [0.927, 1.149] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.20ms | 244.67ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.76ms | 244.29ms | 0.998 | [0.986, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 379.51us | 321.48us | 1.172 | [1.027, 1.338] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.25ms | 491.31ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.73ms | 490.90ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 427.43us | 336.15us | 1.239 | [1.170, 1.311] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 891.98ms | 893.76ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 891.74ms | 893.53ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 198.70us | 186.41us | 1.085 | [0.911, 1.292] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.76ms | 240.12ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.68ms | 238.05ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.69ms | 1.015 | [0.839, 1.227] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 486.64ms | 486.16ms | 1.000 | [0.939, 1.065] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.82ms | 481.33ms | 1.000 | [0.939, 1.066] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.59ms | 3.63ms | 0.994 | [0.887, 1.114] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.68ms | 207.73ms | 1.000 | [0.987, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.56ms | 201.49ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.53ms | 4.50ms | 1.001 | [0.741, 1.353] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.382s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 448.94us | 374.76us | 1.214 | [1.092, 1.348] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 427.33ms | 425.39ms | 1.041 | [0.956, 1.133] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 368.79ms | 374.90ms | 1.029 | [0.941, 1.125] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 58.50ms | 51.39ms | 1.105 | [0.956, 1.277] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.68ms | 71.56ms | 1.001 | [0.987, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.63ms | 70.51ms | 1.002 | [0.989, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.06ms | 0.967 | [0.892, 1.048] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.26ms | 319.40ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.75ms | 318.98ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 454.67us | 370.02us | 1.241 | [1.142, 1.350] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 692.98ms | 693.58ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 692.45ms | 693.15ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 439.16us | 357.31us | 1.233 | [1.143, 1.329] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.307s | 1.306s | 1.002 | [0.996, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.307s | 1.306s | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 223.00us | 191.43us | 1.153 | [0.868, 1.532] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 80.09ms | 80.01ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 77.28ms | 77.21ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 619.56us | 610.83us | 0.979 | [0.800, 1.198] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.60ms | 185.31ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.72ms | 184.69ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 533.44us | 438.60us | 1.211 | [0.939, 1.563] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.076s | 1.075s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.074s | 1.073s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.11ms | 1.10ms | 1.196 | [0.575, 2.487] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.137s | 5.131s | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.135s | 5.129s | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.19ms | 1.20ms | 0.946 | [0.712, 1.256] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.126s | 1.127s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.112s | 1.113s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.84ms | 5.79ms | 1.011 | [0.866, 1.180] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.108s | 1.108s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.081s | 1.080s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.30ms | 13.40ms | 0.993 | [0.964, 1.023] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 230.51ms | 229.50ms | 1.024 | [0.979, 1.072] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 229.50ms | 228.85ms | 1.022 | [0.977, 1.070] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 687.44us | 523.25us | 1.315 | [1.224, 1.413] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.393s | 1.391s | 1.006 | [0.994, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.391s | 1.389s | 1.006 | [0.994, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.37ms | 1.38ms | 1.033 | [0.902, 1.183] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.673s | 6.670s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.671s | 6.667s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.11ms | 1.36ms | 0.817 | [0.535, 1.249] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.71ms | 83.43ms | 1.014 | [0.980, 1.049] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.37ms | 83.03ms | 1.014 | [0.979, 1.050] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 263.37us | 264.56us | 1.002 | [0.917, 1.094] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.30ms | 166.85ms | 1.000 | [0.980, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.09ms | 166.66ms | 1.000 | [0.980, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 151.90us | 145.83us | 1.057 | [0.982, 1.138] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.124s | 1.123s | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.124s | 1.123s | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 171.25us | 163.64us | 1.003 | [0.800, 1.257] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 984.28ms | 982.18ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 984.10ms | 982.01ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 145.13us | 136.47us | 1.033 | [0.964, 1.108] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.635s | 1.635s | 1.007 | [0.989, 1.026] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.635s | 1.635s | 1.007 | [0.989, 1.026] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 91.56us | 92.05us | 0.949 | [0.828, 1.088] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.16ms | 22.09ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.05ms | 21.98ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 72.77us | 73.61us | 0.982 | [0.687, 1.406] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.96ms | 107.97ms | 1.020 | [0.955, 1.090] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.84ms | 107.83ms | 1.020 | [0.955, 1.090] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 81.02us | 86.81us | 0.916 | [0.712, 1.179] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.46ms | 7.46ms | 1.040 | [0.880, 1.229] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.36ms | 7.36ms | 1.040 | [0.879, 1.231] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 62.44us | 63.14us | 1.030 | [0.849, 1.248] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.27ms | 50.08ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 49.87ms | 49.76ms | 0.999 | [0.987, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 262.39us | 177.40us | 1.470 | [1.427, 1.515] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | total | 41.96ms | 42.01ms | 0.995 | [0.984, 1.006] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.75ms | 41.75ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 126.69us | 127.60us | 0.974 | [0.911, 1.042] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.33ms | 175.30ms | 1.003 | [0.990, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.13ms | 175.11ms | 1.003 | [0.990, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 138.84us | 135.84us | 1.019 | [0.999, 1.039] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.41ms | 148.09ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.25ms | 147.93ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 123.76us | 123.55us | 0.978 | [0.918, 1.043] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 390.41ms | 391.28ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 390.29ms | 391.17ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 81.15us | 91.35us | 0.940 | [0.857, 1.031] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.57ms | 6.60ms | 1.057 | [0.896, 1.246] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.47ms | 6.50ms | 1.058 | [0.895, 1.250] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 60.62us | 60.20us | 0.995 | [0.972, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 106.44ms | 106.83ms | 0.998 | [0.961, 1.037] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 99.79ms | 100.12ms | 0.998 | [0.958, 1.041] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.23ms | 2.30ms | 0.974 | [0.896, 1.059] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 366.26ms | 364.29ms | 0.968 | [0.866, 1.082] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 365.53ms | 363.61ms | 0.968 | [0.865, 1.082] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 275.52us | 229.57us | 1.131 | [0.994, 1.285] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.193s | 1.192s | 1.001 | [0.978, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.193s | 1.191s | 1.001 | [0.979, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 275.24us | 236.55us | 1.152 | [0.762, 1.744] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.799s | 1.799s | 1.022 | [0.963, 1.086] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.798s | 1.799s | 1.022 | [0.963, 1.086] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 424.77us | 351.86us | 1.200 | [1.111, 1.296] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.45ms | 151.97ms | 1.004 | [0.993, 1.016] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.12ms | 147.83ms | 1.005 | [0.993, 1.016] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.20ms | 1.22ms | 0.988 | [0.902, 1.083] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.16ms | 119.80ms | 0.846 | [0.514, 1.392] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.43ms | 119.09ms | 0.845 | [0.513, 1.392] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 245.00us | 219.16us | 1.112 | [1.027, 1.204] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.39ms | 237.47ms | 0.958 | [0.879, 1.044] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 237.96ms | 236.99ms | 0.958 | [0.879, 1.044] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 253.38us | 228.66us | 1.101 | [1.005, 1.206] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.21ms | 268.64ms | 1.036 | [0.958, 1.121] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.72ms | 268.23ms | 1.036 | [0.958, 1.121] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 399.49us | 340.19us | 1.190 | [1.121, 1.263] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 655.52ms | 658.55ms | 1.012 | [0.960, 1.068] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 652.20ms | 654.96ms | 1.013 | [0.960, 1.068] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.35ms | 1.24ms | 1.085 | [1.048, 1.122] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.00ms | 323.79ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.33ms | 314.35ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.58ms | 3.67ms | 0.973 | [0.947, 1.000] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 95.41ms | 97.07ms | 1.013 | [0.246, 4.164] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.13ms | 17.09ms | 1.013 | [0.963, 1.066] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 73.66ms | 70.74ms | 1.080 | [0.029, 40.158] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 14.50ms | 2.21ms | 4.001 | [0.242, 66.141] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.23ms | 1.21ms | 1.429 | [0.391, 5.220] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 12.84ms | 484.14us | 12.592 | [0.342, 463.495] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.532s | 1.530s | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.531s | 1.530s | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 207.22us | 173.83us | 1.202 | [0.839, 1.722] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.79ms | 568.03ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.56ms | 567.80ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 172.65us | 157.56us | 1.061 | [0.770, 1.461] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.033s | 1.002 | [0.987, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.034s | 1.033s | 1.002 | [0.988, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 461.72us | 412.34us | 1.132 | [1.023, 1.252] | faster |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.47ms | 518.14ms | 1.003 | [0.978, 1.028] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 518.90ms | 517.68ms | 1.002 | [0.982, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 383.08us | 290.96us | 1.320 | [0.592, 2.945] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.563s | 1.565s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.562s | 1.564s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 536.72us | 314.63us | 1.715 | [1.652, 1.781] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.80ms | 550.47ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.92ms | 549.82ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 505.93us | 274.26us | 1.837 | [1.748, 1.931] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.026s | 1.026s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.026s | 1.026s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 98.55us | 108.25us | 0.952 | [0.824, 1.100] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.83ms | 502.94ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.70ms | 502.82ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 86.04us | 84.65us | 1.042 | [0.958, 1.133] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.45ms | 819.22ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.33ms | 819.11ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 90.58us | 87.72us | 1.034 | [0.897, 1.192] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.09ms | 345.58ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.00ms | 345.48ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 70.89us | 71.38us | 0.964 | [0.825, 1.127] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.845s | 1.001 | [0.996, 1.006] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.844s | 1.001 | [0.996, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 557.19us | 310.58us | 1.796 | [1.702, 1.895] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.89ms | 331.81ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.82ms | 331.73ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 50.42us | 52.24us | 0.960 | [0.793, 1.162] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 81.08us | 83.39us | 0.958 | [0.864, 1.063] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.155s | 1.156s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.154s | 1.155s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.10ms | 1.12ms | 0.981 | [0.954, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.83ms | 350.96ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 349.40ms | 349.54ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 655.74us | 634.22us | 1.014 | [0.955, 1.076] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.70ms | 496.00ms | 1.001 | [0.978, 1.026] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 492.79ms | 492.38ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.93ms | 1.67ms | 1.153 | [1.126, 1.181] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.92ms | 315.85ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.85ms | 312.02ms | 1.001 | [0.996, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.89ms | 1.68ms | 1.128 | [1.103, 1.153] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.33ms | 251.50ms | 1.009 | [0.827, 1.231] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 253.11ms | 251.29ms | 1.009 | [0.831, 1.224] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 185.92us | 172.30us | 1.067 | [0.798, 1.425] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.20ms | 96.54ms | 1.013 | [0.983, 1.044] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 97.97ms | 96.33ms | 1.013 | [0.983, 1.044] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 175.93us | 150.44us | 1.129 | [1.037, 1.229] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.064s | 1.062s | 1.002 | [0.887, 1.131] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.064s | 1.062s | 1.002 | [0.887, 1.132] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 189.48us | 169.29us | 1.107 | [0.971, 1.262] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 208.39ms | 205.76ms | 1.021 | [0.994, 1.049] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 208.18ms | 205.56ms | 1.021 | [0.994, 1.049] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 164.20us | 151.62us | 1.073 | [0.359, 3.210] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.46ms | 619.41ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.88ms | 617.83ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 289.14us | 173.90us | 1.547 | [1.062, 2.256] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.07ms | 72.26ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.95ms | 72.11ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 76.20us | 74.38us | 0.955 | [0.821, 1.112] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.18ms | 177.43ms | 0.990 | [0.902, 1.085] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.04ms | 177.26ms | 0.990 | [0.903, 1.085] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 65.86us | 68.09us | 0.982 | [0.845, 1.142] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.38ms | 139.86ms | 1.006 | [0.978, 1.035] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 132.08ms | 130.99ms | 1.009 | [0.985, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 117.82us | 117.33us | 1.011 | [0.972, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 173.51ms | 163.37ms | 1.065 | [1.057, 1.074] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 41.62us | 45.75us | 0.935 | [0.825, 1.060] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 169.82ms | 160.06ms | 1.064 | [1.056, 1.073] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 28.70ms | 21.36ms | 1.347 | [1.335, 1.359] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 97.45ms | 95.15ms | 1.015 | [0.991, 1.040] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 36.32us | 43.37us | 0.848 | [0.814, 0.883] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 93.84ms | 91.87ms | 1.013 | [0.988, 1.039] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.66ms | 4.66ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 85.38ms | 80.02ms | 1.071 | [1.061, 1.081] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 30.52us | 35.27us | 0.851 | [0.776, 0.933] | SLOWER |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 83.94ms | 78.68ms | 1.071 | [1.061, 1.081] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 15.44ms | 10.63ms | 1.454 | [1.446, 1.463] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 262.01ms | 255.42ms | 1.034 | [1.014, 1.054] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 43.58us | 48.26us | 0.909 | [0.852, 0.970] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 256.83ms | 249.94ms | 1.036 | [1.016, 1.056] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 43.86ms | 36.43ms | 1.202 | [1.189, 1.216] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.53ms | 334.09ms | 1.004 | [1.000, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 33.87us | 39.53us | 0.856 | [0.809, 0.907] | SLOWER |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.75ms | 332.09ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 457.32us | 532.33us | 0.860 | [0.820, 0.901] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.08ms | 69.24ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 22.00us | 28.63us | 0.771 | [0.734, 0.809] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.85ms | 69.00ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.02ms | 2.91ms | 1.039 | [1.019, 1.059] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 176.12ms | 171.58ms | 1.029 | [1.005, 1.054] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.78us | 39.53us | 0.883 | [0.679, 1.150] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 147.42ms | 142.97ms | 1.035 | [1.011, 1.060] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 12.15ms | 8.61ms | 1.414 | [1.382, 1.448] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.01ms | 125.42ms | 1.031 | [0.978, 1.086] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 36.18us | 43.16us | 0.782 | [0.640, 0.955] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.01ms | 122.66ms | 1.030 | [0.976, 1.086] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.14ms | 3.17ms | 0.986 | [0.963, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.81ms | 57.86ms | 1.017 | [0.992, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 86.81us | 86.25us | 1.011 | [0.972, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.29ms | 52.44ms | 1.018 | [0.987, 1.050] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 256.32us | 234.18us | 1.071 | [0.985, 1.164] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.32ms | 161.66ms | 3.280 | [3.268, 3.293] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 22.00us | 29.05us | 0.785 | [0.678, 0.909] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.27ms | 161.60ms | 3.281 | [3.269, 3.294] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 58.88us | 113.56us | 0.542 | [0.465, 0.632] | SLOWER |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.62ms | 107.37ms | 5.098 | [5.079, 5.117] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 29.54us | 30.10us | 0.956 | [0.904, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.47ms | 107.22ms | 5.105 | [5.086, 5.124] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 601.12us | 570.74us | 1.028 | [0.983, 1.075] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 189.73ms | 179.57ms | 1.052 | [1.036, 1.069] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.60us | 39.11us | 1.015 | [0.772, 1.335] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 160.45ms | 151.06ms | 1.059 | [1.043, 1.076] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 12.18ms | 8.38ms | 1.441 | [1.398, 1.486] | faster |

Sum of medians (total, common cases, group suite): A = 35.308s, B = 35.272s, saved = 36.03ms (1.001x)
Sum of medians (total, common cases, group expensive/): A = 15.687s, B = 15.674s, saved = 13.09ms (1.001x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.011s, B = 1.009s, saved = 2.13ms (1.002x)
Sum of medians (total, common cases, group refine/): A = 1.023s, B = 997.29ms, saved = 25.67ms (1.026x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.635s, B = 803.46ms, saved = 831.15ms (2.034x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 99.1 MiB | 95.0 MiB | 0.958 | 18.5% / 16.3% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.3 MiB | 12.9 MiB | 0.973 | 1.4% / 1.5% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 12.9 MiB | 0.977 | 2.5% / 1.4% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.4 MiB | 12.9 MiB | 0.963 | 3.4% / 1.0% | MEM- |
| quad/sg/equi-exp/b1/d10/L7 | 13.8 MiB | 13.9 MiB | 1.006 | 2.1% / 2.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.2 MiB | 1.003 | 1.3% / 1.7% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.1 MiB | 0.998 | 1.3% / 1.0% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.3 MiB | 13.1 MiB | 0.980 | 2.8% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 176.5 MiB | 176.8 MiB | 1.002 | 13.2% / 13.4% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.5 MiB | 15.5 MiB | 1.003 | 5.5% / 5.0% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.3 MiB | 13.0 MiB | 0.974 | 1.3% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.3 MiB | 13.0 MiB | 0.978 | 1.7% / 1.4% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.5 MiB | 12.8 MiB | 0.954 | 2.0% / 1.2% | MEM- |
| quad/dsg/equi-exp/b0/d3/L16 | 45.6 MiB | 45.9 MiB | 1.007 | 1.1% / 3.4% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.7 MiB | 20.0 MiB | 1.015 | 3.0% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.4 MiB | 29.1 MiB | 0.992 | 2.9% / 3.5% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.3 MiB | 27.4 MiB | 1.003 | 4.7% / 6.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 50.6 MiB | 1.000 | 0.4% / 0.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.0 MiB | 81.1 MiB | 1.001 | 0.2% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.7 MiB | 20.3 MiB | 1.035 | 1.7% / 2.3% | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.8 MiB | 29.1 MiB | 1.011 | 3.9% / 2.9% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 29.1 MiB | 28.5 MiB | 0.979 | 6.7% / 4.5% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 15.1 MiB | 15.2 MiB | 1.004 | 2.6% / 3.4% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.8 MiB | 1.000 | 1.6% / 1.2% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 0.998 | 1.6% / 1.4% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.7 MiB | 0.999 | 2.0% / 2.2% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.7 MiB | 12.8 MiB | 1.002 | 4.1% / 3.1% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.8 MiB | 12.8 MiB | 0.998 | 2.1% / 1.4% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.7 MiB | 12.8 MiB | 1.006 | 2.5% / 1.0% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.8 MiB | 1.005 | 2.7% / 2.0% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 15.9 MiB | 0.987 | 3.5% / 5.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 0.999 | 1.6% / 1.0% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 1.003 | 1.3% / 2.2% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 12.9 MiB | 0.998 | 1.8% / 0.7% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 1.002 | 3.3% / 2.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.8 MiB | 1.003 | 1.8% / 0.5% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.7 MiB | 21.4 MiB | 0.986 | 7.0% / 8.3% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.1 MiB | 0.965 | 2.0% / 1.4% | MEM- |
| interplin/sg/equi/b1/d8/L5/p256 | 13.3 MiB | 12.9 MiB | 0.964 | 1.6% / 2.1% | MEM- |
| interplin/sg/equi/b1/d10/L5/p32 | 13.2 MiB | 12.9 MiB | 0.978 | 2.1% / 1.1% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.9 MiB | 18.9 MiB | 0.999 | 3.1% / 4.8% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.0 MiB | 0.962 | 1.2% / 3.6% | MEM- |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.4 MiB | 12.5 MiB | 0.932 | 2.2% / 1.9% | MEM- |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.3 MiB | 16.2 MiB | 0.994 | 3.4% / 2.2% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.8 MiB | 13.2 MiB | 0.954 | 1.7% / 0.9% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.0 MiB | 14.7 MiB | 0.984 | 1.4% / 2.8% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.3 MiB | 0.992 | 0.7% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.3 MiB | 13.1 MiB | 0.986 | 1.2% / 2.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.3 MiB | 12.8 MiB | 0.967 | 3.0% / 1.2% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.6 MiB | 13.0 MiB | 0.951 | 2.0% / 1.1% | MEM- |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.0 MiB | 0.961 | 1.6% / 1.9% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.7 MiB | 13.2 MiB | 0.964 | 1.0% / 2.1% | MEM- |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.1 MiB | 0.996 | 1.9% / 0.7% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.1 MiB | 0.999 | 0.3% / 1.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 0.998 | 1.1% / 2.4% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 1.002 | 1.8% / 1.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.8 MiB | 1.013 | 2.9% / 2.4% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.8 MiB | 1.002 | 0.5% / 2.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.2 MiB | 13.1 MiB | 0.995 | 1.1% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.9 MiB | 12.7 MiB | 0.988 | 1.0% / 2.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.000 | 1.2% / 2.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.9 MiB | 13.9 MiB | 0.999 | 1.1% / 2.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.1 MiB | 0.998 | 1.1% / 1.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.7 MiB | 0.997 | 1.1% / 1.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 13.9 MiB | 0.988 | 1.3% / 0.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 12.7 MiB | 0.954 | 0.6% / 1.0% | MEM- |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.4 MiB | 13.0 MiB | 0.972 | 3.3% / 2.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 12.7 MiB | 0.954 | 2.0% / 1.6% | MEM- |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.1 MiB | 13.9 MiB | 0.985 | 4.2% / 2.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.0 MiB | 21.2 MiB | 1.008 | 1.8% / 2.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 14.1 MiB | 1.005 | 3.7% / 1.9% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.3 MiB | 14.2 MiB | 0.998 | 5.6% / 3.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.9 MiB | 60.0 MiB | 1.002 | 0.4% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 33.8 MiB | 0.959 | 0.8% / 0.6% | MEM- |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 33.5 MiB | 0.950 | 0.7% / 0.7% | MEM- |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.0 MiB | 0.992 | 0.4% / 0.6% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.5 MiB | 46.2 MiB | 0.994 | 0.3% / 0.2% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.3 MiB | 38.5 MiB | 1.004 | 0.6% / 0.6% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.5 MiB | 1.008 | 0.7% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.2 MiB | 194.1 MiB | 0.999 | 0.2% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 29.4 MiB | 0.944 | 0.6% / 0.5% | MEM- |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.7 MiB | 0.995 | 0.9% / 1.1% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 13.0 MiB | 1.014 | 1.3% / 1.8% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 15.1 MiB | 1.048 | 2.3% / 3.4% | MEM+ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.7 MiB | 204.3 MiB | 0.998 | 0.6% / 0.3% | ~ |

Peak memory (common cases): geomean B/A = 0.989; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.4 MiB -> 15.1 MiB (1.048x); 2 MEM+, 16 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.1%, 0.1%, 0.1%
Round durations (s): 239, 236, 236, 236, 236 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1182s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

A/B `e2e`: A=`baseline` B=`rp-8`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 718.93ms | 255.48ms | 2.793 | [2.503, 3.116] | faster |
| quad/sg/equi-exp/b0/d2/L20 | operator | 681.49ms | 238.30ms | 2.819 | [2.523, 3.149] | faster |
| quad/sg/equi-exp/b0/d2/L20 | generation | 32.29ms | 15.78ms | 1.958 | [1.754, 2.186] | faster |
| quad/sg/equi-exp/b0/d5/L10 | total | 705.65ms | 244.05ms | 2.875 | [2.814, 2.937] | faster |
| quad/sg/equi-exp/b0/d5/L10 | operator | 702.99ms | 243.66ms | 2.869 | [2.809, 2.929] | faster |
| quad/sg/equi-exp/b0/d5/L10 | generation | 2.13ms | 335.94us | 5.835 | [4.217, 8.075] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 1.630s | 494.13ms | 3.298 | [3.264, 3.332] | faster |
| quad/sg/equi-exp/b0/d7/L7 | operator | 1.627s | 493.69ms | 3.296 | [3.262, 3.330] | faster |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.91ms | 350.11us | 5.591 | [5.283, 5.917] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 3.312s | 906.14ms | 3.668 | [3.638, 3.698] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 3.307s | 905.94ms | 3.665 | [3.634, 3.695] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 3.85ms | 170.27us | 19.384 | [13.142, 28.590] | faster |
| quad/sg/equi-exp/b1/d10/L7 | total | 1.112s | 243.87ms | 4.581 | [4.498, 4.665] | faster |
| quad/sg/equi-exp/b1/d10/L7 | operator | 1.103s | 241.80ms | 4.582 | [4.498, 4.668] | faster |
| quad/sg/equi-exp/b1/d10/L7 | generation | 5.74ms | 1.71ms | 3.208 | [2.652, 3.879] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 2.386s | 492.59ms | 4.780 | [4.598, 4.970] | faster |
| quad/sg/equi-exp/b1/d15/L6 | operator | 2.360s | 487.74ms | 4.777 | [4.591, 4.970] | faster |
| quad/sg/equi-exp/b1/d15/L6 | generation | 16.28ms | 3.59ms | 4.480 | [3.999, 5.019] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 1.112s | 209.52ms | 5.310 | [5.243, 5.379] | faster |
| quad/sg/equi-exp/b1/d20/L5 | operator | 1.084s | 203.29ms | 5.323 | [5.277, 5.369] | faster |
| quad/sg/equi-exp/b1/d20/L5 | generation | 21.36ms | 4.52ms | 4.374 | [3.237, 5.911] | faster |
| quad/sg/equi-sin/b0/d7/L7 | total | 3.531s | 2.388s | 1.477 | [1.465, 1.489] | faster |
| quad/sg/equi-sin/b0/d7/L7 | operator | 3.528s | 2.388s | 1.476 | [1.465, 1.489] | faster |
| quad/sg/equi-sin/b0/d7/L7 | generation | 2.00ms | 373.93us | 5.176 | [4.659, 5.750] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 1.385s | 435.16ms | 3.204 | [2.960, 3.468] | faster |
| quad/sg/cc-uq/b0/d2/L20 | operator | 1.301s | 375.75ms | 3.430 | [3.178, 3.703] | faster |
| quad/sg/cc-uq/b0/d2/L20 | generation | 79.32ms | 55.90ms | 1.421 | [1.230, 1.642] | faster |
| quad/sg/cc-uq/b0/d3/L14 | total | 176.50ms | 71.57ms | 2.470 | [2.417, 2.523] | faster |
| quad/sg/cc-uq/b0/d3/L14 | operator | 174.27ms | 70.64ms | 2.477 | [2.426, 2.529] | faster |
| quad/sg/cc-uq/b0/d3/L14 | generation | 2.11ms | 1.04ms | 1.974 | [1.619, 2.405] | faster |
| quad/sg/cc-uq/b0/d5/L10 | total | 778.65ms | 315.88ms | 2.464 | [2.455, 2.473] | faster |
| quad/sg/cc-uq/b0/d5/L10 | operator | 775.61ms | 315.48ms | 2.458 | [2.449, 2.467] | faster |
| quad/sg/cc-uq/b0/d5/L10 | generation | 2.38ms | 370.16us | 6.047 | [5.556, 6.581] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 1.813s | 694.32ms | 2.611 | [2.598, 2.624] | faster |
| quad/sg/cc-uq/b0/d7/L7 | operator | 1.811s | 693.84ms | 2.609 | [2.596, 2.622] | faster |
| quad/sg/cc-uq/b0/d7/L7 | generation | 2.02ms | 376.23us | 5.476 | [5.078, 5.904] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 3.626s | 1.310s | 2.770 | [2.740, 2.799] | faster |
| quad/sg/cc-uq/b0/d10/L4 | operator | 3.624s | 1.309s | 2.767 | [2.738, 2.796] | faster |
| quad/sg/cc-uq/b0/d10/L4 | generation | 3.84ms | 186.47us | 18.207 | [12.636, 26.232] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | total | 107.10ms | 83.14ms | 1.287 | [1.279, 1.295] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 105.75ms | 79.91ms | 1.322 | [1.311, 1.332] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 1.03ms | 649.38us | 1.600 | [1.308, 1.958] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | total | 223.56ms | 185.57ms | 1.205 | [1.199, 1.211] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 220.66ms | 184.81ms | 1.194 | [1.189, 1.198] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 1.66ms | 442.23us | 3.649 | [2.828, 4.707] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.229s | 1.081s | 1.138 | [1.134, 1.142] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.221s | 1.079s | 1.132 | [1.128, 1.137] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 3.67ms | 1.15ms | 3.247 | [2.911, 3.621] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.665s | 5.195s | 1.091 | [1.087, 1.095] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.655s | 5.194s | 1.090 | [1.086, 1.094] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 4.88ms | 1.26ms | 3.510 | [2.643, 4.660] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | total | 3.960s | 1.128s | 3.511 | [3.497, 3.526] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 3.892s | 1.109s | 3.509 | [3.496, 3.522] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 41.39ms | 11.12ms | 3.724 | [3.191, 4.347] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 6.758s | 1.081s | 6.250 | [6.227, 6.274] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 6.657s | 1.048s | 6.350 | [6.326, 6.374] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 60.90ms | 20.12ms | 3.121 | [2.809, 3.467] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 269.73ms | 226.74ms | 1.193 | [1.181, 1.205] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 265.85ms | 226.11ms | 1.176 | [1.171, 1.181] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 2.81ms | 526.81us | 5.959 | [3.687, 9.631] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.519s | 1.385s | 1.098 | [1.094, 1.102] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.510s | 1.383s | 1.092 | [1.088, 1.096] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 4.87ms | 1.13ms | 4.276 | [3.526, 5.186] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.983s | 6.685s | 1.047 | [1.038, 1.057] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.973s | 6.683s | 1.046 | [1.037, 1.055] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 4.69ms | 1.85ms | 2.923 | [1.880, 4.543] | faster |
| interp/sg/cc/b0/d2/L12/p64 | total | 234.37ms | 82.99ms | 2.828 | [2.776, 2.881] | faster |
| interp/sg/cc/b0/d2/L12/p64 | operator | 233.99ms | 82.58ms | 2.836 | [2.784, 2.888] | faster |
| interp/sg/cc/b0/d2/L12/p64 | generation | 210.43us | 264.28us | 0.736 | [0.540, 1.002] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 307.52ms | 166.72ms | 1.840 | [1.803, 1.878] | faster |
| interp/sg/cc/b0/d3/L9/p64 | operator | 307.37ms | 166.52ms | 1.841 | [1.804, 1.879] | faster |
| interp/sg/cc/b0/d3/L9/p64 | generation | 79.06us | 147.30us | 0.547 | [0.505, 0.593] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.744s | 1.106s | 1.571 | [1.551, 1.591] | faster |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.744s | 1.105s | 1.571 | [1.551, 1.591] | faster |
| interp/sg/cc/b0/d5/L6/p64 | generation | 123.41us | 173.41us | 0.718 | [0.572, 0.900] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | total | 1.470s | 971.92ms | 1.513 | [1.494, 1.533] | faster |
| interp/sg/cc/b0/d7/L4/p16 | operator | 1.470s | 971.74ms | 1.513 | [1.494, 1.533] | faster |
| interp/sg/cc/b0/d7/L4/p16 | generation | 79.06us | 139.89us | 0.586 | [0.540, 0.636] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | total | 2.243s | 1.614s | 1.387 | [1.374, 1.401] | faster |
| interp/sg/cc/b0/d10/L2/p8 | operator | 2.243s | 1.614s | 1.388 | [1.374, 1.402] | faster |
| interp/sg/cc/b0/d10/L2/p8 | generation | 40.51us | 92.96us | 0.420 | [0.381, 0.462] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 187.12ms | 22.26ms | 8.343 | [8.171, 8.519] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 187.03ms | 22.15ms | 8.380 | [8.206, 8.556] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 31.92us | 72.50us | 0.448 | [0.313, 0.641] | SLOWER |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 365.05ms | 106.13ms | 3.434 | [3.389, 3.479] | faster |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 364.93ms | 106.00ms | 3.437 | [3.392, 3.482] | faster |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 40.16us | 82.90us | 0.480 | [0.373, 0.618] | SLOWER |
| interp/sg/equi/b0/d3/L5/p64 | total | 53.04ms | 7.51ms | 7.108 | [6.680, 7.563] | faster |
| interp/sg/equi/b0/d3/L5/p64 | operator | 52.98ms | 7.41ms | 7.196 | [6.761, 7.659] | faster |
| interp/sg/equi/b0/d3/L5/p64 | generation | 21.58us | 66.28us | 0.317 | [0.272, 0.369] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 111.43ms | 106.06ms | 1.038 | [1.000, 1.078] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 105.37ms | 99.33ms | 1.046 | [1.004, 1.090] | faster |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 1.76ms | 2.37ms | 0.737 | [0.656, 0.827] | SLOWER |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 503.06ms | 361.86ms | 1.392 | [1.357, 1.428] | faster |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 499.93ms | 361.17ms | 1.386 | [1.350, 1.423] | faster |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 2.34ms | 238.72us | 10.560 | [8.040, 13.870] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.673s | 1.194s | 1.407 | [1.375, 1.439] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.671s | 1.194s | 1.405 | [1.374, 1.436] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.25ms | 229.85us | 11.005 | [7.273, 16.652] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | total | 2.674s | 1.807s | 1.484 | [1.454, 1.515] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 2.671s | 1.806s | 1.483 | [1.453, 1.514] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.80ms | 340.54us | 5.080 | [4.547, 5.675] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 2.238s | 659.73ms | 3.384 | [3.208, 3.569] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 2.233s | 656.12ms | 3.394 | [3.217, 3.581] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 4.63ms | 1.22ms | 3.777 | [3.692, 3.865] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 3.252s | 328.75ms | 9.933 | [9.682, 10.189] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 1.873s | 319.21ms | 5.932 | [5.646, 6.232] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 1.374s | 3.67ms | 375.177 | [364.806, 385.842] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 1.884s | 100.59ms | 18.852 | [18.038, 19.702] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 99.47ms | 17.24ms | 5.754 | [5.470, 6.053] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.785s | 77.76ms | 23.214 | [21.920, 24.585] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 1.900s | 4.10ms | 150.088 | [12.236, 1841.027] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 9.77ms | 1.24ms | 7.404 | [5.560, 9.859] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 1.889s | 470.03us | 489.365 | [11.418, 20974.256] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | total | (not in A) | 50.16ms | - | - | new case |
| interp/dsg/cc/b0/d3/L9/p64 | total | (not in A) | 42.18ms | - | - | new case |
| interp/dsg/cc/b0/d5/L6/p64 | total | (not in A) | 173.86ms | - | - | new case |
| interp/dsg/cc/b0/d7/L4/p16 | total | (not in A) | 148.64ms | - | - | new case |
| interp/dsg/cc/b0/d10/L2/p8 | total | (not in A) | 391.65ms | - | - | new case |
| interp/dsg/equi/b0/d3/L5/p64 | total | (not in A) | 6.61ms | - | - | new case |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | (not in A) | 152.65ms | - | - | new case |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | (not in A) | 119.66ms | - | - | new case |
| interplin/dsg/equi/b1/d8/L5/p256 | total | (not in A) | 235.97ms | - | - | new case |
| interplin/dsg/equi/b1/d10/L5/p32 | total | (not in A) | 269.52ms | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | (not in A) | 1.531s | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | (not in A) | 567.78ms | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | (not in A) | 1.033s | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | (not in A) | 517.55ms | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | (not in A) | 1.563s | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | (not in A) | 550.66ms | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | (not in A) | 1.027s | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | (not in A) | 502.84ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | (not in A) | 819.61ms | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | (not in A) | 345.33ms | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | (not in A) | 1.848s | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | (not in A) | 331.89ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | (not in A) | 1.105s | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | (not in A) | 1.157s | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | (not in A) | 348.71ms | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | (not in A) | 497.35ms | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | (not in A) | 315.96ms | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | (not in A) | 251.68ms | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | (not in A) | 96.54ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | (not in A) | 1.063s | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | (not in A) | 205.80ms | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | (not in A) | 620.39ms | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | (not in A) | 72.10ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | (not in A) | 177.23ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | (not in A) | 139.75ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | (not in A) | 160.75ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | (not in A) | 93.06ms | - | - | new case |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | (not in A) | 79.91ms | - | - | new case |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | (not in A) | 252.47ms | - | - | new case |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | (not in A) | 335.39ms | - | - | new case |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | (not in A) | 69.15ms | - | - | new case |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | (not in A) | 169.79ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | (not in A) | 123.78ms | - | - | new case |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | (not in A) | 58.17ms | - | - | new case |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | (not in A) | 161.87ms | - | - | new case |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | (not in A) | 107.60ms | - | - | new case |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | (not in A) | 180.03ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | (not in A) | 237.76ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | (not in A) | 210.56ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | (not in A) | 194.75ms | - | - | new case |

Sum of medians (total, common cases): A = 69.842s, B = 33.752s, saved = 36.090s (2.069x)
Result sanity (rel. error vs exact): worst growth in `interp/sg/cc/b0/d3/L9/p64`: A 1.36e-15 -> B 6.33e-15 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 363.6 MiB | 100.4 MiB | 0.276 | 0.1% / 12.8% | MEM- |
| quad/sg/equi-exp/b0/d5/L10 | 15.3 MiB | 13.0 MiB | 0.848 | 3.1% / 1.4% | MEM- |
| quad/sg/equi-exp/b0/d7/L7 | 14.4 MiB | 13.0 MiB | 0.907 | 4.7% / 0.7% | MEM- |
| quad/sg/equi-exp/b0/d10/L4 | 12.7 MiB | 12.9 MiB | 1.012 | 3.1% / 1.3% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 26.0 MiB | 13.9 MiB | 0.537 | 2.9% / 1.3% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 53.4 MiB | 16.2 MiB | 0.304 | 4.4% / 1.1% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 59.5 MiB | 17.2 MiB | 0.289 | 13.3% / 0.5% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 14.5 MiB | 13.1 MiB | 0.905 | 1.8% / 1.8% | MEM- |
| quad/sg/cc-uq/b0/d2/L20 | 831.3 MiB | 170.5 MiB | 0.205 | 10.3% / 9.0% | MEM- |
| quad/sg/cc-uq/b0/d3/L14 | 37.8 MiB | 15.4 MiB | 0.407 | 2.7% / 4.3% | MEM- |
| quad/sg/cc-uq/b0/d5/L10 | 17.3 MiB | 13.1 MiB | 0.758 | 3.4% / 1.7% | MEM- |
| quad/sg/cc-uq/b0/d7/L7 | 14.8 MiB | 13.0 MiB | 0.877 | 1.1% / 1.9% | MEM- |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 12.9 MiB | 0.998 | 3.0% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 62.0 MiB | 45.6 MiB | 0.736 | 1.2% / 3.0% | MEM- |
| quad/dsg/equi-exp/b0/d5/L12 | 24.3 MiB | 20.0 MiB | 0.823 | 2.8% / 4.3% | MEM- |
| quad/dsg/equi-exp/b0/d7/L10 | 37.5 MiB | 28.9 MiB | 0.773 | 2.4% / 3.1% | MEM- |
| quad/dsg/equi-exp/b0/d10/L7 | 36.8 MiB | 26.4 MiB | 0.717 | 2.5% / 3.6% | MEM- |
| quad/dsg/equi-exp/b1/d15/L7 | 232.4 MiB | 34.3 MiB | 0.148 | 2.4% / 0.4% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 330.8 MiB | 52.5 MiB | 0.159 | 1.4% / 0.4% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 24.3 MiB | 20.3 MiB | 0.833 | 4.2% / 6.9% | MEM- |
| quad/dsg/cc-uq/b0/d7/L10 | 37.4 MiB | 28.6 MiB | 0.765 | 3.9% / 2.7% | MEM- |
| quad/dsg/cc-uq/b0/d10/L7 | 37.2 MiB | 26.5 MiB | 0.713 | 6.0% / 6.5% | MEM- |
| interp/sg/cc/b0/d2/L12/p64 | 14.9 MiB | 14.7 MiB | 0.984 | 4.0% / 5.3% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.0 MiB | 12.8 MiB | 1.069 | 2.9% / 2.3% | MEM+ |
| interp/sg/cc/b0/d5/L6/p64 | 12.0 MiB | 12.9 MiB | 1.076 | 2.1% / 1.0% | MEM+ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.8 MiB | 1.002 | 1.4% / 1.5% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 24.8 MiB | 12.8 MiB | 0.518 | 5.3% / 1.1% | MEM- |
| interp/sg/cheb1/b0/d3/L6/p64 | 11.9 MiB | 12.9 MiB | 1.082 | 1.5% / 1.1% | MEM+ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.0 MiB | 12.8 MiB | 1.070 | 1.3% / 1.6% | MEM+ |
| interp/sg/equi/b0/d3/L5/p64 | 11.9 MiB | 12.9 MiB | 1.086 | 3.6% / 0.8% | MEM+ |
| interplin/sg/equi/b1/d2/L16/p16384 | 19.5 MiB | 21.5 MiB | 1.103 | 2.5% / 5.9% | MEM+ |
| interplin/sg/equi/b1/d5/L8/p1024 | 12.9 MiB | 13.1 MiB | 1.017 | 0.9% / 3.0% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.8 MiB | 12.9 MiB | 1.009 | 3.7% / 4.7% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 13.1 MiB | 0.997 | 5.3% / 2.5% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 16.1 MiB | 13.3 MiB | 0.826 | 2.4% / 3.0% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 17.5 MiB | 14.9 MiB | 0.850 | 1.8% / 1.6% | MEM- |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.8 MiB | 13.4 MiB | 1.049 | 4.0% / 3.0% | MEM+ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.1 MiB | 13.4 MiB | 1.110 | 2.3% / 1.2% | MEM+ |
| interp/dsg/cc/b0/d2/L12/p64 | (not in A) | 15.7 MiB | - | - | new case |
| interp/dsg/cc/b0/d3/L9/p64 | (not in A) | 13.0 MiB | - | - | new case |
| interp/dsg/cc/b0/d5/L6/p64 | (not in A) | 13.0 MiB | - | - | new case |
| interp/dsg/cc/b0/d7/L4/p16 | (not in A) | 12.9 MiB | - | - | new case |
| interp/dsg/cc/b0/d10/L2/p8 | (not in A) | 12.9 MiB | - | - | new case |
| interp/dsg/equi/b0/d3/L5/p64 | (not in A) | 12.6 MiB | - | - | new case |
| interplin/dsg/equi/b1/d2/L16/p16384 | (not in A) | 18.9 MiB | - | - | new case |
| interplin/dsg/equi/b1/d5/L8/p1024 | (not in A) | 13.2 MiB | - | - | new case |
| interplin/dsg/equi/b1/d8/L5/p256 | (not in A) | 12.7 MiB | - | - | new case |
| interplin/dsg/equi/b1/d10/L5/p32 | (not in A) | 16.5 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | (not in A) | 12.9 MiB | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | (not in A) | 13.1 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | (not in A) | 13.1 MiB | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | (not in A) | 13.1 MiB | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | (not in A) | 13.2 MiB | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | (not in A) | 13.1 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | (not in A) | 13.2 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | (not in A) | 12.8 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | (not in A) | 12.8 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | (not in A) | 13.9 MiB | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | (not in A) | 14.5 MiB | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | (not in A) | 13.8 MiB | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | (not in A) | 13.9 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | (not in A) | 13.0 MiB | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | (not in A) | 13.0 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | (not in A) | 12.9 MiB | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | (not in A) | 13.9 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | (not in A) | 21.3 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | (not in A) | 14.0 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | (not in A) | 14.1 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | (not in A) | 60.2 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | (not in A) | 33.8 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | (not in A) | 33.6 MiB | - | - | new case |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | (not in A) | 22.1 MiB | - | - | new case |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | (not in A) | 46.3 MiB | - | - | new case |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | (not in A) | 38.6 MiB | - | - | new case |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | (not in A) | 14.5 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | (not in A) | 193.9 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | (not in A) | 29.5 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | (not in A) | 41.9 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | (not in A) | 13.2 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | (not in A) | 15.2 MiB | - | - | new case |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | (not in A) | 204.0 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | (not in A) | 46.9 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | (not in A) | 196.8 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | (not in A) | 13.2 MiB | - | - | new case |

Peak memory (common cases): geomean B/A = 0.699; largest B/A: `mivec/sg/cc-exp/b1/d20/S7/n300` 12.1 MiB -> 13.4 MiB (1.110x); 8 MEM+, 23 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.0 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.4%, 0.1%, 0.1%
Round durations (s): 264, 263, 263, 263, 263 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1315s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

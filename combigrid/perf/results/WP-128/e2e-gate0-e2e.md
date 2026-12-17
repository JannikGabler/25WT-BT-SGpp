A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.19ms | 255.93ms | 0.995 | [0.892, 1.110] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 236.82ms | 237.78ms | 1.003 | [0.898, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.61ms | 15.47ms | 1.005 | [0.895, 1.130] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.54ms | 243.30ms | 1.004 | [0.992, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.13ms | 242.91ms | 1.004 | [0.993, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 376.79us | 325.74us | 1.106 | [0.923, 1.325] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.01ms | 491.58ms | 1.005 | [0.994, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.49ms | 491.13ms | 1.004 | [0.994, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 438.25us | 357.38us | 1.234 | [1.166, 1.306] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 893.80ms | 892.47ms | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 893.54ms | 892.23ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 207.99us | 187.10us | 1.099 | [0.923, 1.309] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.82ms | 239.83ms | 1.004 | [0.999, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.75ms | 237.78ms | 1.003 | [0.995, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.76ms | 1.70ms | 1.016 | [0.840, 1.229] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.80ms | 486.80ms | 1.014 | [0.973, 1.057] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.92ms | 481.97ms | 1.015 | [0.973, 1.058] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.62ms | 3.60ms | 1.003 | [0.895, 1.123] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.56ms | 207.61ms | 0.998 | [0.985, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.42ms | 201.49ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.56ms | 4.53ms | 1.005 | [0.744, 1.359] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.383s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 458.58us | 370.23us | 1.232 | [1.109, 1.369] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 433.49ms | 458.24ms | 0.956 | [0.907, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 379.16ms | 407.17ms | 0.947 | [0.900, 0.996] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.98ms | 51.06ms | 1.039 | [0.899, 1.200] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.71ms | 71.56ms | 0.984 | [0.934, 1.036] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.65ms | 70.45ms | 0.996 | [0.978, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.08ms | 1.09ms | 0.712 | [0.284, 1.788] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.18ms | 317.54ms | 1.005 | [1.001, 1.008] | faster |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.62ms | 317.12ms | 1.004 | [1.000, 1.008] | faster |
| quad/sg/cc-uq/b0/d5/L10 | generation | 468.07us | 357.17us | 1.306 | [1.209, 1.411] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 694.78ms | 693.21ms | 1.005 | [0.991, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 694.23ms | 692.76ms | 1.004 | [0.991, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 449.15us | 352.28us | 1.282 | [1.189, 1.383] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.305s | 1.305s | 0.999 | [0.992, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.305s | 1.304s | 0.999 | [0.992, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 213.15us | 188.08us | 1.127 | [0.848, 1.497] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 80.66ms | 79.99ms | 1.001 | [0.988, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 77.70ms | 77.48ms | 0.997 | [0.988, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 570.53us | 321.55us | 1.368 | [0.721, 2.595] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 186.09ms | 185.63ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 185.21ms | 184.87ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 528.00us | 434.90us | 1.202 | [0.932, 1.551] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.075s | 1.076s | 1.002 | [0.993, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.073s | 1.074s | 1.002 | [0.993, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.11ms | 1.10ms | 0.992 | [0.925, 1.064] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.141s | 5.137s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.138s | 5.135s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.23ms | 1.09ms | 1.296 | [0.665, 2.526] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.131s | 1.127s | 1.002 | [0.999, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.116s | 1.113s | 1.003 | [0.999, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.79ms | 6.10ms | 0.924 | [0.792, 1.079] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.111s | 1.109s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.083s | 1.082s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.52ms | 13.29ms | 1.000 | [0.963, 1.038] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 230.53ms | 230.08ms | 1.002 | [0.991, 1.014] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 229.49ms | 229.19ms | 1.002 | [0.990, 1.013] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 684.51us | 533.51us | 1.295 | [1.205, 1.392] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.393s | 1.392s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.391s | 1.390s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.35ms | 1.35ms | 1.075 | [0.904, 1.278] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.675s | 6.683s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.673s | 6.680s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.21ms | 1.20ms | 1.077 | [0.704, 1.646] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.48ms | 83.54ms | 1.000 | [0.981, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.10ms | 83.23ms | 0.999 | [0.981, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 269.52us | 276.50us | 0.978 | [0.896, 1.068] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.54ms | 166.77ms | 1.004 | [0.983, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.34ms | 166.58ms | 1.004 | [0.983, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 154.28us | 133.47us | 1.156 | [1.074, 1.245] | faster |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.120s | 1.121s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.120s | 1.120s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 174.60us | 154.28us | 1.101 | [0.878, 1.381] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 984.93ms | 984.63ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 984.75ms | 984.45ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 144.22us | 142.13us | 1.019 | [0.934, 1.111] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.629s | 1.629s | 0.997 | [0.991, 1.003] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.629s | 1.629s | 0.997 | [0.991, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 94.91us | 93.45us | 0.619 | [0.158, 2.423] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.20ms | 22.13ms | 1.004 | [0.980, 1.030] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.09ms | 22.02ms | 1.005 | [0.980, 1.030] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 72.64us | 73.12us | 0.980 | [0.685, 1.403] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.05ms | 107.92ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.92ms | 107.80ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 82.48us | 81.16us | 0.978 | [0.760, 1.258] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.46ms | 7.45ms | 0.973 | [0.898, 1.055] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.36ms | 7.35ms | 0.973 | [0.897, 1.055] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 61.11us | 65.93us | 0.952 | [0.818, 1.108] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.17ms | 51.41ms | 0.982 | [0.963, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 49.77ms | 51.00ms | 0.982 | [0.963, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 260.09us | 189.90us | 1.359 | [1.271, 1.453] | faster |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.20ms | 41.88ms | 1.007 | [0.999, 1.015] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.97ms | 41.66ms | 1.007 | [0.999, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 129.83us | 119.64us | 1.084 | [1.031, 1.140] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.98ms | 174.78ms | 1.007 | [1.001, 1.013] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.78ms | 174.58ms | 1.007 | [1.001, 1.013] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 134.79us | 138.35us | 0.996 | [0.884, 1.122] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.75ms | 148.36ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.58ms | 148.19ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 122.50us | 124.04us | 0.963 | [0.886, 1.047] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 391.06ms | 391.40ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 390.94ms | 391.29ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 83.04us | 78.22us | 1.080 | [0.982, 1.188] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.64ms | 6.61ms | 1.007 | [0.993, 1.021] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.54ms | 6.50ms | 1.008 | [0.994, 1.022] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 60.55us | 64.60us | 0.925 | [0.909, 0.940] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 107.29ms | 106.76ms | 0.995 | [0.959, 1.034] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.67ms | 99.58ms | 1.000 | [0.959, 1.042] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.32ms | 2.58ms | 0.914 | [0.841, 0.994] | SLOWER |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 367.54ms | 366.23ms | 1.002 | [0.976, 1.027] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 366.81ms | 365.55ms | 1.001 | [0.975, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 277.48us | 234.67us | 1.185 | [1.043, 1.347] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.188s | 1.191s | 1.005 | [0.982, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.187s | 1.191s | 1.005 | [0.983, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 273.92us | 237.67us | 1.155 | [0.764, 1.748] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.811s | 1.799s | 1.005 | [0.985, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.810s | 1.798s | 1.005 | [0.985, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 418.07us | 341.94us | 1.225 | [1.134, 1.323] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 153.11ms | 152.53ms | 1.002 | [0.991, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.81ms | 148.07ms | 1.004 | [0.993, 1.015] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.23ms | 1.45ms | 0.850 | [0.806, 0.896] | SLOWER |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 123.89ms | 120.04ms | 1.029 | [1.014, 1.045] | faster |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 123.19ms | 119.30ms | 1.029 | [1.014, 1.045] | faster |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 239.21us | 215.11us | 1.123 | [1.048, 1.203] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.14ms | 235.77ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.68ms | 235.31ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 253.38us | 224.96us | 1.134 | [1.071, 1.201] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.25ms | 268.60ms | 1.006 | [1.002, 1.010] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.75ms | 268.18ms | 1.006 | [1.002, 1.009] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 417.16us | 332.86us | 1.215 | [1.166, 1.266] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 655.82ms | 654.87ms | 1.003 | [0.951, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 652.43ms | 651.40ms | 1.003 | [0.950, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.35ms | 1.19ms | 1.148 | [1.116, 1.180] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.98ms | 323.36ms | 1.007 | [0.986, 1.030] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.32ms | 313.78ms | 0.998 | [0.975, 1.022] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.63ms | 3.58ms | 1.064 | [0.924, 1.225] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.14ms | 20.06ms | 0.612 | [0.194, 1.937] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.03ms | 0.995 | [0.946, 1.047] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.36ms | 1.18ms | 0.446 | [0.013, 15.784] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 12.74ms | 2.25ms | 4.946 | [0.654, 37.416] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.23ms | 1.23ms | 0.877 | [0.163, 4.717] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 11.05ms | 413.32us | 23.498 | [2.467, 223.838] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.532s | 1.530s | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.532s | 1.530s | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 209.03us | 176.21us | 1.182 | [0.826, 1.693] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.96ms | 568.04ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.73ms | 567.81ms | 1.004 | [1.000, 1.008] | faster |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 168.39us | 164.47us | 1.027 | [0.746, 1.415] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.033s | 1.002 | [0.988, 1.017] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.035s | 1.033s | 1.002 | [0.988, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 457.95us | 398.16us | 1.136 | [1.026, 1.257] | faster |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.04ms | 518.14ms | 1.005 | [0.981, 1.030] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.49ms | 517.71ms | 1.005 | [0.984, 1.026] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 389.29us | 276.50us | 1.393 | [0.625, 3.108] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.563s | 1.563s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 558.45us | 309.19us | 1.759 | [1.589, 1.946] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.90ms | 550.71ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.01ms | 550.07ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 498.73us | 266.65us | 1.874 | [1.783, 1.969] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 112.86us | 97.99us | 1.107 | [0.979, 1.251] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.88ms | 502.80ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.77ms | 502.69ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 88.63us | 81.09us | 1.082 | [0.991, 1.182] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.97ms | 819.58ms | 1.002 | [0.974, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.85ms | 819.47ms | 1.002 | [0.974, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 88.70us | 82.62us | 1.086 | [0.973, 1.213] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 346.34ms | 345.41ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 346.24ms | 345.31ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 70.12us | 71.17us | 0.931 | [0.776, 1.117] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.846s | 1.844s | 1.003 | [0.997, 1.008] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.845s | 1.843s | 1.003 | [0.997, 1.008] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 542.38us | 327.76us | 1.555 | [1.268, 1.906] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.83ms | 331.95ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.76ms | 331.88ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 51.54us | 51.05us | 0.997 | [0.823, 1.207] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.969, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.969, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 92.89us | 87.72us | 1.020 | [0.928, 1.121] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.156s | 1.156s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.154s | 1.154s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.13ms | 1.03ms | 1.101 | [1.071, 1.131] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 351.04ms | 351.03ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 349.57ms | 349.63ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 652.17us | 610.90us | 1.067 | [1.005, 1.133] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.68ms | 496.52ms | 0.999 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 492.78ms | 492.88ms | 0.999 | [0.975, 1.023] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.93ms | 1.68ms | 1.149 | [1.126, 1.173] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.76ms | 315.64ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.70ms | 311.84ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.94ms | 1.68ms | 1.152 | [1.132, 1.173] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.64ms | 251.67ms | 1.009 | [0.827, 1.231] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 253.41ms | 251.44ms | 1.009 | [0.831, 1.224] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 192.06us | 168.66us | 1.134 | [0.849, 1.515] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.42ms | 96.62ms | 1.023 | [1.007, 1.039] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 98.15ms | 96.40ms | 1.023 | [1.007, 1.039] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 172.30us | 151.84us | 1.134 | [1.025, 1.255] | faster |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.064s | 1.063s | 1.001 | [0.887, 1.131] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.064s | 1.062s | 1.001 | [0.886, 1.132] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 189.62us | 180.82us | 1.063 | [0.933, 1.212] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.83ms | 206.13ms | 1.006 | [0.996, 1.017] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.63ms | 205.93ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 163.71us | 155.19us | 1.067 | [0.357, 3.192] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.16ms | 619.00ms | 1.005 | [1.001, 1.009] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 619.44ms | 617.31ms | 1.005 | [1.001, 1.009] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 276.36us | 173.69us | 1.466 | [1.071, 2.007] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.07ms | 72.19ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.94ms | 72.01ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 75.71us | 77.31us | 0.995 | [0.846, 1.169] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.26ms | 177.24ms | 1.000 | [0.912, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.12ms | 177.04ms | 1.000 | [0.912, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 67.05us | 69.49us | 0.943 | [0.812, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.79ms | 141.15ms | 0.975 | [0.928, 1.024] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.89ms | 132.23ms | 0.975 | [0.925, 1.027] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 117.40us | 120.13us | 0.974 | [0.937, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 173.18ms | 166.41ms | 1.046 | [1.029, 1.063] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 39.53us | 45.26us | 0.865 | [0.790, 0.948] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 169.41ms | 162.65ms | 1.047 | [1.030, 1.063] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 28.76ms | 21.34ms | 1.353 | [1.330, 1.376] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 98.41ms | 97.77ms | 1.005 | [0.997, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 38.13us | 42.11us | 0.892 | [0.860, 0.926] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 94.70ms | 93.96ms | 1.005 | [0.998, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.68ms | 4.65ms | 1.004 | [0.989, 1.018] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 85.85ms | 80.53ms | 1.063 | [1.049, 1.077] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 29.54us | 35.27us | 0.762 | [0.604, 0.962] | SLOWER |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 84.36ms | 79.02ms | 1.064 | [1.050, 1.078] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 15.47ms | 10.63ms | 1.439 | [1.405, 1.473] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 262.00ms | 252.52ms | 1.029 | [1.014, 1.045] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 41.55us | 46.79us | 0.883 | [0.829, 0.940] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 256.36ms | 246.68ms | 1.030 | [1.014, 1.046] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 43.63ms | 35.80ms | 1.221 | [1.207, 1.234] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.76ms | 334.96ms | 1.002 | [0.998, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 34.29us | 38.90us | 0.830 | [0.686, 1.003] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.87ms | 332.32ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 449.08us | 557.33us | 0.816 | [0.780, 0.853] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.50ms | 69.02ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 22.28us | 29.12us | 0.766 | [0.734, 0.800] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.23ms | 68.78ms | 1.003 | [0.999, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.99ms | 2.91ms | 1.032 | [1.020, 1.045] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 179.80ms | 172.75ms | 1.032 | [0.995, 1.071] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.85us | 40.02us | 0.868 | [0.682, 1.106] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 149.88ms | 143.95ms | 1.041 | [1.013, 1.070] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 12.23ms | 8.67ms | 1.391 | [1.273, 1.520] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.51ms | 128.41ms | 1.033 | [1.023, 1.044] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 36.32us | 41.62us | 0.950 | [0.750, 1.205] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.32ms | 125.34ms | 1.033 | [1.023, 1.044] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.14ms | 0.985 | [0.942, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.23ms | 58.31ms | 1.015 | [0.990, 1.041] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 88.21us | 88.98us | 1.012 | [0.831, 1.233] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.71ms | 52.47ms | 1.021 | [0.990, 1.053] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 267.77us | 246.75us | 1.074 | [0.964, 1.196] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.33ms | 161.79ms | 3.277 | [3.265, 3.290] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 21.44us | 27.10us | 0.792 | [0.736, 0.853] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.29ms | 161.72ms | 3.278 | [3.266, 3.291] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 61.67us | 92.54us | 0.641 | [0.556, 0.738] | SLOWER |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.76ms | 107.53ms | 5.081 | [5.033, 5.128] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 30.10us | 30.45us | 1.054 | [0.904, 1.229] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.62ms | 107.36ms | 5.087 | [5.040, 5.134] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 607.27us | 569.69us | 1.058 | [0.981, 1.140] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 188.75ms | 183.88ms | 1.027 | [1.003, 1.052] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.13us | 38.62us | 1.167 | [0.838, 1.624] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 159.68ms | 152.72ms | 1.046 | [1.026, 1.066] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 11.57ms | 8.37ms | 1.403 | [1.350, 1.458] | faster |

Sum of medians (total, common cases, group suite): A = 35.258s, B = 35.243s, saved = 15.27ms (1.000x)
Sum of medians (total, common cases, group expensive/): A = 15.694s, B = 15.674s, saved = 20.21ms (1.001x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.011s, B = 1.010s, saved = 1.71ms (1.002x)
Sum of medians (total, common cases, group refine/): A = 1.025s, B = 1.001s, saved = 23.49ms (1.023x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.638s, B = 812.66ms, saved = 825.71ms (2.016x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.0 MiB | 76.7 MiB | 0.738 | 18.2% / 1.0% | MEM- |
| quad/sg/equi-exp/b0/d5/L10 | 13.2 MiB | 13.0 MiB | 0.982 | 2.7% / 3.9% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.4 MiB | 13.0 MiB | 0.970 | 2.4% / 2.4% | MEM- |
| quad/sg/equi-exp/b0/d10/L4 | 13.4 MiB | 12.9 MiB | 0.963 | 2.9% / 1.0% | MEM- |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 13.9 MiB | 1.002 | 1.3% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.2 MiB | 1.007 | 1.4% / 0.8% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.1 MiB | 17.1 MiB | 1.003 | 0.9% / 1.7% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.3 MiB | 13.1 MiB | 0.982 | 0.9% / 1.1% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 176.1 MiB | 156.6 MiB | 0.889 | 9.9% / 0.2% | MEM- |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 14.9 MiB | 0.971 | 1.5% / 9.5% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.4 MiB | 13.0 MiB | 0.976 | 2.1% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.4 MiB | 13.1 MiB | 0.974 | 1.9% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.5 MiB | 13.0 MiB | 0.964 | 2.3% / 1.6% | MEM- |
| quad/dsg/equi-exp/b0/d3/L16 | 45.5 MiB | 44.7 MiB | 0.984 | 1.8% / 0.6% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.8 MiB | 19.5 MiB | 0.987 | 1.5% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.7 MiB | 29.4 MiB | 0.988 | 2.9% / 2.5% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.7 MiB | 27.5 MiB | 0.993 | 6.5% / 4.2% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 50.7 MiB | 1.002 | 0.3% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.1 MiB | 81.2 MiB | 1.001 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.8 MiB | 19.5 MiB | 0.987 | 3.0% / 2.5% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.1 MiB | 29.4 MiB | 1.010 | 2.7% / 4.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.7 MiB | 28.7 MiB | 1.002 | 9.7% / 7.1% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 15.1 MiB | 15.1 MiB | 1.004 | 1.4% / 1.6% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.994 | 1.2% / 0.7% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 13.0 MiB | 12.8 MiB | 0.989 | 2.6% / 2.9% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.8 MiB | 0.991 | 1.4% / 0.4% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.7 MiB | 12.7 MiB | 1.001 | 3.4% / 2.6% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.8 MiB | 0.992 | 3.6% / 2.7% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.8 MiB | 0.991 | 1.0% / 1.8% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 1.006 | 2.4% / 0.6% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 16.0 MiB | 1.000 | 3.0% / 1.3% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.2 MiB | 13.0 MiB | 0.988 | 2.1% / 0.4% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 12.9 MiB | 0.993 | 2.1% / 0.8% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 13.0 MiB | 1.002 | 1.2% / 0.3% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.8 MiB | 0.994 | 2.0% / 1.0% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.7 MiB | 0.986 | 1.2% / 1.5% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.5 MiB | 20.2 MiB | 0.940 | 7.9% / 1.4% | MEM- |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.1 MiB | 0.960 | 3.7% / 2.8% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.5 MiB | 13.0 MiB | 0.958 | 2.2% / 1.4% | MEM- |
| interplin/sg/equi/b1/d10/L5/p32 | 13.3 MiB | 13.1 MiB | 0.987 | 1.7% / 2.2% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 19.0 MiB | 18.3 MiB | 0.962 | 3.5% / 1.5% | MEM- |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.7 MiB | 13.2 MiB | 0.965 | 3.2% / 3.4% | MEM- |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.4 MiB | 12.6 MiB | 0.939 | 3.3% / 1.4% | MEM- |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.3 MiB | 16.4 MiB | 1.009 | 3.7% / 4.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.9 MiB | 13.7 MiB | 0.982 | 4.5% / 4.0% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 15.1 MiB | 1.012 | 1.4% / 1.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.3 MiB | 13.4 MiB | 1.003 | 1.2% / 2.0% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.3 MiB | 13.2 MiB | 0.989 | 1.6% / 3.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.3 MiB | 12.7 MiB | 0.956 | 2.6% / 2.4% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.7 MiB | 13.1 MiB | 0.955 | 2.3% / 1.2% | MEM- |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.0 MiB | 0.968 | 4.1% / 0.6% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.8 MiB | 13.3 MiB | 0.963 | 2.7% / 2.3% | MEM- |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.2 MiB | 0.998 | 3.4% / 1.3% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.2 MiB | 1.005 | 1.4% / 1.6% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 1.000 | 2.9% / 2.0% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.002 | 2.7% / 2.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.8 MiB | 1.000 | 2.8% / 0.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.8 MiB | 1.002 | 2.2% / 1.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.2 MiB | 13.2 MiB | 0.999 | 1.1% / 0.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.8 MiB | 12.7 MiB | 0.995 | 2.1% / 2.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.006 | 2.8% / 1.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.8 MiB | 13.9 MiB | 1.008 | 1.1% / 1.2% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.1 MiB | 1.002 | 0.6% / 1.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.7 MiB | 0.996 | 0.6% / 1.3% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 14.0 MiB | 0.997 | 1.0% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 12.8 MiB | 0.970 | 2.7% / 1.3% | MEM- |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.6 MiB | 13.0 MiB | 0.961 | 1.2% / 2.1% | MEM- |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 12.9 MiB | 0.969 | 0.9% / 1.2% | MEM- |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.4 MiB | 14.0 MiB | 0.973 | 6.1% / 5.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.2 MiB | 21.3 MiB | 1.004 | 1.4% / 1.8% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 14.2 MiB | 1.009 | 3.3% / 2.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.2 MiB | 14.0 MiB | 0.985 | 3.9% / 2.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.9 MiB | 60.0 MiB | 1.001 | 0.5% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 35.3 MiB | 1.001 | 0.6% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.000 | 0.4% / 0.6% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.2 MiB | 1.005 | 1.1% / 0.6% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.5 MiB | 46.3 MiB | 0.997 | 0.5% / 0.3% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.6 MiB | 1.002 | 0.3% / 0.7% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.5 MiB | 1.005 | 1.1% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.1 MiB | 1.000 | 0.7% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.3 MiB | 1.004 | 0.9% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.8 MiB | 41.9 MiB | 1.001 | 0.6% / 1.2% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 13.0 MiB | 1.016 | 2.4% / 1.6% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.5 MiB | 15.4 MiB | 1.058 | 0.8% / 1.4% | MEM+ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.8 MiB | 204.3 MiB | 0.998 | 0.5% / 0.2% | ~ |

Peak memory (common cases): geomean B/A = 0.986; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.5 MiB -> 15.4 MiB (1.058x); 1 MEM+, 17 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 236, 236, 236, 236, 236 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1179s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

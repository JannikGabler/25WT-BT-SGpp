A/B `e2e`: A=`WP-136-before` B=`WP-136-extract`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.48ms | 251.75ms | 1.010 | [0.905, 1.127] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 236.84ms | 235.95ms | 1.007 | [0.902, 1.125] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.63ms | 16.05ms | 1.040 | [0.931, 1.162] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 245.45ms | 245.54ms | 0.999 | [0.984, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.10ms | 245.17ms | 0.999 | [0.984, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 325.25us | 343.48us | 0.956 | [0.838, 1.091] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.16ms | 496.00ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 493.75ms | 495.57ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 341.17us | 331.39us | 1.018 | [0.962, 1.077] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 904.11ms | 905.04ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 903.89ms | 904.84ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 178.02us | 171.60us | 1.004 | [0.843, 1.195] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 243.75ms | 243.90ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 241.66ms | 241.82ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.71ms | 1.70ms | 1.008 | [0.834, 1.220] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 492.39ms | 492.67ms | 1.012 | [0.974, 1.052] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 487.47ms | 487.86ms | 1.013 | [0.974, 1.053] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.61ms | 3.58ms | 1.003 | [0.895, 1.124] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.36ms | 209.31ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.32ms | 203.22ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.47ms | 4.49ms | 1.005 | [0.744, 1.358] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.390s | 2.396s | 0.996 | [0.985, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.390s | 2.395s | 0.996 | [0.985, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 377.77us | 362.40us | 1.019 | [0.918, 1.133] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 433.13ms | 425.60ms | 1.012 | [0.968, 1.057] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 373.37ms | 373.60ms | 1.009 | [0.965, 1.056] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.57ms | 56.08ms | 0.953 | [0.824, 1.101] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.02ms | 71.39ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 69.93ms | 70.27ms | 1.002 | [0.986, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.07ms | 0.911 | [0.711, 1.168] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 313.45ms | 314.27ms | 0.997 | [0.983, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 313.03ms | 313.83ms | 0.997 | [0.983, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 367.15us | 388.80us | 0.976 | [0.855, 1.113] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 691.44ms | 694.44ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 690.99ms | 694.02ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 359.82us | 361.29us | 0.999 | [0.926, 1.077] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.311s | 1.312s | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.311s | 1.312s | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 189.83us | 187.94us | 0.988 | [0.743, 1.312] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 82.85ms | 82.79ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 79.73ms | 79.70ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 644.91us | 545.53us | 1.585 | [0.787, 3.191] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.54ms | 185.45ms | 0.990 | [0.959, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.78ms | 184.67ms | 0.989 | [0.959, 1.021] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 432.45us | 437.76us | 1.094 | [0.797, 1.502] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.081s | 1.081s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.079s | 1.080s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.23ms | 1.15ms | 0.987 | [0.833, 1.170] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.197s | 5.197s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.194s | 5.195s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.31ms | 1.26ms | 1.052 | [0.792, 1.396] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.128s | 1.128s | 1.001 | [0.994, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.109s | 1.110s | 0.999 | [0.992, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 11.26ms | 11.31ms | 1.002 | [0.859, 1.170] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.081s | 1.082s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.048s | 1.049s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 20.16ms | 20.28ms | 0.996 | [0.967, 1.026] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 227.21ms | 227.31ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 226.49ms | 226.45ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 528.62us | 517.17us | 1.011 | [0.941, 1.087] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.382s | 1.384s | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.381s | 1.382s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.25ms | 1.18ms | 0.807 | [0.394, 1.652] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.685s | 6.679s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.683s | 6.676s | 1.001 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.10ms | 1.83ms | 0.731 | [0.478, 1.117] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 82.97ms | 82.91ms | 1.014 | [0.977, 1.053] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 82.67ms | 82.58ms | 1.014 | [0.976, 1.053] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 259.95us | 268.26us | 1.040 | [0.918, 1.179] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.39ms | 167.12ms | 0.996 | [0.976, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.19ms | 166.93ms | 0.996 | [0.976, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 146.74us | 147.99us | 0.999 | [0.928, 1.076] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.102s | 1.104s | 1.004 | [0.987, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.102s | 1.104s | 1.004 | [0.987, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 168.46us | 157.35us | 1.055 | [0.841, 1.323] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 968.79ms | 969.68ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 968.60ms | 969.52ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 141.01us | 134.02us | 1.056 | [1.001, 1.114] | faster |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.611s | 1.612s | 1.001 | [0.996, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.611s | 1.611s | 1.001 | [0.996, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 90.86us | 90.65us | 0.994 | [0.876, 1.129] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.39ms | 22.18ms | 1.007 | [0.992, 1.022] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.28ms | 22.07ms | 1.007 | [0.992, 1.022] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 72.56us | 75.01us | 0.987 | [0.690, 1.413] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.38ms | 106.26ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.26ms | 106.14ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 83.53us | 76.97us | 1.062 | [0.825, 1.367] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.51ms | 7.70ms | 1.028 | [0.921, 1.147] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.39ms | 7.60ms | 1.027 | [0.920, 1.148] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 67.05us | 63.42us | 1.086 | [0.934, 1.264] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.04ms | 50.25ms | 0.860 | [0.564, 1.311] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 49.71ms | 49.92ms | 0.859 | [0.562, 1.312] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 176.77us | 181.24us | 0.948 | [0.855, 1.052] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.05ms | 42.12ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.85ms | 41.93ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 126.20us | 124.39us | 1.027 | [1.003, 1.052] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | total | 174.76ms | 174.36ms | 1.006 | [0.996, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.56ms | 174.18ms | 1.006 | [0.996, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 138.77us | 132.84us | 1.066 | [1.022, 1.112] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.33ms | 149.63ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.18ms | 149.49ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 116.28us | 113.00us | 1.024 | [0.999, 1.050] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 390.74ms | 391.21ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 390.63ms | 391.12ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 72.64us | 68.23us | 1.058 | [0.930, 1.204] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.65ms | 6.61ms | 1.006 | [1.001, 1.010] | faster |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.55ms | 6.51ms | 1.006 | [1.001, 1.010] | faster |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 58.81us | 57.69us | 1.030 | [1.021, 1.040] | faster |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.25ms | 106.27ms | 0.995 | [0.958, 1.033] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 98.53ms | 99.49ms | 0.993 | [0.953, 1.035] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.32ms | 2.26ms | 1.049 | [0.965, 1.140] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 362.49ms | 362.76ms | 0.995 | [0.970, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 361.81ms | 362.07ms | 0.995 | [0.969, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 225.17us | 227.75us | 1.006 | [0.885, 1.144] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.196s | 1.193s | 1.006 | [0.983, 1.029] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.196s | 1.192s | 1.006 | [0.984, 1.029] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 242.42us | 219.86us | 1.075 | [0.711, 1.627] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.806s | 1.803s | 1.005 | [0.984, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.806s | 1.803s | 1.005 | [0.984, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 351.58us | 332.72us | 1.056 | [0.978, 1.141] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.95ms | 152.00ms | 0.994 | [0.960, 1.028] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.63ms | 147.79ms | 0.994 | [0.959, 1.029] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.20ms | 1.20ms | 0.991 | [0.904, 1.086] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 119.31ms | 119.47ms | 1.002 | [0.992, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 118.59ms | 118.74ms | 1.002 | [0.992, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 208.27us | 207.01us | 1.016 | [0.920, 1.123] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.22ms | 236.59ms | 1.010 | [0.967, 1.055] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.76ms | 236.14ms | 1.010 | [0.967, 1.055] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 232.15us | 211.20us | 1.085 | [1.005, 1.171] | faster |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 269.13ms | 269.18ms | 0.996 | [0.985, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 268.71ms | 268.75ms | 0.996 | [0.985, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 323.43us | 316.03us | 1.019 | [0.985, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 658.95ms | 658.99ms | 1.003 | [0.951, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 654.90ms | 655.53ms | 1.003 | [0.951, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.23ms | 1.24ms | 1.008 | [0.973, 1.045] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 328.89ms | 328.73ms | 1.002 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 319.44ms | 319.21ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.47ms | 3.64ms | 0.983 | [0.940, 1.027] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 98.39ms | 20.20ms | 1.387 | [0.254, 7.567] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.27ms | 17.26ms | 1.002 | [0.952, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 74.66ms | 1.29ms | 2.346 | [0.030, 184.546] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.58ms | 76.69ms | 0.098 | [0.009, 1.125] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.21ms | 0.709 | [0.271, 1.852] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 402.56us | 69.49ms | 0.032 | [0.001, 0.926] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.530s | 1.530s | 1.002 | [0.995, 1.010] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.530s | 1.530s | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 182.56us | 167.83us | 2.432 | [0.250, 23.645] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 567.73ms | 568.62ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 567.54ms | 568.43ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 150.93us | 153.51us | 0.981 | [0.712, 1.350] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.033s | 1.033s | 0.997 | [0.983, 1.012] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.033s | 0.997 | [0.984, 1.011] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 401.52us | 406.89us | 0.982 | [0.887, 1.087] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 517.64ms | 517.46ms | 1.000 | [0.976, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 517.15ms | 517.00ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 358.42us | 337.47us | 1.028 | [0.461, 2.293] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.563s | 1.563s | 1.007 | [0.984, 1.031] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.562s | 1.562s | 1.007 | [0.985, 1.031] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 295.64us | 301.78us | 0.970 | [0.851, 1.105] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.48ms | 550.64ms | 0.994 | [0.978, 1.010] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.87ms | 549.99ms | 0.994 | [0.977, 1.010] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 277.34us | 284.32us | 1.004 | [0.882, 1.142] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 0.997 | [0.983, 1.011] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.026s | 0.997 | [0.983, 1.011] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 108.67us | 103.09us | 1.047 | [0.927, 1.183] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.04ms | 502.84ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.93ms | 502.74ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 77.52us | 73.33us | 1.044 | [0.960, 1.136] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.97ms | 819.53ms | 1.001 | [0.973, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.86ms | 819.43ms | 1.001 | [0.973, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 90.16us | 80.04us | 1.136 | [1.008, 1.281] | faster |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.38ms | 345.40ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.28ms | 345.30ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 69.07us | 67.75us | 1.005 | [0.908, 1.112] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.847s | 0.999 | [0.995, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.846s | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 305.21us | 314.35us | 0.898 | [0.674, 1.198] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.80ms | 331.81ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.71ms | 331.74ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 57.34us | 47.35us | 1.247 | [1.030, 1.511] | faster |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 1.000 | [0.968, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 83.53us | 76.97us | 1.052 | [0.961, 1.151] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.157s | 1.157s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.156s | 1.156s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.12ms | 1.05ms | 1.088 | [1.025, 1.154] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 348.53ms | 348.59ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 346.83ms | 346.89ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 1.04ms | 998.30us | 1.042 | [0.981, 1.106] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 497.36ms | 497.46ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 493.67ms | 493.76ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.67ms | 1.67ms | 0.998 | [0.978, 1.019] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.73ms | 316.01ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.89ms | 312.24ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.70ms | 1.67ms | 1.009 | [0.996, 1.022] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.70ms | 251.80ms | 1.000 | [0.819, 1.220] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 251.49ms | 251.61ms | 1.000 | [0.824, 1.213] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 168.04us | 160.28us | 1.038 | [0.777, 1.387] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.42ms | 96.38ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.23ms | 96.19ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 150.16us | 152.18us | 0.993 | [0.916, 1.078] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.063s | 1.064s | 0.997 | [0.883, 1.126] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.063s | 1.064s | 0.997 | [0.883, 1.127] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 164.83us | 163.71us | 1.007 | [0.883, 1.148] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 206.31ms | 205.74ms | 0.896 | [0.656, 1.222] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 206.10ms | 205.54ms | 0.900 | [0.668, 1.212] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 151.13us | 154.49us | 0.450 | [0.049, 4.148] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 619.22ms | 618.77ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.56ms | 617.08ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 173.00us | 169.71us | 1.028 | [0.904, 1.169] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.06ms | 72.01ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.88ms | 71.86ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 77.59us | 72.98us | 1.091 | [0.963, 1.236] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.22ms | 177.13ms | 1.005 | [0.917, 1.102] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.06ms | 177.01ms | 1.005 | [0.917, 1.102] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 67.40us | 65.79us | 1.034 | [0.889, 1.201] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.73ms | 140.50ms | 1.007 | [0.979, 1.036] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 131.98ms | 131.37ms | 1.007 | [0.984, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 117.96us | 116.56us | 1.003 | [0.963, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 161.34ms | 165.21ms | 0.976 | [0.972, 0.980] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.63us | 45.33us | 1.041 | [0.950, 1.140] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 157.93ms | 161.43ms | 0.978 | [0.974, 0.982] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.36ms | 21.38ms | 1.008 | [0.980, 1.036] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 93.75ms | 95.83ms | 0.951 | [0.892, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 43.37us | 41.14us | 0.995 | [0.844, 1.172] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 90.30ms | 92.11ms | 0.953 | [0.891, 1.019] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.65ms | 4.67ms | 0.995 | [0.987, 1.004] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.96ms | 80.14ms | 1.019 | [0.949, 1.094] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 35.41us | 32.48us | 1.095 | [1.042, 1.151] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.59ms | 78.66ms | 1.021 | [0.950, 1.096] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.64ms | 10.61ms | 1.001 | [0.983, 1.019] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 253.04ms | 262.51ms | 0.962 | [0.952, 0.971] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.26us | 45.68us | 1.019 | [0.833, 1.247] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 247.40ms | 255.25ms | 0.966 | [0.956, 0.975] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 36.15ms | 36.45ms | 0.994 | [0.978, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.35ms | 335.37ms | 1.000 | [0.987, 1.014] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 41.07us | 36.67us | 1.124 | [1.068, 1.183] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.28ms | 332.27ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 532.54us | 566.48us | 0.956 | [0.915, 1.000] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.26ms | 68.86ms | 1.005 | [1.000, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 28.15us | 27.59us | 1.029 | [0.954, 1.111] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.02ms | 68.61ms | 1.005 | [1.000, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.91ms | 2.92ms | 0.997 | [0.979, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 172.24ms | 173.12ms | 0.993 | [0.969, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 39.88us | 38.06us | 1.168 | [0.958, 1.426] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 140.88ms | 142.22ms | 0.993 | [0.970, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.40ms | 8.41ms | 1.001 | [0.970, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 123.83ms | 126.23ms | 0.982 | [0.978, 0.986] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 44.49us | 39.95us | 1.250 | [0.941, 1.660] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 121.15ms | 123.08ms | 0.986 | [0.982, 0.989] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.15ms | 1.009 | [0.978, 1.042] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.06ms | 58.25ms | 1.002 | [0.978, 1.028] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 87.30us | 83.67us | 1.043 | [1.003, 1.085] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.49ms | 52.48ms | 1.002 | [0.971, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 237.32us | 247.03us | 0.991 | [0.908, 1.080] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.76ms | 161.75ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 26.61us | 24.23us | 1.138 | [1.077, 1.202] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.70ms | 161.69ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 100.15us | 98.76us | 0.980 | [0.851, 1.129] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.48ms | 107.31ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 29.12us | 26.82us | 1.082 | [0.984, 1.190] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.32ms | 107.15ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 585.75us | 587.43us | 1.020 | [0.891, 1.169] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 185.67ms | 182.69ms | 1.004 | [0.980, 1.028] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 41.42us | 38.06us | 1.130 | [0.961, 1.328] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 153.51ms | 150.43ms | 1.009 | [0.982, 1.037] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.39ms | 8.39ms | 1.028 | [0.963, 1.099] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 237.44ms | 238.26ms | 0.997 | [0.976, 1.018] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.67ms | 72.72ms | 0.995 | [0.980, 1.011] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 52.80us | 48.82us | 1.078 | [1.002, 1.159] | faster |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 158.80ms | 159.81ms | 0.998 | [0.985, 1.012] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.50ms | 21.45ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 212.87ms | 213.09ms | 1.002 | [0.969, 1.035] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.99ms | 41.96ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 40.58us | 37.64us | 1.049 | [0.964, 1.143] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 142.06ms | 141.26ms | 0.996 | [0.966, 1.027] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.92ms | 8.80ms | 1.018 | [0.989, 1.047] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.73ms | 194.80ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.96ms | 32.96ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 28.22us | 25.28us | 1.098 | [1.029, 1.171] | faster |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.70ms | 161.75ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 116.07us | 121.52us | 0.924 | [0.850, 1.005] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.320s, B = 35.318s, saved = 2.28ms (1.000x)
Sum of medians (total, common cases, group expensive/): A = 15.674s, B = 15.676s, saved = -2803623.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.009s, B = 1.008s, saved = 811.62us (1.001x)
Sum of medians (total, common cases, group refine/): A = 1.229s, B = 1.246s, saved = -17046199.0ns (0.986x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.217s, B = 1.217s, saved = -595884.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 101.2 MiB | 99.1 MiB | 0.979 | 18.4% / 19.3% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.0 MiB | 1.004 | 2.3% / 2.9% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.003 | 1.3% / 1.0% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.8 MiB | 13.0 MiB | 1.017 | 1.4% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.0 MiB | 13.9 MiB | 0.995 | 2.6% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.0 MiB | 0.990 | 1.0% / 1.9% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.1 MiB | 0.997 | 1.3% / 1.7% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.000 | 0.7% / 0.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 167.2 MiB | 170.0 MiB | 1.017 | 11.3% / 7.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 15.3 MiB | 0.997 | 4.7% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 0.999 | 1.4% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.002 | 2.5% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.9 MiB | 13.0 MiB | 1.008 | 1.5% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.7 MiB | 45.6 MiB | 0.999 | 2.2% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.5 MiB | 19.8 MiB | 1.013 | 2.9% / 3.1% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.5 MiB | 28.4 MiB | 0.995 | 2.0% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 25.9 MiB | 26.2 MiB | 1.012 | 2.7% / 6.1% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 34.3 MiB | 34.7 MiB | 1.012 | 0.2% / 2.0% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 52.5 MiB | 52.5 MiB | 0.999 | 0.2% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.7 MiB | 19.7 MiB | 0.997 | 4.4% / 4.2% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.5 MiB | 29.6 MiB | 1.036 | 2.3% / 3.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.8 MiB | 26.9 MiB | 0.969 | 11.5% / 6.0% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.3 MiB | 14.6 MiB | 1.020 | 5.4% / 5.0% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.995 | 1.4% / 1.8% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 1.000 | 2.6% / 1.1% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.8 MiB | 0.999 | 1.6% / 0.6% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.8 MiB | 0.992 | 1.2% / 3.2% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.8 MiB | 0.995 | 3.1% / 0.9% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.9 MiB | 1.006 | 1.0% / 1.3% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.9 MiB | 1.003 | 0.6% / 1.2% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 15.7 MiB | 0.983 | 3.5% / 3.7% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.001 | 1.9% / 2.0% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 12.9 MiB | 0.992 | 1.9% / 1.5% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.9 MiB | 13.1 MiB | 1.010 | 0.6% / 2.2% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 1.001 | 1.1% / 2.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 1.000 | 1.7% / 1.2% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.4 MiB | 22.4 MiB | 1.047 | 6.0% / 10.1% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.0 MiB | 13.1 MiB | 1.012 | 3.3% / 0.7% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.9 MiB | 12.9 MiB | 0.999 | 1.8% / 1.9% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 13.2 MiB | 1.015 | 1.7% / 1.5% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 19.2 MiB | 19.0 MiB | 0.987 | 5.4% / 3.1% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.2 MiB | 1.004 | 1.9% / 2.3% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.6 MiB | 0.999 | 1.5% / 1.7% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.3 MiB | 16.4 MiB | 1.005 | 3.4% / 2.1% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.2 MiB | 13.3 MiB | 1.005 | 0.8% / 2.3% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 14.9 MiB | 1.002 | 1.3% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.3 MiB | 0.996 | 0.7% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.4 MiB | 13.3 MiB | 0.992 | 2.6% / 1.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 12.9 MiB | 12.9 MiB | 0.996 | 0.7% / 1.1% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.0 MiB | 13.0 MiB | 0.997 | 2.0% / 1.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 12.9 MiB | 13.1 MiB | 1.010 | 2.2% / 0.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.0 MiB | 0.998 | 1.9% / 3.1% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.1 MiB | 0.996 | 2.0% / 1.9% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.1 MiB | 0.997 | 1.4% / 2.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.002 | 2.2% / 3.0% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 13.0 MiB | 1.017 | 1.7% / 1.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.7 MiB | 12.8 MiB | 1.002 | 3.1% / 1.5% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.9 MiB | 1.011 | 2.1% / 1.1% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.2 MiB | 13.2 MiB | 1.004 | 1.9% / 2.4% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.003 | 0.6% / 1.8% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.8 MiB | 12.8 MiB | 1.002 | 1.4% / 2.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.9 MiB | 13.9 MiB | 1.000 | 1.8% / 2.1% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 14.5 MiB | 14.5 MiB | 1.003 | 1.7% / 1.0% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.6 MiB | 0.992 | 0.6% / 2.2% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.9 MiB | 1.004 | 2.1% / 1.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 12.8 MiB | 0.999 | 2.1% / 3.9% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.0 MiB | 0.995 | 2.0% / 1.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 12.8 MiB | 0.998 | 1.4% / 1.7% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.0 MiB | 14.0 MiB | 1.006 | 1.2% / 3.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.4 MiB | 21.2 MiB | 0.992 | 2.0% / 1.4% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.9 MiB | 14.0 MiB | 1.006 | 4.2% / 4.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.1 MiB | 14.3 MiB | 1.017 | 1.6% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.0 MiB | 60.0 MiB | 1.001 | 0.5% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.8 MiB | 35.6 MiB | 1.052 | 0.7% / 0.5% | MEM+ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 33.5 MiB | 35.3 MiB | 1.055 | 0.7% / 0.4% | MEM+ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.3 MiB | 1.010 | 0.3% / 1.1% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.2 MiB | 55.6 MiB | 1.203 | 0.4% / 0.1% | MEM+ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.5 MiB | 1.001 | 0.7% / 0.4% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 1.005 | 0.9% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.2 MiB | 194.3 MiB | 1.001 | 0.1% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 29.6 MiB | 31.2 MiB | 1.057 | 0.7% / 0.5% | MEM+ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.0 MiB | 41.9 MiB | 0.997 | 1.1% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.0 MiB | 0.992 | 1.6% / 3.3% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.1 MiB | 15.3 MiB | 1.015 | 2.1% / 2.0% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.5 MiB | 1.001 | 0.2% / 0.1% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.8 MiB | 46.7 MiB | 0.998 | 0.5% / 3.9% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.8 MiB | 196.8 MiB | 1.000 | 0.6% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.1 MiB | 13.2 MiB | 1.005 | 2.5% / 0.8% | ~ |

Peak memory (common cases): geomean B/A = 1.006; largest B/A: `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap` 46.2 MiB -> 55.6 MiB (1.203x); 4 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.2%
Round durations (s): 238, 238, 238, 238, 238 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1190s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

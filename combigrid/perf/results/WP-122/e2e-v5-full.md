A/B `e2e`: A=`WP-122-before` B=`WP-122-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.14ms | 253.65ms | 1.008 | [0.903, 1.125] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.12ms | 237.73ms | 1.005 | [0.899, 1.123] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 18.06ms | 16.06ms | 1.054 | [0.947, 1.174] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.40ms | 244.79ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.97ms | 244.34ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 373.30us | 414.51us | 0.929 | [0.814, 1.060] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.27ms | 493.26ms | 0.999 | [0.989, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.76ms | 492.76ms | 0.999 | [0.989, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 417.23us | 417.65us | 0.977 | [0.923, 1.034] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 901.84ms | 900.27ms | 1.004 | [0.997, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 901.59ms | 900.03ms | 1.004 | [0.997, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 208.06us | 211.48us | 0.990 | [0.832, 1.179] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.13ms | 240.01ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.06ms | 237.80ms | 1.001 | [0.993, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.73ms | 1.83ms | 0.936 | [0.774, 1.132] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.64ms | 486.50ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.72ms | 481.09ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.63ms | 4.10ms | 0.887 | [0.792, 0.994] | SLOWER |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.80ms | 208.29ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.75ms | 201.76ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.48ms | 4.96ms | 0.903 | [0.668, 1.220] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.381s | 2.381s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.380s | 2.381s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 428.34us | 432.45us | 0.982 | [0.884, 1.091] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 433.03ms | 434.93ms | 1.001 | [0.947, 1.058] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 381.53ms | 383.52ms | 1.001 | [0.940, 1.066] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.61ms | 51.36ms | 1.057 | [0.915, 1.222] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.84ms | 72.22ms | 0.995 | [0.981, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.75ms | 71.11ms | 0.995 | [0.982, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.07ms | 0.980 | [0.911, 1.055] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.44ms | 319.85ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.03ms | 319.43ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 380.91us | 393.20us | 0.739 | [0.342, 1.594] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 688.21ms | 685.24ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 687.75ms | 684.75ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 408.29us | 417.72us | 0.981 | [0.880, 1.095] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.304s | 1.310s | 0.998 | [0.991, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.304s | 1.310s | 0.998 | [0.991, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 220.70us | 211.83us | 0.999 | [0.752, 1.327] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.54ms | 85.66ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.51ms | 82.60ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 636.11us | 635.55us | 1.048 | [0.857, 1.283] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.50ms | 204.78ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.92ms | 203.89ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 473.80us | 549.09us | 0.904 | [0.701, 1.167] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.180s | 1.181s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.179s | 1.179s | 1.001 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.02ms | 1.44ms | 0.863 | [0.657, 1.133] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.534s | 5.537s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.532s | 5.535s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.16ms | 1.25ms | 0.920 | [0.575, 1.474] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.191s | 1.193s | 0.997 | [0.990, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.177s | 1.176s | 0.999 | [0.993, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.62ms | 8.56ms | 0.653 | [0.559, 0.762] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.150s | 1.154s | 0.996 | [0.992, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.122s | 1.122s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.30ms | 17.31ms | 0.766 | [0.744, 0.790] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.58ms | 246.96ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.86ms | 246.00ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 591.13us | 626.82us | 0.941 | [0.876, 1.012] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.478s | 1.478s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.476s | 1.476s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.12ms | 1.57ms | 0.868 | [0.525, 1.436] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.976s | 6.971s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.974s | 6.969s | 1.001 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.19ms | 1.05ms | 1.034 | [0.677, 1.581] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.98ms | 84.05ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.50ms | 83.65ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 337.33us | 338.94us | 1.037 | [0.921, 1.168] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.18ms | 166.64ms | 1.003 | [0.983, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.03ms | 166.50ms | 1.003 | [0.983, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 93.03us | 94.84us | 1.028 | [0.890, 1.188] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.122s | 1.119s | 1.006 | [0.995, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.121s | 1.119s | 1.006 | [0.995, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 140.73us | 143.03us | 0.968 | [0.772, 1.214] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 986.94ms | 986.50ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 986.78ms | 986.34ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 125.09us | 127.88us | 0.972 | [0.895, 1.056] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.628s | 1.631s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.628s | 1.631s | 0.999 | [0.994, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 82.97us | 86.53us | 0.943 | [0.884, 1.006] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.13ms | 22.16ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.04ms | 22.06ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 57.90us | 60.55us | 0.952 | [0.665, 1.362] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.98ms | 107.99ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.86ms | 107.87ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 70.05us | 71.94us | 0.989 | [0.769, 1.273] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.48ms | 7.46ms | 0.965 | [0.867, 1.075] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.39ms | 7.37ms | 0.965 | [0.866, 1.076] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 52.24us | 53.57us | 0.975 | [0.838, 1.135] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.72ms | 51.98ms | 0.993 | [0.983, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.43ms | 51.67ms | 0.993 | [0.984, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 167.97us | 169.78us | 0.954 | [0.888, 1.025] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.12ms | 43.20ms | 0.994 | [0.980, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.94ms | 43.00ms | 0.994 | [0.981, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 90.44us | 92.61us | 0.970 | [0.947, 0.993] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | total | 180.43ms | 180.18ms | 1.002 | [0.996, 1.009] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 180.24ms | 179.99ms | 1.002 | [0.996, 1.009] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 125.43us | 127.95us | 1.010 | [0.903, 1.129] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.72ms | 152.26ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.57ms | 152.09ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 110.77us | 120.13us | 0.917 | [0.857, 0.981] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 396.92ms | 396.07ms | 1.010 | [0.986, 1.034] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 396.81ms | 395.97ms | 1.010 | [0.986, 1.034] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 69.49us | 70.61us | 0.959 | [0.887, 1.038] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.66ms | 6.64ms | 1.010 | [0.988, 1.031] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.57ms | 6.54ms | 1.010 | [0.989, 1.032] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 51.96us | 55.11us | 0.950 | [0.916, 0.986] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.90ms | 106.45ms | 0.997 | [0.960, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 99.12ms | 99.74ms | 0.998 | [0.958, 1.040] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.26ms | 2.34ms | 0.969 | [0.883, 1.063] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 364.86ms | 365.16ms | 1.000 | [0.975, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 364.17ms | 364.46ms | 1.000 | [0.974, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 249.96us | 263.93us | 0.944 | [0.831, 1.074] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.193s | 1.195s | 1.005 | [0.982, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.193s | 1.194s | 1.005 | [0.982, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 263.93us | 264.91us | 0.982 | [0.649, 1.486] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.807s | 1.802s | 1.005 | [0.984, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.806s | 1.801s | 1.005 | [0.984, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 397.68us | 438.32us | 0.932 | [0.863, 1.007] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 154.27ms | 152.61ms | 1.010 | [1.000, 1.019] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 150.09ms | 148.40ms | 1.010 | [1.001, 1.019] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.16ms | 1.17ms | 0.994 | [0.941, 1.051] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.05ms | 122.40ms | 0.976 | [0.943, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.34ms | 121.68ms | 0.976 | [0.942, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 225.73us | 220.42us | 1.004 | [0.929, 1.086] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.20ms | 236.58ms | 0.998 | [0.983, 1.014] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.79ms | 236.17ms | 0.998 | [0.983, 1.014] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 236.27us | 241.23us | 0.972 | [0.923, 1.024] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.40ms | 270.06ms | 1.005 | [0.990, 1.019] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 271.92ms | 269.56ms | 1.005 | [0.990, 1.020] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 372.95us | 394.95us | 0.951 | [0.914, 0.990] | SLOWER |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 653.82ms | 654.30ms | 0.999 | [0.947, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 650.27ms | 650.82ms | 0.999 | [0.947, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.50ms | 1.46ms | 1.029 | [1.010, 1.048] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.88ms | 323.72ms | 1.001 | [0.984, 1.017] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.49ms | 313.37ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.37ms | 4.33ms | 1.010 | [0.997, 1.022] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 100.30ms | 28.98ms | 1.298 | [0.268, 6.283] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.07ms | 17.09ms | 0.997 | [0.947, 1.049] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 81.33ms | 10.09ms | 1.568 | [0.037, 65.943] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 14.38ms | 14.71ms | 2.044 | [0.186, 22.408] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.27ms | 1.25ms | 1.412 | [0.209, 9.522] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 12.72ms | 13.01ms | 2.378 | [0.178, 31.782] | ~ (noise) |

Sum of medians (total, common cases): A = 36.377s, B = 36.309s, saved = 68.17ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 91.9 MiB | 94.2 MiB | 1.025 | 24.5% / 21.9% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.2 MiB | 13.2 MiB | 0.999 | 1.7% / 2.1% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.001 | 1.6% / 2.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.1 MiB | 1.005 | 1.9% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.7 MiB | 14.0 MiB | 1.022 | 2.4% / 1.4% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.8 MiB | 16.8 MiB | 1.064 | 2.5% / 2.4% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 16.9 MiB | 17.9 MiB | 1.059 | 0.7% / 1.8% | MEM+ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.993 | 3.6% / 1.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 175.3 MiB | 181.2 MiB | 1.034 | 11.5% / 12.7% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.0 MiB | 14.7 MiB | 0.983 | 3.1% / 6.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.2 MiB | 1.002 | 4.2% / 3.9% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 0.997 | 2.1% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.1 MiB | 13.2 MiB | 1.006 | 4.2% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.7 MiB | 45.9 MiB | 1.005 | 1.8% / 1.2% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.8 MiB | 19.6 MiB | 0.992 | 2.9% / 4.0% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.7 MiB | 29.0 MiB | 1.012 | 6.1% / 6.2% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 27.5 MiB | 0.982 | 5.3% / 5.8% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.4 MiB | 52.3 MiB | 1.038 | 0.6% / 0.3% | MEM+ |
| quad/dsg/equi-exp/b1/d20/L6 | 80.8 MiB | 83.9 MiB | 1.038 | 0.6% / 0.0% | MEM+ |
| quad/dsg/cc-uq/b0/d5/L12 | 20.0 MiB | 19.8 MiB | 0.989 | 3.0% / 4.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.9 MiB | 29.4 MiB | 1.017 | 6.4% / 3.2% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.2 MiB | 27.9 MiB | 0.990 | 5.5% / 5.4% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.7 MiB | 14.8 MiB | 1.005 | 2.0% / 3.9% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.6 MiB | 12.7 MiB | 1.008 | 1.6% / 1.2% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.6 MiB | 0.998 | 1.1% / 2.6% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.6 MiB | 1.007 | 1.9% / 1.6% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.4 MiB | 1.001 | 2.1% / 1.4% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.6 MiB | 12.6 MiB | 1.000 | 2.3% / 1.4% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.5 MiB | 12.5 MiB | 1.003 | 2.7% / 1.6% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.5 MiB | 1.000 | 2.2% / 1.8% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.7 MiB | 15.8 MiB | 1.009 | 3.3% / 5.9% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.9 MiB | 1.007 | 0.8% / 0.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.8 MiB | 1.006 | 1.4% / 0.4% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.7 MiB | 12.7 MiB | 0.998 | 0.3% / 1.7% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.6 MiB | 1.009 | 1.6% / 1.3% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.5 MiB | 0.995 | 0.9% / 1.1% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 22.1 MiB | 21.9 MiB | 0.992 | 5.1% / 5.2% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.3 MiB | 1.000 | 1.6% / 3.6% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.3 MiB | 1.015 | 2.6% / 2.0% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.9 MiB | 13.0 MiB | 1.003 | 2.5% / 1.7% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.6 MiB | 18.8 MiB | 1.010 | 5.8% / 6.9% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.3 MiB | 13.4 MiB | 1.004 | 1.5% / 2.9% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.1 MiB | 1.004 | 2.2% / 1.9% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.0 MiB | 16.2 MiB | 1.010 | 3.0% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.5 MiB | 0.993 | 2.5% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.8 MiB | 14.9 MiB | 1.012 | 0.8% / 1.9% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.1 MiB | 13.1 MiB | 0.996 | 1.0% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.1 MiB | 13.1 MiB | 1.005 | 2.1% / 1.0% | ~ |

Peak memory (common cases): geomean B/A = 1.007; largest B/A: `quad/sg/equi-exp/b1/d15/L6` 15.8 MiB -> 16.8 MiB (1.064x); 4 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.2 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 156, 156, 156, 156, 156 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 778s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

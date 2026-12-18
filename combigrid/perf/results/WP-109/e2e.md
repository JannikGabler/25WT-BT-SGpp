A/B `e2e`: A=`WP-109-before` B=`WP-109-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 80.98ms | 81.15ms | 0.994 | [0.983, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 77.81ms | 77.96ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 633.18us | 643.93us | 0.804 | [0.433, 1.492] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.52ms | 185.34ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.94ms | 184.69ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 426.66us | 441.19us | 0.984 | [0.763, 1.269] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.092s | 1.074s | 1.006 | [0.979, 1.033] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.090s | 1.072s | 1.004 | [0.980, 1.029] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.47ms | 1.22ms | 2.010 | [0.679, 5.950] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.140s | 5.129s | 1.003 | [0.993, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.138s | 5.127s | 1.003 | [0.993, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.12ms | 1.27ms | 0.917 | [0.690, 1.217] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.138s | 1.119s | 1.017 | [1.001, 1.032] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.122s | 1.099s | 1.022 | [1.009, 1.036] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.43ms | 11.43ms | 0.517 | [0.408, 0.656] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.122s | 1.090s | 1.032 | [1.006, 1.058] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.083s | 1.057s | 1.036 | [1.010, 1.063] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.70ms | 20.21ms | 0.760 | [0.536, 1.078] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 229.84ms | 229.73ms | 1.007 | [0.990, 1.024] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 229.21ms | 228.85ms | 1.008 | [0.990, 1.025] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 523.88us | 531.63us | 0.995 | [0.926, 1.070] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.392s | 1.403s | 1.001 | [0.982, 1.021] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.390s | 1.401s | 1.001 | [0.982, 1.021] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.35ms | 1.18ms | 1.073 | [0.893, 1.290] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.672s | 6.671s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.669s | 6.668s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.11ms | 1.31ms | 0.796 | [0.521, 1.217] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.35ms | 50.08ms | 1.007 | [0.990, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.03ms | 49.80ms | 1.006 | [0.989, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 181.45us | 180.54us | 1.029 | [0.944, 1.122] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 41.95ms | 41.95ms | 0.990 | [0.965, 1.015] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.74ms | 41.74ms | 0.990 | [0.965, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 128.37us | 127.32us | 1.006 | [0.971, 1.042] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.25ms | 175.53ms | 1.005 | [0.988, 1.023] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.06ms | 175.34ms | 1.005 | [0.988, 1.023] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 136.68us | 136.47us | 0.988 | [0.949, 1.029] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.48ms | 148.95ms | 0.993 | [0.978, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.32ms | 148.80ms | 0.993 | [0.978, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 124.46us | 122.99us | 1.029 | [0.992, 1.067] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 390.65ms | 390.72ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 390.51ms | 390.60ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 83.88us | 83.67us | 1.045 | [0.883, 1.237] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.58ms | 6.58ms | 0.994 | [0.970, 1.017] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.48ms | 6.48ms | 0.994 | [0.970, 1.018] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 60.34us | 61.04us | 0.982 | [0.971, 0.992] | SLOWER |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.40ms | 152.27ms | 1.054 | [0.925, 1.200] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.07ms | 148.06ms | 1.055 | [0.923, 1.205] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.26ms | 1.26ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 120.04ms | 119.74ms | 1.023 | [0.973, 1.075] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 119.33ms | 119.04ms | 1.023 | [0.973, 1.075] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 209.94us | 206.52us | 1.008 | [0.989, 1.028] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 235.41ms | 236.23ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 234.94ms | 235.76ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 220.35us | 230.13us | 0.977 | [0.930, 1.027] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 268.73ms | 269.24ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 268.32ms | 268.79ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 330.14us | 330.14us | 0.992 | [0.920, 1.070] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 568.23ms | 569.88ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 567.99ms | 569.70ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 170.48us | 155.95us | 1.065 | [0.773, 1.467] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 518.36ms | 517.90ms | 1.001 | [0.977, 1.026] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 517.90ms | 517.40ms | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 292.84us | 339.91us | 0.849 | [0.381, 1.894] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 563.27ms | 551.20ms | 1.005 | [0.975, 1.036] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 554.62ms | 550.53ms | 1.002 | [0.975, 1.030] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 289.56us | 294.80us | 1.872 | [0.269, 13.040] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.89ms | 503.07ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.78ms | 502.95ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 81.57us | 83.25us | 0.984 | [0.905, 1.071] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.35ms | 345.38ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.26ms | 345.29ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 68.72us | 69.28us | 1.000 | [0.932, 1.074] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 353.40ms | 351.41ms | 1.004 | [0.991, 1.017] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 351.88ms | 349.61ms | 1.008 | [0.998, 1.018] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 631.99us | 1.07ms | 0.362 | [0.146, 0.896] | SLOWER |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.93ms | 315.25ms | 0.995 | [0.970, 1.022] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 312.09ms | 311.40ms | 0.997 | [0.974, 1.020] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.67ms | 1.69ms | 0.845 | [0.544, 1.314] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.58ms | 96.36ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.36ms | 96.16ms | 1.003 | [0.998, 1.007] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 149.32us | 153.02us | 0.982 | [0.893, 1.079] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 205.98ms | 205.80ms | 0.998 | [0.988, 1.009] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 205.79ms | 205.62ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 153.02us | 151.62us | 1.022 | [0.342, 3.056] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 163.71ms | 161.82ms | 0.978 | [0.890, 1.075] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 45.61us | 47.21us | 0.980 | [0.895, 1.074] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 160.33ms | 158.43ms | 0.978 | [0.888, 1.077] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.52ms | 21.32ms | 1.012 | [0.997, 1.028] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 95.54ms | 94.31ms | 1.076 | [0.921, 1.258] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 44.35us | 43.65us | 1.014 | [0.987, 1.041] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 92.20ms | 90.89ms | 1.079 | [0.919, 1.266] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.68ms | 4.66ms | 1.012 | [0.990, 1.035] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 80.23ms | 79.63ms | 1.010 | [1.003, 1.018] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 35.27us | 35.76us | 0.982 | [0.946, 1.020] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.88ms | 78.26ms | 1.011 | [1.003, 1.018] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.58ms | 10.66ms | 0.996 | [0.972, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 256.61ms | 255.00ms | 1.008 | [0.992, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.05us | 48.12us | 1.055 | [0.889, 1.253] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 250.80ms | 249.37ms | 1.008 | [0.991, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 36.45ms | 36.40ms | 0.999 | [0.983, 1.015] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.30ms | 334.39ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 39.88us | 39.74us | 1.004 | [0.933, 1.081] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.25ms | 332.34ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 536.10us | 537.84us | 1.005 | [0.962, 1.051] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 68.82ms | 69.03ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 29.54us | 28.56us | 1.019 | [0.963, 1.079] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.58ms | 68.80ms | 0.997 | [0.992, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.94ms | 2.93ms | 1.006 | [0.991, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 174.67ms | 173.49ms | 1.009 | [0.985, 1.034] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 39.95us | 36.88us | 0.976 | [0.765, 1.246] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 143.85ms | 142.42ms | 1.015 | [0.991, 1.039] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.48ms | 8.51ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 125.58ms | 123.97ms | 1.013 | [1.008, 1.017] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 42.88us | 42.88us | 1.009 | [0.975, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 122.77ms | 121.21ms | 1.012 | [1.008, 1.016] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.17ms | 3.15ms | 1.009 | [1.000, 1.018] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.13ms | 57.80ms | 1.006 | [0.981, 1.032] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 86.25us | 85.77us | 1.009 | [0.970, 1.049] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.42ms | 52.47ms | 1.004 | [0.974, 1.036] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 257.08us | 237.74us | 1.046 | [0.939, 1.165] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.87ms | 161.76ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 28.84us | 26.96us | 1.044 | [0.978, 1.113] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.80ms | 161.69ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 98.76us | 95.61us | 0.971 | [0.812, 1.162] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.40ms | 107.42ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 30.03us | 30.03us | 0.992 | [0.939, 1.048] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.23ms | 107.27ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 535.19us | 593.51us | 0.947 | [0.861, 1.041] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 185.46ms | 184.02ms | 1.015 | [0.999, 1.032] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 40.37us | 39.74us | 1.004 | [0.854, 1.181] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 153.75ms | 151.47ms | 1.015 | [0.999, 1.031] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.48ms | 8.37ms | 1.009 | [0.979, 1.041] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 18.641s, B = 18.573s, saved = 68.05ms (1.004x)
Sum of medians (total, common cases, group expensive/): A = 3.470s, B = 3.456s, saved = 13.74ms (1.004x)
Sum of medians (total, common cases, group refine/): A = 999.22ms, B = 994.19ms, saved = 5.03ms (1.005x)
Sum of medians (total, common cases, group refine/ expensive): A = 813.10ms, B = 808.46ms, saved = 4.64ms (1.006x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 46.1 MiB | 45.8 MiB | 0.995 | 3.0% / 2.3% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 20.4 MiB | 19.7 MiB | 0.970 | 2.8% / 1.7% | MEM- |
| quad/dsg/equi-exp/b0/d7/L10 | 28.9 MiB | 28.2 MiB | 0.975 | 3.6% / 3.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.6 MiB | 26.5 MiB | 0.962 | 3.6% / 8.4% | MEM- |
| quad/dsg/equi-exp/b1/d15/L7 | 50.7 MiB | 34.3 MiB | 0.676 | 0.4% / 0.6% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 81.2 MiB | 52.5 MiB | 0.647 | 0.2% / 0.5% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 20.3 MiB | 19.6 MiB | 0.961 | 2.2% / 3.1% | MEM- |
| quad/dsg/cc-uq/b0/d7/L10 | 29.3 MiB | 29.1 MiB | 0.995 | 3.4% / 3.7% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.4 MiB | 27.5 MiB | 0.969 | 5.4% / 5.3% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 16.2 MiB | 1.002 | 3.3% / 2.5% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.2 MiB | 1.011 | 2.3% / 1.3% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 2.7% / 1.9% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 12.9 MiB | 0.995 | 0.7% / 2.2% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 1.004 | 0.3% / 1.6% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.8 MiB | 0.989 | 1.4% / 1.5% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.7 MiB | 19.1 MiB | 1.023 | 9.2% / 4.7% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.1 MiB | 0.991 | 1.2% / 3.3% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.5 MiB | 0.994 | 2.3% / 1.8% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.3 MiB | 16.4 MiB | 1.001 | 3.5% / 1.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 12.9 MiB | 13.0 MiB | 1.003 | 2.4% / 2.3% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.1 MiB | 0.987 | 0.7% / 2.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.3 MiB | 1.007 | 0.9% / 0.7% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.9 MiB | 1.005 | 2.5% / 1.4% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.9 MiB | 1.010 | 1.7% / 0.9% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 14.4 MiB | 0.897 | 1.5% / 0.7% | MEM- |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 14.0 MiB | 13.9 MiB | 0.989 | 0.8% / 0.9% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.1 MiB | 13.0 MiB | 0.993 | 1.2% / 4.1% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.1 MiB | 14.0 MiB | 0.995 | 3.4% / 4.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.9 MiB | 33.8 MiB | 1.000 | 0.5% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 33.6 MiB | 33.6 MiB | 1.000 | 0.4% / 0.5% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.0 MiB | 22.1 MiB | 1.002 | 1.4% / 0.9% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.2 MiB | 46.2 MiB | 1.001 | 0.6% / 0.7% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.5 MiB | 0.999 | 0.5% / 0.5% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.6 MiB | 1.008 | 1.9% / 2.4% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.0 MiB | 1.000 | 0.2% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 29.5 MiB | 29.5 MiB | 1.000 | 0.5% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.9 MiB | 0.999 | 1.3% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.0 MiB | 0.993 | 0.9% / 2.3% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.3 MiB | 15.3 MiB | 1.000 | 1.4% / 0.8% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.2 MiB | 204.3 MiB | 1.000 | 0.1% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 0.973; largest B/A: `interplin/dsg/equi/b1/d2/L16/p16384` 18.7 MiB -> 19.1 MiB (1.023x); 0 MEM+, 6 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.3%, 0.3%, 0.4%
Round durations (s): 106, 106, 105, 106, 105 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 528s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

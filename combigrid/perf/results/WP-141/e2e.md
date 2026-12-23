A/B `e2e`: A=`WP-141-before` B=`WP-141-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 267.91ms | 264.87ms | 1.001 | [0.897, 1.117] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 246.22ms | 245.89ms | 1.003 | [0.898, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.03ms | 16.32ms | 0.991 | [0.837, 1.174] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 245.65ms | 243.98ms | 1.006 | [0.994, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.26ms | 243.60ms | 1.006 | [0.994, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 336.14us | 336.91us | 1.011 | [0.886, 1.154] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.89ms | 488.58ms | 1.014 | [1.003, 1.024] | faster |
| quad/sg/equi-exp/b0/d7/L7 | operator | 494.44ms | 488.15ms | 1.014 | [1.003, 1.024] | faster |
| quad/sg/equi-exp/b0/d7/L7 | generation | 354.58us | 341.17us | 1.004 | [0.948, 1.064] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 907.54ms | 903.93ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 907.33ms | 903.72ms | 1.003 | [0.997, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 168.94us | 172.09us | 0.969 | [0.814, 1.154] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 244.95ms | 242.92ms | 1.007 | [1.001, 1.013] | faster |
| quad/sg/equi-exp/b1/d10/L7 | operator | 242.87ms | 240.80ms | 1.007 | [0.999, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.74ms | 1.012 | [0.837, 1.224] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 493.32ms | 490.92ms | 1.005 | [0.992, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 488.46ms | 486.07ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.58ms | 3.62ms | 0.994 | [0.887, 1.113] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.87ms | 206.94ms | 1.014 | [1.001, 1.027] | faster |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.74ms | 200.87ms | 1.014 | [1.008, 1.019] | faster |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.55ms | 4.49ms | 1.010 | [0.748, 1.365] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.388s | 2.387s | 0.999 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.388s | 2.386s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 387.20us | 371.83us | 0.737 | [0.285, 1.911] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 431.47ms | 462.28ms | 0.947 | [0.907, 0.990] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | operator | 377.22ms | 410.37ms | 0.930 | [0.880, 0.983] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | generation | 54.21ms | 51.71ms | 1.054 | [0.912, 1.218] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.46ms | 70.39ms | 1.001 | [0.964, 1.040] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.09ms | 69.31ms | 0.999 | [0.962, 1.037] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.09ms | 1.09ms | 1.109 | [0.806, 1.525] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 314.18ms | 311.20ms | 1.006 | [0.997, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 313.75ms | 310.74ms | 1.006 | [0.997, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 378.96us | 382.17us | 0.993 | [0.907, 1.089] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 689.18ms | 681.04ms | 1.012 | [1.007, 1.017] | faster |
| quad/sg/cc-uq/b0/d7/L7 | operator | 688.70ms | 680.56ms | 1.012 | [1.007, 1.017] | faster |
| quad/sg/cc-uq/b0/d7/L7 | generation | 373.72us | 369.04us | 1.007 | [0.934, 1.085] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.307s | 1.294s | 1.010 | [1.005, 1.016] | faster |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.306s | 1.293s | 1.010 | [1.005, 1.016] | faster |
| quad/sg/cc-uq/b0/d10/L4 | generation | 173.28us | 171.25us | 0.998 | [0.751, 1.326] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.11ms | 83.15ms | 1.000 | [0.981, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 82.77ms | 82.77ms | 1.000 | [0.982, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 280.97us | 270.50us | 0.980 | [0.739, 1.301] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.12ms | 166.27ms | 1.007 | [0.986, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.93ms | 166.07ms | 1.007 | [0.986, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 152.60us | 152.11us | 1.014 | [0.942, 1.092] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.102s | 1.097s | 1.008 | [1.001, 1.015] | faster |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.101s | 1.097s | 1.008 | [1.001, 1.015] | faster |
| interp/sg/cc/b0/d5/L6/p64 | generation | 180.47us | 174.74us | 1.014 | [0.809, 1.271] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 972.36ms | 971.45ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 972.18ms | 971.26ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 138.63us | 146.74us | 0.967 | [0.907, 1.032] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.613s | 1.626s | 0.994 | [0.988, 1.000] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.613s | 1.625s | 0.994 | [0.988, 1.000] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 100.57us | 100.50us | 1.001 | [0.907, 1.105] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 12.52ms | 12.34ms | 1.016 | [1.003, 1.029] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 12.39ms | 12.21ms | 1.015 | [1.003, 1.028] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 91.42us | 84.30us | 1.088 | [0.760, 1.557] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.33ms | 103.64ms | 1.003 | [0.988, 1.018] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 104.20ms | 103.50ms | 1.003 | [0.988, 1.018] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 85.62us | 85.56us | 1.022 | [0.794, 1.315] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 5.40ms | 5.38ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 5.29ms | 5.26ms | 1.006 | [0.999, 1.014] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 67.75us | 75.01us | 0.957 | [0.804, 1.139] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 666.23ms | 653.24ms | 1.018 | [0.965, 1.073] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 662.74ms | 649.77ms | 1.018 | [0.965, 1.074] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.26ms | 1.26ms | 1.010 | [0.949, 1.074] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 330.78ms | 329.17ms | 1.006 | [0.990, 1.022] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 321.25ms | 319.47ms | 1.006 | [0.983, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.56ms | 3.63ms | 0.989 | [0.964, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 98.37ms | 98.85ms | 0.999 | [0.249, 4.008] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.27ms | 17.27ms | 1.002 | [0.952, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 71.17ms | 71.22ms | 1.002 | [0.028, 36.314] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 5.79ms | 2.65ms | 1.014 | [0.037, 28.064] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.22ms | 1.22ms | 0.996 | [0.920, 1.079] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 492.59us | 431.34us | 0.749 | [0.007, 81.295] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.530s | 1.531s | 1.000 | [0.992, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.530s | 1.530s | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 176.63us | 189.62us | 0.937 | [0.654, 1.342] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.034s | 1.033s | 0.993 | [0.975, 1.012] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.033s | 0.993 | [0.975, 1.012] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 408.85us | 394.32us | 1.017 | [0.919, 1.125] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.563s | 1.562s | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 294.45us | 311.42us | 0.942 | [0.557, 1.593] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.38ms | 550.15ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.76ms | 549.53ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 289.77us | 278.39us | 1.022 | [0.983, 1.064] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.026s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.026s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 115.45us | 106.02us | 1.010 | [0.874, 1.167] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.843s | 1.846s | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.843s | 1.846s | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 302.27us | 299.97us | 0.978 | [0.872, 1.097] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.93ms | 331.96ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.85ms | 331.88ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 53.57us | 56.64us | 0.957 | [0.790, 1.159] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.155s | 1.156s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.154s | 1.154s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.04ms | 1.01ms | 1.017 | [0.990, 1.045] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.52ms | 496.95ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 492.57ms | 493.07ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.67ms | 1.67ms | 1.004 | [0.984, 1.025] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.22ms | 315.18ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.44ms | 311.36ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.71ms | 1.70ms | 1.004 | [0.991, 1.017] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.71ms | 251.20ms | 1.001 | [0.821, 1.222] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 251.49ms | 251.00ms | 1.001 | [0.825, 1.215] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 161.05us | 162.73us | 0.941 | [0.704, 1.257] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 619.16ms | 619.27ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.51ms | 617.66ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 169.78us | 167.97us | 1.029 | [0.905, 1.171] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.21ms | 72.10ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.08ms | 71.96ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 81.22us | 81.57us | 0.958 | [0.847, 1.084] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 162.77ms | 161.24ms | 1.012 | [0.959, 1.067] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 46.65us | 46.09us | 1.026 | [0.937, 1.124] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 159.40ms | 157.82ms | 1.012 | [0.959, 1.068] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.42ms | 21.41ms | 1.008 | [0.963, 1.055] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 96.53ms | 91.08ms | 1.061 | [1.054, 1.069] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 42.39us | 42.53us | 0.941 | [0.795, 1.114] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 92.91ms | 88.23ms | 1.054 | [1.046, 1.062] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.62ms | 4.63ms | 0.995 | [0.980, 1.011] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 80.06ms | 79.89ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 34.78us | 33.94us | 1.103 | [0.854, 1.425] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.58ms | 78.47ms | 1.000 | [0.992, 1.007] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.62ms | 10.56ms | 1.004 | [0.999, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 263.33ms | 251.61ms | 1.042 | [1.033, 1.051] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 47.70us | 47.28us | 1.014 | [0.952, 1.080] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 256.55ms | 245.91ms | 1.038 | [1.029, 1.048] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.62ms | 35.65ms | 0.997 | [0.991, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.54ms | 336.23ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 36.67us | 36.67us | 0.998 | [0.947, 1.053] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.87ms | 333.15ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 529.67us | 535.40us | 0.979 | [0.936, 1.024] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.03ms | 69.06ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 25.63us | 27.59us | 0.936 | [0.895, 0.978] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.80ms | 68.81ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.87ms | 2.89ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 175.01ms | 173.74ms | 1.009 | [0.985, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.32us | 38.41us | 0.951 | [0.885, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 144.22ms | 141.75ms | 1.007 | [0.983, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.43ms | 8.43ms | 0.987 | [0.953, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 124.95ms | 127.00ms | 0.989 | [0.973, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 42.39us | 41.48us | 1.142 | [0.848, 1.539] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 122.23ms | 123.96ms | 0.992 | [0.974, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.14ms | 1.006 | [0.994, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.02ms | 57.67ms | 1.001 | [0.977, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 84.79us | 84.79us | 1.009 | [0.879, 1.158] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.32ms | 52.34ms | 1.000 | [0.969, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 226.42us | 229.01us | 1.043 | [0.876, 1.241] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.73ms | 161.70ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 25.49us | 24.93us | 1.024 | [0.973, 1.078] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.67ms | 161.65ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 94.43us | 66.77us | 1.386 | [1.203, 1.596] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.31ms | 107.33ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 27.24us | 28.01us | 0.909 | [0.729, 1.134] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.18ms | 107.19ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 538.06us | 542.38us | 0.978 | [0.810, 1.181] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 186.62ms | 182.52ms | 1.018 | [1.002, 1.034] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 39.39us | 38.20us | 1.013 | [0.862, 1.191] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 153.96ms | 152.66ms | 1.011 | [0.995, 1.026] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.36ms | 8.29ms | 1.006 | [0.974, 1.039] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 239.93ms | 236.65ms | 1.012 | [0.991, 1.034] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.26ms | 72.47ms | 0.999 | [0.984, 1.015] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 51.12us | 51.47us | 1.008 | [0.937, 1.084] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 162.20ms | 158.68ms | 1.017 | [1.001, 1.034] | faster |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.50ms | 21.53ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 212.34ms | 213.03ms | 0.997 | [0.964, 1.030] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.76ms | 41.55ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 37.78us | 38.55us | 0.914 | [0.700, 1.193] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 141.27ms | 143.03ms | 0.991 | [0.960, 1.022] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.80ms | 8.86ms | 0.990 | [0.975, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.69ms | 194.90ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.94ms | 32.93ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 26.68us | 26.26us | 0.974 | [0.857, 1.108] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.72ms | 161.85ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 122.99us | 122.15us | 0.993 | [0.913, 1.079] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 13.226s, B = 13.196s, saved = 29.74ms (1.002x)
Sum of medians (total, common cases, group expensive/): A = 10.098s, B = 10.102s, saved = -3695489.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 691.37ms, B = 691.38ms, saved = -4608.0ns (1.000x)
Sum of medians (total, common cases, group refine/): A = 1.247s, B = 1.226s, saved = 21.45ms (1.017x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.221s, B = 1.218s, saved = 2.78ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 103.7 MiB | 107.4 MiB | 1.036 | 21.8% / 18.7% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.005 | 1.1% / 1.8% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 0.998 | 0.7% / 2.2% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 12.9 MiB | 1.003 | 2.5% / 0.9% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 14.0 MiB | 1.002 | 0.8% / 1.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.2 MiB | 16.3 MiB | 1.004 | 1.0% / 1.3% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.2 MiB | 0.999 | 1.7% / 1.7% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.008 | 1.2% / 1.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 172.6 MiB | 174.8 MiB | 1.013 | 6.7% / 8.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.8 MiB | 15.7 MiB | 0.995 | 3.8% / 6.3% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 0.998 | 2.3% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.003 | 1.1% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.9 MiB | 13.1 MiB | 1.013 | 3.2% / 1.0% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.8 MiB | 1.013 | 2.6% / 4.9% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.9 MiB | 1.003 | 1.3% / 0.7% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 1.5% / 2.8% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.9 MiB | 1.004 | 1.4% / 1.9% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 13.0 MiB | 12.9 MiB | 0.995 | 1.7% / 1.9% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 0.9% / 2.4% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.9 MiB | 1.003 | 3.5% / 1.9% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 1.000 | 1.3% / 3.4% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.3 MiB | 13.3 MiB | 1.003 | 2.0% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 14.9 MiB | 1.003 | 1.0% / 1.6% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.3 MiB | 13.4 MiB | 1.006 | 1.0% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.2 MiB | 13.4 MiB | 1.016 | 3.0% / 0.9% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 12.9 MiB | 13.0 MiB | 1.003 | 1.5% / 2.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.2 MiB | 1.006 | 2.0% / 1.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.2 MiB | 0.996 | 1.5% / 2.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.1 MiB | 13.2 MiB | 1.001 | 3.3% / 1.4% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.008 | 2.1% / 1.1% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.1 MiB | 13.2 MiB | 1.011 | 2.3% / 2.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.9 MiB | 13.0 MiB | 1.010 | 1.7% / 4.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.9 MiB | 14.0 MiB | 1.007 | 2.8% / 2.3% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.8 MiB | 1.010 | 1.4% / 1.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.9 MiB | 1.006 | 1.5% / 2.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 13.0 MiB | 1.012 | 1.5% / 2.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.3 MiB | 21.3 MiB | 0.999 | 1.0% / 3.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 14.0 MiB | 0.998 | 2.4% / 6.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.4 MiB | 33.6 MiB | 1.005 | 0.3% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 30.2 MiB | 0.856 | 0.2% / 0.3% | MEM- |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.0 MiB | 22.4 MiB | 1.016 | 0.6% / 0.9% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.7 MiB | 46.2 MiB | 0.828 | 0.4% / 0.3% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.7 MiB | 1.003 | 0.4% / 0.6% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.6 MiB | 14.6 MiB | 1.004 | 0.8% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.3 MiB | 1.001 | 0.4% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 29.6 MiB | 31.3 MiB | 1.057 | 1.4% / 1.0% | MEM+ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.0 MiB | 42.0 MiB | 0.999 | 1.7% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.0 MiB | 13.2 MiB | 1.011 | 0.8% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.3 MiB | 15.1 MiB | 0.990 | 3.5% / 1.7% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.3 MiB | 204.3 MiB | 1.000 | 0.3% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.8 MiB | 46.6 MiB | 0.955 | 0.7% / 0.5% | MEM- |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.7 MiB | 196.9 MiB | 1.001 | 0.2% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.1 MiB | 13.2 MiB | 1.004 | 1.6% / 2.0% | ~ |

Peak memory (common cases): geomean B/A = 0.998; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us` 29.6 MiB -> 31.3 MiB (1.057x); 1 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 118, 118, 118, 118, 118 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 590s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

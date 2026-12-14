A/B `e2e`: A=`WP-95-before` B=`WP-95-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.92ms | 253.32ms | 1.004 | [0.899, 1.120] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 240.42ms | 237.48ms | 1.002 | [0.897, 1.120] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.29ms | 15.81ms | 1.024 | [0.894, 1.174] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.77ms | 245.03ms | 1.006 | [0.986, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.33ms | 244.39ms | 1.007 | [0.987, 1.028] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 379.93us | 393.20us | 0.784 | [0.435, 1.415] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.84ms | 493.22ms | 1.005 | [0.989, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.34ms | 492.71ms | 1.005 | [0.989, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 418.21us | 422.47us | 0.988 | [0.923, 1.058] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 899.85ms | 900.26ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 899.59ms | 899.99ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 198.49us | 209.73us | 0.947 | [0.795, 1.128] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.04ms | 240.32ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.96ms | 238.24ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.70ms | 1.72ms | 1.085 | [0.811, 1.452] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.65ms | 486.06ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.77ms | 481.18ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.62ms | 3.60ms | 1.040 | [0.928, 1.165] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.51ms | 207.91ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.51ms | 201.78ms | 0.999 | [0.993, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.51ms | 4.56ms | 0.990 | [0.733, 1.338] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.381s | 2.385s | 0.999 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.380s | 2.385s | 0.999 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 415.97us | 443.56us | 0.946 | [0.851, 1.051] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 440.65ms | 414.87ms | 1.054 | [0.990, 1.121] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 383.01ms | 363.18ms | 1.069 | [1.012, 1.130] | faster |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.19ms | 51.67ms | 1.004 | [0.869, 1.160] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.12ms | 71.89ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.04ms | 70.77ms | 1.005 | [0.991, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.07ms | 0.986 | [0.939, 1.035] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.39ms | 319.65ms | 0.993 | [0.979, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.95ms | 319.13ms | 0.993 | [0.980, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 381.26us | 473.17us | 0.811 | [0.757, 0.869] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.37ms | 693.56ms | 0.990 | [0.981, 1.000] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | operator | 686.87ms | 693.04ms | 0.991 | [0.981, 1.000] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | generation | 411.29us | 448.38us | 0.926 | [0.859, 0.998] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.305s | 1.313s | 0.993 | [0.985, 1.001] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.305s | 1.313s | 0.993 | [0.985, 1.001] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 224.54us | 217.62us | 1.072 | [0.790, 1.455] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.32ms | 85.15ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.39ms | 82.25ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 636.39us | 612.08us | 1.257 | [0.677, 2.332] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.64ms | 204.55ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.91ms | 203.66ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 495.66us | 498.59us | 0.992 | [0.768, 1.279] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.179s | 1.179s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.177s | 1.177s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.02ms | 1.29ms | 0.900 | [0.759, 1.067] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.538s | 5.533s | 1.003 | [0.995, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.536s | 5.531s | 1.003 | [0.995, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.35ms | 1.38ms | 1.118 | [0.562, 2.222] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.187s | 1.188s | 0.997 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.172s | 1.174s | 0.998 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.45ms | 5.53ms | 0.978 | [0.838, 1.142] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.149s | 1.150s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.121s | 1.122s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.09ms | 13.26ms | 0.985 | [0.956, 1.015] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.20ms | 246.62ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.51ms | 245.84ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 586.17us | 682.97us | 0.853 | [0.794, 0.917] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.477s | 1.489s | 0.991 | [0.987, 0.995] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.475s | 1.487s | 0.991 | [0.987, 0.995] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.38ms | 1.18ms | 1.063 | [0.734, 1.538] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.975s | 7.060s | 0.988 | [0.982, 0.994] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.972s | 7.058s | 0.988 | [0.984, 0.992] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.22ms | 981.82us | 1.155 | [0.756, 1.766] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.03ms | 83.44ms | 1.008 | [0.989, 1.026] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.62ms | 83.13ms | 1.007 | [0.988, 1.025] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 326.79us | 261.34us | 1.270 | [1.163, 1.387] | faster |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.72ms | 167.18ms | 1.002 | [0.981, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.59ms | 166.96ms | 1.002 | [0.982, 1.023] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 91.63us | 152.81us | 0.585 | [0.526, 0.649] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.122s | 1.122s | 0.999 | [0.991, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.121s | 1.121s | 0.999 | [0.991, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 138.50us | 168.18us | 0.833 | [0.664, 1.045] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 988.02ms | 980.69ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 987.85ms | 980.52ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 127.39us | 141.43us | 0.888 | [0.829, 0.952] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.626s | 1.629s | 0.998 | [0.990, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.625s | 1.629s | 0.998 | [0.990, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 84.37us | 94.70us | 0.900 | [0.785, 1.032] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.10ms | 22.25ms | 0.993 | [0.982, 1.003] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.01ms | 22.14ms | 0.993 | [0.983, 1.004] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 57.34us | 70.05us | 0.805 | [0.562, 1.151] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.23ms | 108.10ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.10ms | 107.96ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 71.45us | 81.64us | 0.885 | [0.688, 1.139] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.46ms | 7.47ms | 0.991 | [0.960, 1.024] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.37ms | 7.37ms | 0.992 | [0.959, 1.025] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 53.57us | 58.25us | 0.923 | [0.789, 1.079] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.80ms | 51.69ms | 0.998 | [0.984, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.51ms | 51.28ms | 1.001 | [0.986, 1.015] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 165.66us | 263.79us | 0.630 | [0.586, 0.677] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.22ms | 43.11ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.04ms | 42.89ms | 1.000 | [0.989, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 88.98us | 127.25us | 0.682 | [0.626, 0.743] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | total | 180.29ms | 182.11ms | 0.988 | [0.955, 1.022] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 180.11ms | 181.92ms | 0.988 | [0.955, 1.023] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 124.46us | 138.42us | 0.890 | [0.834, 0.949] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.79ms | 151.19ms | 1.006 | [0.996, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.63ms | 151.03ms | 1.007 | [0.996, 1.018] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 109.30us | 122.08us | 0.908 | [0.847, 0.972] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 398.59ms | 395.96ms | 0.999 | [0.977, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 398.49ms | 395.85ms | 0.999 | [0.977, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 69.91us | 80.53us | 0.877 | [0.791, 0.972] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.64ms | 6.89ms | 1.021 | [0.907, 1.148] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.55ms | 6.78ms | 1.021 | [0.907, 1.150] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 53.43us | 60.06us | 0.871 | [0.792, 0.957] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 106.90ms | 105.78ms | 1.013 | [0.975, 1.052] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.34ms | 99.00ms | 1.015 | [0.974, 1.057] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.22ms | 2.33ms | 0.955 | [0.878, 1.038] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 366.27ms | 364.88ms | 1.005 | [0.976, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 365.57ms | 364.13ms | 1.006 | [0.976, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 251.85us | 286.21us | 0.897 | [0.789, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.194s | 1.192s | 1.002 | [0.979, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.194s | 1.192s | 1.002 | [0.980, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 265.60us | 299.62us | 0.911 | [0.602, 1.378] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.800s | 1.002 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.803s | 1.800s | 1.002 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 404.03us | 428.47us | 0.955 | [0.880, 1.036] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.55ms | 153.17ms | 1.016 | [0.943, 1.095] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.31ms | 149.00ms | 1.016 | [0.942, 1.097] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.17ms | 1.13ms | 1.001 | [0.905, 1.107] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.58ms | 121.37ms | 1.004 | [0.982, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.87ms | 120.63ms | 1.004 | [0.982, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 225.24us | 234.81us | 0.952 | [0.881, 1.027] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.63ms | 237.55ms | 1.007 | [0.983, 1.033] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 237.22ms | 237.12ms | 1.008 | [0.983, 1.033] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 231.80us | 258.13us | 0.906 | [0.879, 0.933] | SLOWER |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.44ms | 270.65ms | 1.007 | [0.985, 1.030] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.97ms | 270.14ms | 1.007 | [0.985, 1.030] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 376.86us | 409.76us | 0.921 | [0.874, 0.971] | SLOWER |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.54ms | 653.80ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.03ms | 650.23ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.51ms | 1.59ms | 0.946 | [0.935, 0.957] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.67ms | 324.28ms | 0.999 | [0.983, 1.015] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.40ms | 313.85ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.38ms | 4.44ms | 0.975 | [0.934, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.19ms | 20.20ms | 1.295 | [0.637, 2.634] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.07ms | 17.06ms | 0.999 | [0.950, 1.051] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.50ms | 1.51ms | 1.545 | [0.460, 5.195] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 19.58ms | 10.90ms | 3.619 | [1.156, 11.327] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 1.392 | [0.479, 4.046] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 17.94ms | 9.27ms | 4.524 | [1.236, 16.556] | faster |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.533s | 1.000 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.533s | 1.532s | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 192.97us | 202.54us | 0.958 | [0.669, 1.372] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.80ms | 569.61ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.56ms | 569.37ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 172.30us | 175.30us | 0.989 | [0.718, 1.362] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.036s | 0.998 | [0.984, 1.013] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.035s | 1.035s | 0.998 | [0.984, 1.012] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 445.59us | 452.36us | 0.988 | [0.893, 1.094] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.54ms | 520.59ms | 0.999 | [0.975, 1.024] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.03ms | 520.04ms | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 337.96us | 346.34us | 0.956 | [0.429, 2.133] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 1.003 | [0.996, 1.010] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.563s | 1.562s | 1.003 | [0.996, 1.010] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 570.04us | 570.53us | 1.008 | [0.973, 1.045] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.81ms | 551.16ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.90ms | 550.27ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 531.84us | 528.98us | 1.006 | [0.971, 1.042] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.986, 1.013] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.013] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 93.94us | 92.96us | 1.018 | [0.901, 1.151] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.08ms | 502.69ms | 1.010 | [0.983, 1.039] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.98ms | 502.59ms | 1.010 | [0.983, 1.039] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 80.32us | 82.27us | 0.979 | [0.900, 1.065] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.31ms | 819.34ms | 1.001 | [0.974, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.19ms | 819.23ms | 1.001 | [0.974, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 91.91us | 85.00us | 1.064 | [0.909, 1.245] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.20ms | 345.27ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.10ms | 345.17ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 67.12us | 69.91us | 0.954 | [0.860, 1.059] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.844s | 1.851s | 0.996 | [0.990, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.843s | 1.850s | 0.996 | [0.990, 1.002] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 583.38us | 565.36us | 1.023 | [0.998, 1.050] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.86ms | 331.99ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.79ms | 331.90ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 47.14us | 57.48us | 0.853 | [0.705, 1.033] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.103s | 1.105s | 0.999 | [0.967, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.103s | 1.105s | 0.999 | [0.967, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 83.11us | 81.99us | 1.083 | [0.928, 1.263] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.152s | 1.156s | 0.996 | [0.976, 1.017] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.150s | 1.154s | 0.996 | [0.976, 1.017] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.12ms | 1.12ms | 0.997 | [0.961, 1.033] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.56ms | 351.36ms | 0.995 | [0.987, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.13ms | 349.76ms | 0.996 | [0.992, 0.999] | SLOWER |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 629.13us | 644.00us | 0.838 | [0.507, 1.387] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.63ms | 496.97ms | 0.997 | [0.973, 1.021] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.52ms | 492.80ms | 0.997 | [0.973, 1.021] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 2.15ms | 2.17ms | 0.995 | [0.972, 1.019] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.64ms | 316.32ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.31ms | 312.05ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 2.16ms | 2.13ms | 1.009 | [0.987, 1.031] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.25ms | 253.98ms | 0.997 | [0.817, 1.216] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 253.05ms | 253.74ms | 0.997 | [0.821, 1.210] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 179.49us | 194.72us | 0.916 | [0.685, 1.223] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 97.98ms | 98.45ms | 0.995 | [0.986, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 97.75ms | 98.20ms | 0.995 | [0.991, 1.000] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 176.21us | 182.28us | 0.956 | [0.881, 1.037] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.061s | 1.064s | 0.998 | [0.884, 1.126] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.061s | 1.064s | 0.998 | [0.883, 1.127] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 192.27us | 191.50us | 1.006 | [0.883, 1.147] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.08ms | 207.72ms | 0.991 | [0.971, 1.011] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 206.88ms | 207.51ms | 0.991 | [0.971, 1.011] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 160.77us | 173.41us | 0.925 | [0.309, 2.765] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.88ms | 621.39ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 620.28ms | 619.69ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 323.15us | 259.04us | 1.124 | [0.850, 1.485] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.29ms | 72.29ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.15ms | 72.10ms | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 72.35us | 74.52us | 0.958 | [0.902, 1.017] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.27ms | 177.08ms | 0.999 | [0.911, 1.095] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.14ms | 176.95ms | 0.999 | [0.911, 1.095] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 64.88us | 68.16us | 1.022 | [0.879, 1.187] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 141.33ms | 143.38ms | 0.978 | [0.941, 1.017] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 132.47ms | 134.11ms | 0.979 | [0.938, 1.021] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 111.81us | 114.19us | 0.999 | [0.930, 1.073] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | (not in A) | 194.75ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | (not in A) | 98.80ms | - | - | new case |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | (not in A) | 95.39ms | - | - | new case |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | (not in A) | 299.92ms | - | - | new case |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | (not in A) | 334.96ms | - | - | new case |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | (not in A) | 69.83ms | - | - | new case |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | (not in A) | 187.45ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | (not in A) | 132.31ms | - | - | new case |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | (not in A) | 58.98ms | - | - | new case |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | (not in A) | 530.37ms | - | - | new case |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | (not in A) | 547.83ms | - | - | new case |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | (not in A) | 195.49ms | - | - | new case |

Sum of medians (total, common cases, group suite): A = 36.303s, B = 36.366s, saved = -63324844.0ns (0.998x)
Sum of medians (total, common cases, group expensive/): A = 15.678s, B = 15.699s, saved = -20715818.0ns (0.999x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.013s, B = 1.014s, saved = -1376797.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 105.5 MiB | 92.1 MiB | 0.873 | 19.4% / 11.8% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.4 MiB | 13.3 MiB | 0.997 | 5.7% / 2.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 13.4 MiB | 1.016 | 2.5% / 4.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.2 MiB | 13.5 MiB | 1.021 | 1.5% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.7 MiB | 14.0 MiB | 1.023 | 3.7% / 0.8% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.1 MiB | 1.000 | 1.5% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.0 MiB | 17.1 MiB | 1.006 | 1.4% / 1.5% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.3 MiB | 13.5 MiB | 1.015 | 2.1% / 1.7% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 166.4 MiB | 176.1 MiB | 1.058 | 13.0% / 12.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.2 MiB | 15.6 MiB | 1.021 | 3.8% / 5.4% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.5 MiB | 13.4 MiB | 0.996 | 3.6% / 1.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.3 MiB | 13.4 MiB | 1.003 | 3.2% / 2.2% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.3 MiB | 13.6 MiB | 1.019 | 1.8% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 46.3 MiB | 45.9 MiB | 0.993 | 2.7% / 1.4% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.8 MiB | 19.6 MiB | 0.991 | 3.3% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.4 MiB | 29.1 MiB | 0.990 | 3.1% / 9.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.8 MiB | 28.4 MiB | 1.022 | 4.9% / 2.9% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.4 MiB | 50.7 MiB | 1.005 | 0.4% / 0.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.1 MiB | 81.1 MiB | 1.000 | 0.4% / 0.5% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 20.2 MiB | 20.1 MiB | 0.997 | 3.0% / 2.5% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 29.3 MiB | 0.989 | 4.9% / 2.9% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.4 MiB | 28.2 MiB | 0.994 | 4.9% / 16.2% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.9 MiB | 15.2 MiB | 1.014 | 2.6% / 2.1% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.8 MiB | 13.0 MiB | 1.015 | 1.5% / 1.9% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.002 | 3.3% / 1.8% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.7 MiB | 12.9 MiB | 1.019 | 1.1% / 3.2% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.7 MiB | 13.0 MiB | 1.024 | 2.5% / 1.5% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.8 MiB | 12.9 MiB | 1.015 | 4.4% / 0.4% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.8 MiB | 12.9 MiB | 1.007 | 2.5% / 3.4% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.9 MiB | 1.008 | 2.6% / 2.2% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.9 MiB | 16.1 MiB | 1.011 | 2.6% / 3.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.002 | 1.4% / 3.3% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 3.0% / 1.6% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.9 MiB | 13.0 MiB | 1.008 | 2.1% / 1.5% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.9 MiB | 1.015 | 2.4% / 2.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.9 MiB | 1.018 | 1.2% / 1.1% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.6 MiB | 21.7 MiB | 1.007 | 12.0% / 7.1% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.6 MiB | 1.016 | 2.3% / 3.8% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.3 MiB | 13.5 MiB | 1.012 | 4.5% / 3.0% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 13.2 MiB | 1.008 | 2.6% / 1.9% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.8 MiB | 18.8 MiB | 0.998 | 2.7% / 5.6% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.6 MiB | 13.6 MiB | 1.001 | 2.2% / 1.3% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.2 MiB | 13.3 MiB | 1.006 | 0.9% / 2.9% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.5 MiB | 1.023 | 2.4% / 2.4% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.8 MiB | 13.9 MiB | 1.010 | 2.4% / 1.6% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.0 MiB | 15.0 MiB | 0.997 | 2.1% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.3 MiB | 13.4 MiB | 1.006 | 0.9% / 1.6% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.2 MiB | 13.2 MiB | 1.004 | 2.3% / 0.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.4 MiB | 13.4 MiB | 1.002 | 2.1% / 1.4% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.6 MiB | 13.5 MiB | 0.998 | 2.0% / 2.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.6 MiB | 1.007 | 3.2% / 2.3% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.6 MiB | 13.7 MiB | 1.005 | 2.1% / 3.0% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.0 MiB | 13.3 MiB | 1.020 | 2.7% / 3.0% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.3 MiB | 1.008 | 1.7% / 3.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.7 MiB | 12.8 MiB | 1.012 | 2.0% / 2.2% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.003 | 3.0% / 0.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.7 MiB | 12.8 MiB | 1.013 | 1.9% / 1.1% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 13.0 MiB | 1.019 | 0.9% / 3.7% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.0 MiB | 13.1 MiB | 1.008 | 3.3% / 2.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.7 MiB | 12.8 MiB | 1.012 | 1.2% / 2.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.7 MiB | 12.8 MiB | 1.013 | 1.7% / 2.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.8 MiB | 13.9 MiB | 1.003 | 2.0% / 2.9% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.0 MiB | 16.1 MiB | 1.006 | 0.6% / 1.0% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.6 MiB | 13.7 MiB | 1.008 | 1.6% / 1.0% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.9 MiB | 14.1 MiB | 1.013 | 2.6% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 13.4 MiB | 1.011 | 0.9% / 2.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.4 MiB | 13.6 MiB | 1.014 | 1.7% / 2.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.1 MiB | 13.4 MiB | 1.016 | 2.5% / 1.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.4 MiB | 14.4 MiB | 1.002 | 5.8% / 4.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.1 MiB | 21.2 MiB | 1.005 | 2.2% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.9 MiB | 13.9 MiB | 1.003 | 5.2% / 3.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.1 MiB | 14.3 MiB | 1.010 | 3.8% / 1.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.0 MiB | 59.9 MiB | 0.999 | 0.5% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | (not in A) | 35.4 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | (not in A) | 35.3 MiB | - | - | new case |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | (not in A) | 22.3 MiB | - | - | new case |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | (not in A) | 55.8 MiB | - | - | new case |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | (not in A) | 38.5 MiB | - | - | new case |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | (not in A) | 14.5 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | (not in A) | 195.0 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | (not in A) | 31.3 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | (not in A) | 41.9 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | (not in A) | 13.0 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | (not in A) | 14.4 MiB | - | - | new case |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | (not in A) | 204.5 MiB | - | - | new case |

Peak memory (common cases): geomean B/A = 1.006; largest B/A: `quad/sg/cc-uq/b0/d2/L20` 166.4 MiB -> 176.1 MiB (1.058x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 234, 235, 234, 234, 234 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1171s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

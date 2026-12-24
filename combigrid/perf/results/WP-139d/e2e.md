A/B `e2e`: A=`WP-139d-before` B=`WP-139d-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 265.89ms | 259.72ms | 1.010 | [0.905, 1.127] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 245.07ms | 243.07ms | 0.999 | [0.894, 1.116] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.77ms | 16.47ms | 0.957 | [0.860, 1.066] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.50ms | 243.42ms | 0.996 | [0.981, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.09ms | 243.02ms | 0.996 | [0.981, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 345.85us | 337.26us | 1.006 | [0.881, 1.148] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 487.77ms | 487.05ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 487.33ms | 486.67ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 348.71us | 327.20us | 1.041 | [0.983, 1.101] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 903.26ms | 894.68ms | 1.010 | [1.004, 1.016] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 903.05ms | 894.46ms | 1.010 | [1.004, 1.017] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 171.95us | 164.33us | 1.040 | [0.873, 1.238] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 242.82ms | 242.52ms | 1.005 | [0.994, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 240.75ms | 240.40ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.71ms | 1.70ms | 1.040 | [0.860, 1.257] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 490.51ms | 489.68ms | 1.001 | [0.989, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 485.73ms | 484.82ms | 1.002 | [0.987, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.59ms | 3.51ms | 1.018 | [0.909, 1.140] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.01ms | 207.22ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 200.92ms | 201.24ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.49ms | 4.37ms | 1.025 | [0.758, 1.385] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.383s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 369.32us | 351.09us | 1.054 | [0.949, 1.171] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 430.18ms | 444.72ms | 0.962 | [0.860, 1.076] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 379.48ms | 393.69ms | 0.947 | [0.832, 1.077] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 59.42ms | 51.19ms | 1.099 | [0.951, 1.270] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 70.31ms | 70.77ms | 0.997 | [0.983, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 69.24ms | 69.69ms | 0.997 | [0.984, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.06ms | 1.09ms | 0.987 | [0.949, 1.026] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 311.18ms | 314.48ms | 0.990 | [0.978, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 310.73ms | 314.05ms | 0.990 | [0.977, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 388.66us | 344.59us | 1.082 | [0.986, 1.187] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 679.26ms | 681.70ms | 0.997 | [0.991, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 678.80ms | 681.28ms | 0.997 | [0.991, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 373.72us | 329.79us | 1.137 | [1.054, 1.226] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.296s | 1.289s | 1.005 | [0.999, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.295s | 1.289s | 1.005 | [1.000, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 170.41us | 168.73us | 1.145 | [0.835, 1.571] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 73.37ms | 73.89ms | 0.994 | [0.988, 0.999] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 72.66ms | 73.19ms | 0.993 | [0.989, 0.997] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 664.26us | 684.23us | 1.038 | [0.849, 1.271] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 184.60ms | 185.02ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.03ms | 184.42ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 462.28us | 418.83us | 1.097 | [0.851, 1.416] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.083s | 1.083s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.081s | 1.081s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.25ms | 1.06ms | 1.068 | [0.860, 1.325] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.196s | 5.202s | 1.000 | [0.993, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.194s | 5.200s | 1.000 | [0.993, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.26ms | 1.41ms | 0.958 | [0.721, 1.272] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.126s | 1.129s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.109s | 1.111s | 0.998 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.89ms | 10.51ms | 0.977 | [0.837, 1.140] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.077s | 1.080s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.047s | 1.050s | 0.997 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 18.25ms | 17.96ms | 1.016 | [0.975, 1.059] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 224.13ms | 224.95ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 223.48ms | 224.31ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 542.66us | 499.57us | 1.061 | [0.988, 1.141] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.383s | 1.389s | 0.996 | [0.992, 0.999] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.382s | 1.387s | 0.996 | [0.992, 0.999] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.17ms | 1.07ms | 1.032 | [0.776, 1.371] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.684s | 6.689s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.682s | 6.687s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.15ms | 1.14ms | 1.059 | [0.693, 1.619] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.78ms | 84.56ms | 0.935 | [0.791, 1.106] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.42ms | 84.18ms | 0.936 | [0.791, 1.107] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 270.63us | 336.14us | 0.885 | [0.773, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 168.69ms | 167.89ms | 1.004 | [0.984, 1.025] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 168.50ms | 167.70ms | 1.004 | [0.984, 1.025] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 152.32us | 146.46us | 1.044 | [0.970, 1.124] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.110s | 1.103s | 0.999 | [0.981, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.110s | 1.103s | 0.999 | [0.981, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 179.77us | 172.86us | 1.024 | [0.816, 1.284] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 987.87ms | 974.70ms | 1.016 | [1.003, 1.029] | faster |
| interp/sg/cc/b0/d7/L4/p16 | operator | 987.69ms | 974.51ms | 1.016 | [1.003, 1.029] | faster |
| interp/sg/cc/b0/d7/L4/p16 | generation | 141.71us | 149.95us | 0.952 | [0.884, 1.025] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.636s | 1.620s | 1.010 | [1.005, 1.016] | faster |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.636s | 1.620s | 1.010 | [1.005, 1.016] | faster |
| interp/sg/cc/b0/d10/L2/p8 | generation | 101.13us | 98.68us | 0.967 | [0.759, 1.232] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 12.48ms | 12.55ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 12.35ms | 12.42ms | 1.000 | [0.987, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 93.52us | 86.74us | 1.096 | [0.766, 1.569] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.53ms | 104.12ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 104.40ms | 103.99ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 84.16us | 87.51us | 0.954 | [0.741, 1.228] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 5.60ms | 5.42ms | 1.068 | [0.961, 1.187] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 5.48ms | 5.31ms | 1.068 | [0.958, 1.190] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 75.85us | 70.61us | 1.056 | [0.908, 1.229] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.35ms | 50.03ms | 1.005 | [1.001, 1.010] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.03ms | 49.70ms | 1.005 | [1.000, 1.010] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 188.15us | 188.92us | 0.976 | [0.925, 1.030] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.24ms | 41.98ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.06ms | 41.80ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 131.72us | 130.53us | 1.009 | [0.953, 1.068] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.29ms | 174.48ms | 1.010 | [1.001, 1.018] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.10ms | 174.28ms | 1.010 | [1.001, 1.018] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 139.54us | 135.00us | 1.010 | [0.965, 1.056] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 149.79ms | 148.63ms | 1.008 | [1.004, 1.012] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 149.62ms | 148.48ms | 1.008 | [1.004, 1.012] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 117.61us | 116.00us | 1.013 | [0.985, 1.043] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 395.22ms | 390.14ms | 1.015 | [1.009, 1.020] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 395.11ms | 390.03ms | 1.015 | [1.009, 1.020] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 78.08us | 74.31us | 1.082 | [0.970, 1.206] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 2.75ms | 2.67ms | 0.998 | [0.750, 1.329] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 2.64ms | 2.56ms | 0.998 | [0.742, 1.342] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 62.51us | 60.48us | 1.001 | [0.894, 1.120] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.97ms | 103.86ms | 1.048 | [0.970, 1.132] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 99.40ms | 97.39ms | 1.051 | [0.967, 1.143] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.22ms | 2.26ms | 0.978 | [0.892, 1.072] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 363.72ms | 361.04ms | 1.009 | [0.984, 1.035] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 363.03ms | 360.34ms | 1.009 | [0.983, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 243.53us | 225.17us | 1.077 | [0.948, 1.225] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.187s | 1.193s | 0.997 | [0.975, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.186s | 1.193s | 0.997 | [0.975, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 237.95us | 231.87us | 1.027 | [0.679, 1.554] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.803s | 1.000 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.803s | 1.803s | 1.000 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 342.92us | 370.09us | 0.930 | [0.861, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.31ms | 152.32ms | 1.003 | [0.987, 1.019] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.11ms | 148.10ms | 1.003 | [0.986, 1.021] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.20ms | 1.27ms | 0.950 | [0.919, 0.983] | SLOWER |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 119.56ms | 119.55ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 118.81ms | 118.85ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 228.87us | 201.56us | 1.122 | [1.077, 1.169] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 235.66ms | 237.51ms | 0.993 | [0.983, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.21ms | 237.04ms | 0.994 | [0.983, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 225.45us | 215.04us | 1.041 | [0.961, 1.127] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 270.09ms | 269.19ms | 0.997 | [0.969, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.67ms | 268.75ms | 0.997 | [0.969, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 328.04us | 339.99us | 0.984 | [0.933, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 652.91ms | 666.21ms | 0.980 | [0.929, 1.034] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 649.32ms | 662.77ms | 0.980 | [0.929, 1.034] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.26ms | 1.26ms | 1.009 | [0.961, 1.061] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 328.40ms | 330.03ms | 0.995 | [0.979, 1.012] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 318.62ms | 320.52ms | 0.994 | [0.971, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.56ms | 3.52ms | 1.004 | [0.971, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.57ms | 101.24ms | 0.527 | [0.177, 1.567] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.48ms | 17.26ms | 1.011 | [0.961, 1.063] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.16ms | 77.78ms | 0.181 | [0.011, 3.028] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 3.50ms | 4.19ms | 1.469 | [0.121, 17.779] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.22ms | 1.25ms | 1.035 | [0.870, 1.231] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 462.28us | 760.29us | 1.633 | [0.053, 50.380] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.529s | 1.530s | 1.000 | [0.992, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.529s | 1.530s | 0.999 | [0.992, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 188.99us | 164.89us | 1.179 | [0.824, 1.689] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 567.65ms | 567.65ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 567.45ms | 567.47ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 163.78us | 148.83us | 1.096 | [0.795, 1.509] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.033s | 1.033s | 1.000 | [0.985, 1.015] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.032s | 1.032s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 410.17us | 404.31us | 1.031 | [0.932, 1.141] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 517.42ms | 517.33ms | 1.000 | [0.976, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 516.89ms | 516.79ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 382.59us | 382.52us | 1.076 | [0.482, 2.401] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.563s | 1.563s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 318.68us | 289.77us | 1.125 | [1.031, 1.228] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.43ms | 550.46ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.79ms | 549.86ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 285.79us | 274.96us | 1.022 | [0.960, 1.089] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.028s | 1.027s | 0.993 | [0.973, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.026s | 0.993 | [0.973, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 102.18us | 96.66us | 1.039 | [0.910, 1.187] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.96ms | 502.96ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.85ms | 502.85ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 80.53us | 76.69us | 0.992 | [0.880, 1.118] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.53ms | 819.66ms | 1.000 | [0.972, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.43ms | 819.54ms | 1.000 | [0.972, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 80.18us | 82.83us | 0.942 | [0.739, 1.200] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.10ms | 345.73ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.00ms | 345.64ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 71.38us | 68.09us | 1.074 | [0.962, 1.200] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.844s | 1.843s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.842s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 328.88us | 291.51us | 1.225 | [0.906, 1.655] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 332.00ms | 331.97ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.93ms | 331.88ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 56.29us | 55.73us | 0.956 | [0.789, 1.158] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 0.999 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 0.999 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 80.04us | 82.83us | 0.968 | [0.885, 1.060] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.155s | 1.154s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.153s | 1.153s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.02ms | 1.00ms | 1.010 | [0.981, 1.039] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 348.50ms | 348.29ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 346.82ms | 346.58ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 1.02ms | 985.87us | 1.025 | [0.965, 1.088] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 497.03ms | 496.44ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 493.09ms | 492.56ms | 0.996 | [0.973, 1.021] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.68ms | 1.69ms | 0.993 | [0.973, 1.013] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.53ms | 315.22ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.66ms | 311.42ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.70ms | 1.68ms | 1.004 | [0.980, 1.029] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.10ms | 251.45ms | 0.999 | [0.819, 1.220] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 250.87ms | 251.26ms | 0.999 | [0.824, 1.213] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 165.94us | 162.24us | 1.044 | [0.782, 1.395] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.46ms | 96.35ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.26ms | 96.15ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 158.68us | 147.92us | 1.061 | [0.978, 1.151] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.063s | 1.062s | 0.997 | [0.883, 1.126] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.062s | 1.062s | 0.997 | [0.883, 1.127] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 168.94us | 170.13us | 1.007 | [0.883, 1.147] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 205.95ms | 205.85ms | 1.000 | [0.989, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 205.74ms | 205.66ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 163.64us | 147.71us | 1.121 | [0.375, 3.351] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 619.02ms | 618.81ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.52ms | 617.21ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 178.09us | 164.33us | 1.075 | [0.946, 1.223] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.05ms | 72.21ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.91ms | 72.03ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 80.53us | 79.48us | 1.009 | [0.950, 1.072] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.34ms | 177.27ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.21ms | 177.15ms | 1.001 | [0.913, 1.097] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 66.35us | 64.88us | 1.001 | [0.861, 1.163] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 139.40ms | 138.11ms | 1.008 | [0.980, 1.037] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 130.99ms | 129.89ms | 1.006 | [0.983, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 116.36us | 120.69us | 0.962 | [0.903, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 159.67ms | 159.88ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.07us | 42.39us | 1.122 | [1.025, 1.229] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 156.18ms | 156.64ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.34ms | 21.32ms | 0.995 | [0.956, 1.035] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 88.69ms | 89.28ms | 1.020 | [0.957, 1.086] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 44.00us | 40.44us | 1.145 | [0.981, 1.337] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 85.89ms | 86.50ms | 1.020 | [0.956, 1.089] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.66ms | 4.62ms | 1.009 | [1.004, 1.014] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.58ms | 79.17ms | 1.010 | [0.996, 1.024] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 34.64us | 32.41us | 1.058 | [1.001, 1.118] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.13ms | 77.69ms | 1.010 | [0.996, 1.023] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.72ms | 10.60ms | 1.035 | [0.957, 1.119] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 256.20ms | 257.65ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.54us | 45.75us | 1.064 | [0.999, 1.133] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 249.88ms | 251.19ms | 0.997 | [0.990, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.43ms | 35.53ms | 0.993 | [0.964, 1.022] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 337.35ms | 336.06ms | 1.006 | [1.000, 1.012] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 37.30us | 35.20us | 1.205 | [0.957, 1.519] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 334.80ms | 333.42ms | 1.005 | [1.000, 1.011] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 538.33us | 533.51us | 1.000 | [0.956, 1.046] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.00ms | 68.98ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 26.26us | 25.84us | 1.091 | [0.880, 1.351] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.77ms | 68.74ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.93ms | 2.93ms | 0.996 | [0.972, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 168.99ms | 166.82ms | 1.007 | [0.983, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.32us | 37.09us | 0.972 | [0.904, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 141.03ms | 139.17ms | 1.006 | [0.981, 1.032] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.53ms | 8.58ms | 0.958 | [0.880, 1.042] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 125.34ms | 122.32ms | 1.024 | [1.018, 1.030] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 43.37us | 39.60us | 1.075 | [1.043, 1.109] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 122.36ms | 119.75ms | 1.021 | [1.015, 1.027] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.16ms | 3.12ms | 1.021 | [0.991, 1.052] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.38ms | 57.46ms | 1.001 | [0.977, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 84.65us | 81.64us | 1.065 | [0.979, 1.158] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.16ms | 52.12ms | 1.006 | [0.975, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 239.62us | 237.95us | 0.993 | [0.920, 1.072] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.52ms | 161.46ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 25.77us | 24.16us | 1.070 | [0.981, 1.168] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.47ms | 161.41ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 65.51us | 66.77us | 0.991 | [0.861, 1.142] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.29ms | 107.35ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 28.91us | 26.89us | 1.170 | [0.928, 1.476] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.12ms | 107.18ms | 0.998 | [0.993, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 568.71us | 566.48us | 0.972 | [0.872, 1.084] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 178.78ms | 178.74ms | 0.996 | [0.971, 1.022] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.32us | 35.83us | 1.024 | [0.871, 1.204] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 149.55ms | 150.26ms | 0.992 | [0.968, 1.016] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.38ms | 8.42ms | 0.997 | [0.967, 1.028] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 236.64ms | 235.01ms | 1.006 | [0.985, 1.027] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 71.96ms | 72.20ms | 0.995 | [0.979, 1.011] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 53.92us | 51.61us | 1.099 | [0.982, 1.230] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 158.95ms | 156.91ms | 1.011 | [0.997, 1.025] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.60ms | 21.43ms | 1.006 | [1.000, 1.012] | faster |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 207.49ms | 208.54ms | 0.992 | [0.960, 1.026] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.30ms | 41.76ms | 0.993 | [0.985, 1.001] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 39.25us | 36.25us | 1.160 | [0.928, 1.449] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 140.15ms | 140.88ms | 0.999 | [0.969, 1.030] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.83ms | 8.79ms | 1.002 | [0.992, 1.012] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.72ms | 194.50ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.94ms | 32.94ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 24.79us | 26.54us | 1.000 | [0.895, 1.118] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.68ms | 161.46ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 122.92us | 122.15us | 1.037 | [0.925, 1.163] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.210s, B = 35.285s, saved = -74851071.0ns (0.998x)
Sum of medians (total, common cases, group expensive/): A = 15.669s, B = 15.665s, saved = 3.33ms (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.008s, B = 1.006s, saved = 1.41ms (1.001x)
Sum of medians (total, common cases, group refine/): A = 1.227s, B = 1.226s, saved = 1.10ms (1.001x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.201s, B = 1.197s, saved = 4.30ms (1.004x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 105.5 MiB | 91.7 MiB | 0.869 | 8.5% / 17.5% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 12.8 MiB | 0.976 | 2.4% / 1.2% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 12.8 MiB | 0.974 | 1.8% / 1.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 12.7 MiB | 0.976 | 1.5% / 3.4% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.0 MiB | 13.8 MiB | 0.982 | 1.2% / 2.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.2 MiB | 16.0 MiB | 0.985 | 2.4% / 1.7% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.2 MiB | 0.996 | 1.4% / 1.1% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.992 | 2.5% / 3.7% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 180.1 MiB | 171.6 MiB | 0.953 | 5.6% / 9.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.5 MiB | 15.4 MiB | 0.992 | 2.8% / 4.3% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 12.9 MiB | 0.982 | 2.1% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 0.995 | 1.4% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 12.8 MiB | 0.991 | 0.8% / 2.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 40.5 MiB | 40.5 MiB | 1.002 | 2.0% / 3.6% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.1 MiB | 18.8 MiB | 0.987 | 5.8% / 3.6% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.5 MiB | 28.2 MiB | 0.988 | 2.7% / 4.5% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.4 MiB | 25.8 MiB | 0.978 | 6.6% / 4.6% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 34.3 MiB | 34.2 MiB | 0.997 | 0.3% / 0.9% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 52.4 MiB | 52.4 MiB | 1.001 | 0.5% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.4 MiB | 19.1 MiB | 0.984 | 1.8% / 1.6% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.7 MiB | 28.7 MiB | 1.002 | 4.9% / 3.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.6 MiB | 26.9 MiB | 0.973 | 8.9% / 3.9% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.4 MiB | 14.6 MiB | 1.014 | 2.3% / 4.2% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 13.0 MiB | 12.8 MiB | 0.989 | 0.9% / 0.8% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.8 MiB | 0.989 | 1.3% / 1.7% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.7 MiB | 0.989 | 1.0% / 3.7% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.8 MiB | 0.994 | 1.0% / 2.0% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.9 MiB | 0.999 | 2.4% / 0.7% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.7 MiB | 0.983 | 2.1% / 2.8% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 0.996 | 0.7% / 2.3% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 15.2 MiB | 0.950 | 4.1% / 2.8% | MEM- |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.0 MiB | 0.992 | 1.9% / 2.2% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.0 MiB | 1.000 | 2.1% / 1.9% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.9 MiB | 1.001 | 1.3% / 3.9% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.8 MiB | 0.992 | 2.1% / 0.7% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 0.995 | 0.9% / 1.0% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 22.4 MiB | 21.5 MiB | 0.961 | 4.1% / 6.0% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.1 MiB | 0.988 | 2.0% / 1.9% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.0 MiB | 12.8 MiB | 0.989 | 0.9% / 1.9% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.1 MiB | 13.1 MiB | 0.997 | 2.6% / 1.5% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 19.0 MiB | 19.2 MiB | 1.010 | 3.4% / 3.5% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.1 MiB | 0.992 | 2.2% / 1.6% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.7 MiB | 1.003 | 1.5% / 2.9% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.5 MiB | 16.2 MiB | 0.979 | 2.5% / 3.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.4 MiB | 13.3 MiB | 0.997 | 0.9% / 1.8% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.9 MiB | 14.9 MiB | 0.996 | 1.8% / 1.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.2 MiB | 0.984 | 1.1% / 1.8% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.1 MiB | 13.2 MiB | 1.008 | 3.6% / 3.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 12.8 MiB | 13.0 MiB | 1.014 | 2.6% / 1.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.0 MiB | 13.1 MiB | 1.002 | 1.3% / 1.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.0 MiB | 0.995 | 2.2% / 1.5% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.1 MiB | 1.003 | 1.0% / 2.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.3 MiB | 13.1 MiB | 0.987 | 3.1% / 2.7% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.3 MiB | 13.1 MiB | 0.984 | 0.9% / 1.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 13.1 MiB | 12.9 MiB | 0.986 | 2.3% / 3.2% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.7 MiB | 0.989 | 2.6% / 1.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.9 MiB | 12.8 MiB | 0.989 | 1.7% / 1.7% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.9 MiB | 12.7 MiB | 0.986 | 1.4% / 1.0% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.2 MiB | 13.1 MiB | 0.994 | 1.8% / 2.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.9 MiB | 12.8 MiB | 0.994 | 1.2% / 2.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.9 MiB | 12.8 MiB | 0.998 | 0.7% / 1.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.9 MiB | 13.9 MiB | 1.000 | 1.8% / 1.3% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 14.6 MiB | 14.5 MiB | 0.993 | 0.9% / 0.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.7 MiB | 0.990 | 1.7% / 1.2% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.8 MiB | 1.006 | 0.7% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 12.8 MiB | 0.985 | 0.6% / 1.6% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 12.9 MiB | 0.993 | 2.7% / 1.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 12.8 MiB | 0.994 | 1.8% / 1.7% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.0 MiB | 14.0 MiB | 1.000 | 3.8% / 2.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.4 MiB | 21.1 MiB | 0.986 | 1.4% / 1.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.9 MiB | 13.9 MiB | 1.005 | 4.3% / 3.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.2 MiB | 14.0 MiB | 0.990 | 4.3% / 2.9% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.1 MiB | 59.9 MiB | 0.997 | 0.6% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.9 MiB | 33.4 MiB | 0.985 | 0.7% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 30.2 MiB | 30.2 MiB | 0.999 | 0.6% / 0.3% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.1 MiB | 0.992 | 0.5% / 1.2% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.3 MiB | 55.1 MiB | 0.996 | 0.3% / 0.2% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.6 MiB | 38.6 MiB | 1.002 | 0.6% / 0.3% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.4 MiB | 0.994 | 0.6% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.1 MiB | 1.000 | 0.2% / 0.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 28.1 MiB | 0.900 | 0.8% / 0.4% | MEM- |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 42.0 MiB | 1.003 | 0.5% / 1.2% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.0 MiB | 0.990 | 1.7% / 2.2% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.3 MiB | 15.2 MiB | 0.995 | 1.3% / 0.7% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.6 MiB | 1.001 | 0.2% / 0.4% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.8 MiB | 46.4 MiB | 0.951 | 0.3% / 0.3% | MEM- |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.9 MiB | 196.7 MiB | 0.999 | 0.1% / 0.5% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 13.2 MiB | 1.003 | 1.1% / 1.0% | ~ |

Peak memory (common cases): geomean B/A = 0.989; largest B/A: `expensive/quad/sg/cc-exp/b1/d10/L4/c100us` 12.8 MiB -> 13.0 MiB (1.014x); 0 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 238, 238, 238, 238, 238 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1189s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

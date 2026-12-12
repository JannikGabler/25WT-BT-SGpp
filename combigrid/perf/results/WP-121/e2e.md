A/B `e2e`: A=`WP-121-before` B=`WP-121-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 259.59ms | 252.14ms | 1.032 | [0.925, 1.151] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 242.54ms | 234.21ms | 1.035 | [0.927, 1.156] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.80ms | 16.11ms | 0.984 | [0.872, 1.111] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.34ms | 244.90ms | 0.997 | [0.986, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.92ms | 244.50ms | 0.997 | [0.986, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 362.19us | 357.87us | 1.020 | [0.894, 1.164] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.25ms | 493.38ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.65ms | 492.78ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 510.75us | 450.61us | 1.089 | [0.968, 1.225] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 893.13ms | 899.38ms | 0.994 | [0.988, 1.000] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 892.90ms | 899.16ms | 0.994 | [0.987, 1.000] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 187.31us | 191.85us | 1.005 | [0.844, 1.197] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.35ms | 239.91ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.93ms | 237.87ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 2.07ms | 1.66ms | 1.256 | [1.039, 1.519] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.20ms | 485.60ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.87ms | 480.83ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.06ms | 3.58ms | 1.414 | [1.262, 1.584] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.15ms | 207.56ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.71ms | 201.50ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 5.86ms | 4.50ms | 1.301 | [0.963, 1.758] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.382s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.384s | 2.381s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 513.54us | 473.17us | 1.115 | [1.004, 1.239] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 434.35ms | 441.38ms | 0.983 | [0.959, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 380.24ms | 379.42ms | 0.987 | [0.951, 1.023] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 54.08ms | 52.60ms | 1.005 | [0.870, 1.161] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.61ms | 72.14ms | 0.993 | [0.979, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.55ms | 71.08ms | 0.993 | [0.981, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.04ms | 1.05ms | 0.990 | [0.948, 1.033] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 318.78ms | 319.44ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.35ms | 319.03ms | 0.998 | [0.993, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 367.99us | 349.20us | 1.038 | [0.969, 1.112] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 686.75ms | 686.62ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 686.20ms | 686.10ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 503.41us | 432.04us | 1.165 | [1.049, 1.294] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.302s | 1.311s | 1.000 | [0.976, 1.025] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.302s | 1.311s | 1.000 | [0.976, 1.025] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 195.56us | 202.40us | 0.957 | [0.720, 1.271] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.85ms | 85.65ms | 0.980 | [0.975, 0.985] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.89ms | 82.57ms | 0.981 | [0.977, 0.985] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 530.79us | 641.98us | 0.741 | [0.395, 1.389] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.19ms | 204.84ms | 0.962 | [0.958, 0.967] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.33ms | 204.01ms | 0.962 | [0.958, 0.966] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 493.92us | 469.26us | 0.965 | [0.748, 1.244] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.135s | 1.180s | 0.963 | [0.958, 0.968] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.133s | 1.178s | 0.963 | [0.959, 0.967] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.17ms | 1.01ms | 1.341 | [0.942, 1.907] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.373s | 5.534s | 0.970 | [0.967, 0.974] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.370s | 5.532s | 0.970 | [0.967, 0.974] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.36ms | 1.18ms | 1.115 | [0.840, 1.480] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.162s | 1.188s | 0.979 | [0.975, 0.982] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.145s | 1.174s | 0.975 | [0.971, 0.979] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.08ms | 5.46ms | 1.656 | [1.418, 1.932] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.137s | 1.148s | 0.990 | [0.987, 0.994] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.105s | 1.120s | 0.986 | [0.983, 0.990] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 17.26ms | 13.15ms | 1.302 | [1.264, 1.342] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.04ms | 247.52ms | 0.970 | [0.966, 0.974] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.01ms | 246.83ms | 0.969 | [0.965, 0.973] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 568.72us | 566.41us | 1.019 | [0.917, 1.132] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.434s | 1.480s | 0.972 | [0.962, 0.982] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.432s | 1.478s | 0.972 | [0.962, 0.982] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.37ms | 1.11ms | 1.256 | [1.023, 1.541] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.821s | 6.990s | 0.967 | [0.941, 0.994] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.818s | 6.988s | 0.967 | [0.941, 0.994] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 2.09ms | 1.21ms | 1.693 | [1.108, 2.588] | faster |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.14ms | 84.11ms | 1.003 | [0.984, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.69ms | 83.64ms | 1.003 | [0.984, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 343.48us | 330.49us | 1.028 | [0.921, 1.147] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.68ms | 167.77ms | 0.998 | [0.972, 1.025] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.52ms | 167.61ms | 0.998 | [0.972, 1.025] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 88.77us | 93.31us | 0.947 | [0.879, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.120s | 1.120s | 1.000 | [0.995, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.119s | 1.120s | 1.000 | [0.995, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 148.83us | 143.17us | 1.013 | [0.808, 1.270] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 987.66ms | 985.02ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 987.50ms | 984.85ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 126.13us | 132.35us | 0.960 | [0.896, 1.029] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.633s | 1.632s | 0.996 | [0.986, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.633s | 1.632s | 0.996 | [0.986, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 81.99us | 80.18us | 0.995 | [0.941, 1.053] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.16ms | 22.01ms | 1.005 | [0.995, 1.015] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.07ms | 21.91ms | 1.005 | [0.994, 1.015] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 56.50us | 57.69us | 0.992 | [0.693, 1.420] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.27ms | 107.91ms | 1.003 | [0.990, 1.017] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.15ms | 107.78ms | 1.003 | [0.990, 1.017] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 67.81us | 70.68us | 0.960 | [0.746, 1.236] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.47ms | 7.45ms | 0.997 | [0.974, 1.021] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.37ms | 7.35ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 62.93us | 52.17us | 1.208 | [1.038, 1.405] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.53ms | 52.11ms | 0.989 | [0.980, 0.998] | SLOWER |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.26ms | 51.80ms | 0.990 | [0.981, 0.998] | SLOWER |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 176.56us | 175.65us | 0.995 | [0.935, 1.058] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.67ms | 43.01ms | 0.991 | [0.987, 0.995] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.48ms | 42.81ms | 0.991 | [0.987, 0.995] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 87.16us | 88.77us | 0.945 | [0.862, 1.036] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.48ms | 178.78ms | 0.989 | [0.977, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.30ms | 178.59ms | 0.989 | [0.977, 1.001] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 129.28us | 125.43us | 1.020 | [0.966, 1.077] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 150.38ms | 151.62ms | 0.987 | [0.972, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 150.24ms | 151.47ms | 0.987 | [0.972, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 108.81us | 109.86us | 0.989 | [0.978, 1.000] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 394.36ms | 395.87ms | 1.004 | [0.983, 1.026] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 394.27ms | 395.77ms | 1.004 | [0.983, 1.026] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 65.37us | 70.61us | 0.906 | [0.841, 0.975] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.63ms | 6.63ms | 1.008 | [0.993, 1.024] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.54ms | 6.54ms | 1.009 | [0.993, 1.025] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 50.49us | 54.27us | 0.936 | [0.919, 0.955] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 107.82ms | 105.83ms | 1.021 | [0.983, 1.061] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 101.08ms | 98.67ms | 1.022 | [0.981, 1.065] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.29ms | 2.29ms | 1.012 | [0.931, 1.101] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 365.47ms | 367.56ms | 0.977 | [0.894, 1.067] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 364.78ms | 366.84ms | 0.977 | [0.894, 1.067] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 243.95us | 237.60us | 1.032 | [0.907, 1.173] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.193s | 1.187s | 1.038 | [0.944, 1.143] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.193s | 1.186s | 1.039 | [0.944, 1.143] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 239.62us | 248.56us | 0.969 | [0.640, 1.466] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.804s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.804s | 1.804s | 0.999 | [0.979, 1.020] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 405.15us | 414.51us | 0.987 | [0.913, 1.066] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 151.59ms | 152.21ms | 1.017 | [0.952, 1.085] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 147.36ms | 147.97ms | 1.017 | [0.951, 1.087] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.22ms | 1.26ms | 0.980 | [0.927, 1.036] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.44ms | 121.52ms | 1.021 | [0.983, 1.061] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.65ms | 120.83ms | 1.021 | [0.982, 1.060] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 240.67us | 226.56us | 1.092 | [1.016, 1.174] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 236.40ms | 237.18ms | 0.993 | [0.976, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.00ms | 236.76ms | 0.993 | [0.976, 1.010] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 233.55us | 224.68us | 1.031 | [0.945, 1.124] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.10ms | 270.36ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.60ms | 269.88ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 396.98us | 380.21us | 1.041 | [0.986, 1.100] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.67ms | 654.50ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.38ms | 650.53ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.74ms | 1.61ms | 1.673 | [1.616, 1.732] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.70ms | 324.72ms | 0.990 | [0.974, 1.007] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.53ms | 313.77ms | 0.999 | [0.975, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.57ms | 4.59ms | 1.663 | [1.613, 1.714] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 103.18ms | 20.56ms | 1.418 | [0.163, 12.331] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.12ms | 17.12ms | 1.005 | [0.956, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 84.11ms | 1.51ms | 3.213 | [0.024, 428.989] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 14.61ms | 14.66ms | 0.680 | [0.210, 2.206] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.21ms | 0.724 | [0.293, 1.789] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 13.24ms | 12.89ms | 0.696 | [0.204, 2.372] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.532s | 1.000 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.532s | 1.532s | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 191.99us | 188.22us | 1.024 | [0.715, 1.467] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 569.98ms | 569.76ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 569.75ms | 569.55ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 166.01us | 164.83us | 0.981 | [0.712, 1.350] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.035s | 1.000 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.034s | 1.035s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 433.43us | 434.62us | 1.011 | [0.914, 1.119] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 519.98ms | 519.93ms | 1.000 | [0.976, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 519.45ms | 519.35ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 348.02us | 350.74us | 0.791 | [0.354, 1.764] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.566s | 1.563s | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.565s | 1.562s | 1.001 | [0.998, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 738.99us | 571.93us | 1.281 | [1.246, 1.316] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.99ms | 550.85ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.14ms | 549.92ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 680.11us | 532.89us | 1.265 | [1.209, 1.324] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.026s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.026s | 1.026s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 93.80us | 93.52us | 0.962 | [0.850, 1.088] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.06ms | 502.94ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.95ms | 502.82ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 73.54us | 78.85us | 0.935 | [0.818, 1.069] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.92ms | 819.73ms | 1.002 | [0.975, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.80ms | 819.61ms | 1.002 | [0.975, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 90.17us | 86.25us | 1.093 | [0.979, 1.221] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.64ms | 345.44ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.55ms | 345.35ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 65.72us | 68.16us | 0.961 | [0.895, 1.031] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.846s | 1.846s | 0.998 | [0.994, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.845s | 1.845s | 0.999 | [0.994, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 739.48us | 592.11us | 1.236 | [1.194, 1.279] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.88ms | 331.95ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.81ms | 331.88ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 48.19us | 52.38us | 0.940 | [0.776, 1.138] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 0.999 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.104s | 0.999 | [0.968, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 89.88us | 92.75us | 0.975 | [0.824, 1.154] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.153s | 1.152s | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.150s | 1.001 | [0.981, 1.022] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.50ms | 1.11ms | 1.341 | [1.295, 1.390] | faster |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.14ms | 349.69ms | 1.002 | [0.993, 1.010] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.47ms | 348.28ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 847.59us | 610.83us | 1.348 | [1.260, 1.443] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.03ms | 496.27ms | 0.997 | [0.974, 1.021] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.66ms | 491.73ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.13ms | 2.18ms | 1.428 | [1.396, 1.459] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 314.82ms | 315.90ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.25ms | 311.36ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.12ms | 2.23ms | 1.392 | [1.318, 1.471] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 252.40ms | 252.54ms | 0.999 | [0.819, 1.219] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 252.20ms | 252.30ms | 0.999 | [0.823, 1.212] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 178.44us | 195.62us | 0.937 | [0.702, 1.252] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 97.96ms | 97.91ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 97.70ms | 97.69ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 180.82us | 172.16us | 1.039 | [0.958, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.060s | 1.060s | 1.001 | [0.886, 1.130] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.060s | 1.060s | 1.001 | [0.885, 1.131] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 189.55us | 187.38us | 1.017 | [0.892, 1.159] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.62ms | 207.10ms | 1.006 | [0.995, 1.016] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 207.42ms | 206.90ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 160.98us | 162.10us | 0.999 | [0.334, 2.988] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 621.67ms | 622.12ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 620.09ms | 620.61ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 207.85us | 192.55us | 1.038 | [0.753, 1.431] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.24ms | 72.31ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.11ms | 72.19ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 68.51us | 76.34us | 0.883 | [0.774, 1.007] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.39ms | 177.34ms | 1.000 | [0.912, 1.097] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.26ms | 177.21ms | 1.000 | [0.912, 1.097] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 64.25us | 64.32us | 1.010 | [0.869, 1.173] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 140.79ms | 139.93ms | 1.002 | [0.974, 1.031] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 132.21ms | 131.12ms | 1.004 | [0.981, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 108.81us | 112.30us | 0.960 | [0.875, 1.054] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.906s, B = 36.308s, saved = -401517306.0ns (0.989x)
Sum of medians (total, common cases, group expensive/): A = 15.682s, B = 15.679s, saved = 2.13ms (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.012s, B = 1.012s, saved = 382.41us (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 103.9 MiB | 105.3 MiB | 1.014 | 17.2% / 22.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.2 MiB | 1.014 | 2.9% / 2.6% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.002 | 2.8% / 2.8% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.0 MiB | 0.999 | 1.9% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.2 MiB | 13.6 MiB | 0.962 | 2.0% / 2.8% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 17.3 MiB | 15.9 MiB | 0.921 | 0.7% / 2.9% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 18.3 MiB | 16.6 MiB | 0.907 | 2.6% / 1.9% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.000 | 3.5% / 0.6% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 180.2 MiB | 178.9 MiB | 0.993 | 7.6% / 15.8% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.6 MiB | 15.5 MiB | 0.991 | 5.7% / 4.8% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.009 | 2.2% / 1.0% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.008 | 3.1% / 2.2% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.3 MiB | 1.006 | 1.9% / 1.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.5 MiB | 45.4 MiB | 0.998 | 2.5% / 1.4% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.4 MiB | 19.5 MiB | 1.005 | 2.5% / 3.8% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.5 MiB | 28.7 MiB | 0.973 | 3.6% / 5.1% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.8 MiB | 27.4 MiB | 0.987 | 6.0% / 6.9% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 51.9 MiB | 49.3 MiB | 0.951 | 0.3% / 0.2% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 84.8 MiB | 80.2 MiB | 0.946 | 0.3% / 0.3% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 19.6 MiB | 20.0 MiB | 1.020 | 1.9% / 4.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.9 MiB | 29.1 MiB | 1.007 | 2.0% / 3.7% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.8 MiB | 28.4 MiB | 0.985 | 7.5% / 7.4% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.7 MiB | 14.9 MiB | 1.011 | 3.0% / 2.7% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.7 MiB | 12.7 MiB | 0.999 | 1.7% / 1.7% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 1.004 | 1.2% / 0.8% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.5 MiB | 0.995 | 3.2% / 0.8% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.6 MiB | 0.999 | 1.4% / 2.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.7 MiB | 12.8 MiB | 1.002 | 1.6% / 1.5% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.7 MiB | 12.6 MiB | 0.993 | 1.1% / 1.7% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.000 | 2.6% / 2.7% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.9 MiB | 15.9 MiB | 1.004 | 4.9% / 5.3% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.0 MiB | 1.001 | 1.5% / 0.5% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.006 | 1.0% / 3.2% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.7 MiB | 12.8 MiB | 1.006 | 2.5% / 1.1% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.6 MiB | 12.7 MiB | 1.007 | 1.2% / 1.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.7 MiB | 1.013 | 2.3% / 1.7% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.1 MiB | 21.6 MiB | 1.024 | 10.1% / 11.6% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.3 MiB | 0.993 | 1.1% / 3.1% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.1 MiB | 13.2 MiB | 1.005 | 1.4% / 1.4% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 13.0 MiB | 1.000 | 4.4% / 2.6% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.4 MiB | 19.0 MiB | 1.029 | 4.0% / 4.0% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.5 MiB | 13.4 MiB | 0.993 | 0.3% / 1.5% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 13.2 MiB | 13.2 MiB | 0.999 | 1.4% / 3.4% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.2 MiB | 1.004 | 2.5% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.2 MiB | 13.2 MiB | 0.998 | 1.5% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.6 MiB | 14.5 MiB | 0.992 | 1.3% / 1.8% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.0 MiB | 13.1 MiB | 1.010 | 2.7% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.0 MiB | 13.0 MiB | 1.004 | 2.2% / 0.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.1 MiB | 13.2 MiB | 1.007 | 2.6% / 1.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.5 MiB | 13.4 MiB | 0.995 | 3.3% / 1.7% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.3 MiB | 1.003 | 1.1% / 1.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.5 MiB | 13.5 MiB | 0.998 | 1.3% / 1.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.8 MiB | 12.9 MiB | 1.010 | 3.2% / 1.4% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.0 MiB | 13.1 MiB | 1.011 | 1.6% / 1.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.6 MiB | 12.6 MiB | 0.998 | 1.6% / 2.3% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 0.998 | 1.9% / 1.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.6 MiB | 12.5 MiB | 0.994 | 1.7% / 1.4% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.7 MiB | 12.5 MiB | 0.987 | 1.9% / 0.6% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.8 MiB | 13.0 MiB | 1.013 | 1.8% / 2.8% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.6 MiB | 12.5 MiB | 0.998 | 1.6% / 1.9% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.6 MiB | 12.6 MiB | 0.996 | 0.6% / 1.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.1 MiB | 13.5 MiB | 0.960 | 1.1% / 1.3% | MEM- |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.2 MiB | 15.6 MiB | 0.965 | 0.4% / 1.2% | MEM- |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.2 MiB | 13.6 MiB | 1.030 | 3.5% / 0.3% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.4 MiB | 13.8 MiB | 1.025 | 0.8% / 2.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.2 MiB | 1.014 | 1.7% / 1.2% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.4 MiB | 13.3 MiB | 0.999 | 1.3% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.0 MiB | 1.001 | 2.6% / 1.5% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.0 MiB | 14.2 MiB | 1.010 | 3.4% / 3.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.0 MiB | 21.0 MiB | 1.002 | 6.2% / 2.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.8 MiB | 13.8 MiB | 1.005 | 6.8% / 5.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.9 MiB | 13.7 MiB | 0.981 | 6.1% / 4.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.7 MiB | 59.9 MiB | 1.003 | 0.6% / 0.5% | ~ |

Peak memory (common cases): geomean B/A = 0.997; largest B/A: `expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us` 13.2 MiB -> 13.6 MiB (1.030x); 0 MEM+, 7 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.2%, 0.2%, 0.1%
Round durations (s): 226, 226, 227, 227, 226 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1132s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

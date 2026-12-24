A/B `e2e`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 261.13ms | 263.27ms | 0.994 | [0.891, 1.109] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 242.03ms | 242.38ms | 0.997 | [0.892, 1.114] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.94ms | 15.77ms | 0.993 | [0.892, 1.106] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.63ms | 243.25ms | 1.007 | [0.996, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.23ms | 242.87ms | 1.007 | [0.996, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 323.01us | 341.52us | 0.957 | [0.839, 1.093] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 488.04ms | 488.59ms | 0.998 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 487.62ms | 488.15ms | 0.998 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 345.43us | 361.77us | 0.958 | [0.886, 1.035] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 903.13ms | 903.44ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 902.92ms | 903.23ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 172.65us | 166.99us | 0.981 | [0.824, 1.168] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 242.83ms | 242.97ms | 0.995 | [0.982, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 240.76ms | 240.93ms | 0.995 | [0.983, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.73ms | 0.969 | [0.648, 1.448] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 490.63ms | 490.46ms | 1.006 | [0.988, 1.025] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 485.82ms | 485.65ms | 1.006 | [0.988, 1.025] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.54ms | 3.56ms | 1.007 | [0.899, 1.128] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.35ms | 207.41ms | 1.004 | [0.991, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.22ms | 201.43ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.45ms | 4.48ms | 1.117 | [0.820, 1.523] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.385s | 1.000 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.384s | 1.000 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 364.99us | 372.53us | 0.964 | [0.868, 1.071] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 432.35ms | 461.45ms | 0.955 | [0.916, 0.995] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | operator | 378.97ms | 409.32ms | 0.945 | [0.895, 0.997] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.46ms | 51.40ms | 1.031 | [0.892, 1.192] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 70.26ms | 70.61ms | 0.993 | [0.979, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 69.17ms | 69.55ms | 0.993 | [0.980, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.06ms | 0.984 | [0.946, 1.024] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 311.00ms | 311.05ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 310.56ms | 310.60ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 358.70us | 385.52us | 0.944 | [0.878, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 680.61ms | 681.00ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 680.14ms | 680.53ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 369.81us | 361.22us | 1.014 | [0.940, 1.093] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.292s | 1.293s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.292s | 1.293s | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 173.28us | 176.49us | 0.963 | [0.725, 1.280] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.35ms | 73.18ms | 1.142 | [1.134, 1.150] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.24ms | 72.54ms | 1.107 | [1.102, 1.112] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 651.13us | 616.21us | 1.258 | [0.807, 1.963] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.56ms | 184.50ms | 1.005 | [1.000, 1.010] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.87ms | 183.94ms | 1.004 | [1.001, 1.008] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 446.28us | 447.33us | 0.980 | [0.759, 1.264] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.081s | 1.082s | 1.005 | [0.989, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.079s | 1.080s | 1.005 | [0.989, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.20ms | 1.14ms | 1.048 | [0.970, 1.133] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.197s | 5.196s | 1.002 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.195s | 5.194s | 1.002 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.24ms | 1.42ms | 0.936 | [0.705, 1.243] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.130s | 1.127s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.111s | 1.110s | 1.000 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 10.83ms | 10.00ms | 1.048 | [0.898, 1.224] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.083s | 1.078s | 1.005 | [1.002, 1.009] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.051s | 1.047s | 1.004 | [1.000, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 19.80ms | 18.09ms | 1.099 | [1.019, 1.185] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 225.10ms | 225.81ms | 0.993 | [0.981, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 224.22ms | 225.13ms | 0.992 | [0.980, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 512.35us | 551.04us | 0.954 | [0.888, 1.026] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.385s | 1.384s | 0.997 | [0.988, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.383s | 1.382s | 0.997 | [0.988, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.18ms | 1.26ms | 0.863 | [0.701, 1.062] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.686s | 6.684s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.684s | 6.681s | 1.001 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.28ms | 1.28ms | 0.960 | [0.628, 1.467] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.45ms | 83.89ms | 0.998 | [0.979, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.09ms | 83.58ms | 0.998 | [0.979, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 321.69us | 320.29us | 1.032 | [0.848, 1.256] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.75ms | 168.77ms | 0.932 | [0.794, 1.095] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.56ms | 168.57ms | 0.932 | [0.794, 1.095] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 149.04us | 154.00us | 0.962 | [0.878, 1.053] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.098s | 1.109s | 0.990 | [0.985, 0.995] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.098s | 1.109s | 0.990 | [0.985, 0.995] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | generation | 177.53us | 189.97us | 0.950 | [0.757, 1.191] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 971.56ms | 989.37ms | 0.982 | [0.970, 0.995] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | operator | 971.38ms | 989.17ms | 0.982 | [0.970, 0.995] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | generation | 143.80us | 146.81us | 0.976 | [0.913, 1.044] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.621s | 1.640s | 0.990 | [0.983, 0.997] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.621s | 1.640s | 0.990 | [0.983, 0.997] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | generation | 99.73us | 99.24us | 0.949 | [0.756, 1.191] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 12.37ms | 12.59ms | 0.984 | [0.977, 0.992] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 12.24ms | 12.45ms | 0.985 | [0.978, 0.992] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 83.32us | 91.63us | 0.910 | [0.636, 1.303] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 103.71ms | 104.90ms | 0.995 | [0.972, 1.018] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 103.58ms | 104.77ms | 0.995 | [0.972, 1.018] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 85.07us | 87.65us | 0.967 | [0.752, 1.245] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 5.38ms | 5.37ms | 0.959 | [0.862, 1.068] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 5.26ms | 5.25ms | 0.959 | [0.861, 1.069] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 73.33us | 76.61us | 0.969 | [0.833, 1.128] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.57ms | 50.57ms | 0.999 | [0.982, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.28ms | 50.25ms | 0.999 | [0.982, 1.017] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 187.94us | 184.52us | 1.018 | [0.998, 1.039] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.28ms | 42.20ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.08ms | 42.03ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 127.67us | 129.83us | 0.980 | [0.975, 0.985] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | total | 177.17ms | 175.92ms | 1.002 | [0.979, 1.027] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.98ms | 175.72ms | 1.002 | [0.979, 1.027] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 138.15us | 138.63us | 1.007 | [0.939, 1.080] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 149.68ms | 149.81ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 149.52ms | 149.65ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 118.31us | 115.38us | 1.015 | [0.991, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 395.22ms | 395.13ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 395.11ms | 395.01ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 75.01us | 76.76us | 0.939 | [0.783, 1.127] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 2.77ms | 2.75ms | 0.955 | [0.778, 1.173] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 2.67ms | 2.65ms | 0.953 | [0.772, 1.178] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 59.85us | 60.83us | 0.987 | [0.978, 0.995] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.55ms | 105.74ms | 1.002 | [0.964, 1.040] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 98.94ms | 99.14ms | 1.001 | [0.961, 1.044] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.25ms | 2.31ms | 1.026 | [0.875, 1.204] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 363.94ms | 362.08ms | 1.003 | [0.978, 1.029] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 363.24ms | 361.37ms | 1.003 | [0.977, 1.030] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 237.74us | 248.49us | 0.949 | [0.835, 1.079] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.195s | 1.191s | 1.007 | [0.983, 1.032] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.194s | 1.191s | 1.007 | [0.983, 1.032] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 236.69us | 243.88us | 1.064 | [0.703, 1.611] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.808s | 1.803s | 1.003 | [0.983, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.808s | 1.803s | 1.003 | [0.983, 1.024] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 343.90us | 348.23us | 0.983 | [0.910, 1.062] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.87ms | 153.04ms | 1.000 | [0.987, 1.012] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.58ms | 148.86ms | 1.000 | [0.986, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.25ms | 1.18ms | 1.024 | [0.961, 1.092] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 120.19ms | 120.04ms | 1.010 | [0.980, 1.040] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 119.48ms | 119.31ms | 1.010 | [0.981, 1.041] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 209.94us | 221.89us | 0.858 | [0.631, 1.167] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 235.54ms | 236.65ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.07ms | 236.18ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 216.65us | 230.27us | 0.926 | [0.873, 0.981] | SLOWER |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 269.25ms | 269.14ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 268.83ms | 268.71ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 322.94us | 327.62us | 0.981 | [0.960, 1.003] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 652.90ms | 651.96ms | 1.002 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 649.38ms | 648.43ms | 1.001 | [0.949, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.27ms | 1.26ms | 1.029 | [0.917, 1.154] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 328.11ms | 329.29ms | 0.998 | [0.982, 1.015] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 318.52ms | 319.57ms | 0.999 | [0.975, 1.022] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.58ms | 3.67ms | 0.983 | [0.959, 1.008] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.05ms | 20.20ms | 1.026 | [0.250, 4.207] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.24ms | 17.32ms | 0.987 | [0.938, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.17ms | 1.18ms | 1.042 | [0.027, 40.958] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 111.16ms | 5.03ms | 5.417 | [0.353, 83.120] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.23ms | 1.21ms | 0.931 | [0.386, 2.242] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 103.91ms | 493.08us | 24.688 | [0.703, 867.383] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.530s | 1.530s | 1.000 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.530s | 1.530s | 1.000 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 174.81us | 184.52us | 0.956 | [0.667, 1.369] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 567.51ms | 567.46ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 567.31ms | 567.26ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 149.46us | 163.78us | 0.931 | [0.676, 1.282] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.033s | 1.033s | 1.000 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.032s | 1.033s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 389.08us | 412.62us | 0.973 | [0.879, 1.077] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 517.21ms | 517.60ms | 0.994 | [0.969, 1.018] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 516.71ms | 517.09ms | 0.994 | [0.973, 1.014] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 338.59us | 379.80us | 0.877 | [0.393, 1.956] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.564s | 1.563s | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.562s | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 306.46us | 330.07us | 1.014 | [0.625, 1.643] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 550.37ms | 550.26ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 549.75ms | 549.61ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 284.67us | 285.30us | 0.977 | [0.934, 1.023] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.002 | [0.988, 1.016] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.002 | [0.988, 1.016] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 107.42us | 107.07us | 1.001 | [0.886, 1.132] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.96ms | 502.82ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.85ms | 502.71ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 78.36us | 81.02us | 1.008 | [0.925, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 820.08ms | 819.59ms | 1.002 | [0.975, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.96ms | 819.48ms | 1.002 | [0.975, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 91.28us | 84.44us | 1.046 | [0.937, 1.168] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.53ms | 345.31ms | 1.004 | [0.993, 1.015] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.42ms | 345.21ms | 1.004 | [0.993, 1.015] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 72.42us | 72.42us | 0.943 | [0.815, 1.092] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.843s | 1.845s | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.843s | 1.844s | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 303.74us | 295.43us | 1.041 | [0.532, 2.039] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.99ms | 331.83ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.91ms | 331.75ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 53.92us | 56.29us | 0.971 | [0.802, 1.176] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.104s | 1.104s | 1.001 | [0.969, 1.034] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.104s | 1.103s | 1.001 | [0.969, 1.034] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 82.41us | 81.43us | 1.002 | [0.914, 1.099] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.154s | 1.155s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.153s | 1.154s | 0.999 | [0.979, 1.020] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.02ms | 1.02ms | 0.987 | [0.951, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 348.37ms | 348.22ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 346.70ms | 346.55ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 1.01ms | 1.00ms | 1.005 | [0.947, 1.067] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.38ms | 497.92ms | 0.996 | [0.972, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 492.53ms | 493.94ms | 0.996 | [0.972, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.67ms | 1.68ms | 0.995 | [0.975, 1.015] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.10ms | 315.82ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.32ms | 311.98ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.70ms | 1.69ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.17ms | 251.33ms | 0.999 | [0.819, 1.220] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 250.97ms | 251.12ms | 0.999 | [0.824, 1.213] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 158.61us | 162.03us | 0.959 | [0.718, 1.281] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.44ms | 96.44ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.25ms | 96.24ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 149.74us | 156.44us | 0.951 | [0.877, 1.032] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.062s | 1.063s | 0.999 | [0.884, 1.127] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.061s | 1.063s | 0.999 | [0.884, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 167.20us | 173.21us | 0.965 | [0.846, 1.100] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 206.79ms | 206.42ms | 0.999 | [0.988, 1.009] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 206.61ms | 206.21ms | 0.999 | [0.990, 1.007] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 150.72us | 160.77us | 0.939 | [0.314, 2.809] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 618.94ms | 619.08ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.39ms | 617.50ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 169.43us | 177.33us | 0.938 | [0.825, 1.067] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.02ms | 72.04ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.88ms | 71.89ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 83.32us | 83.04us | 1.015 | [0.940, 1.096] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 177.32ms | 177.46ms | 0.997 | [0.909, 1.093] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 177.18ms | 177.33ms | 0.997 | [0.909, 1.093] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 67.68us | 67.19us | 0.954 | [0.821, 1.109] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 139.43ms | 139.33ms | 0.998 | [0.970, 1.027] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 130.54ms | 131.16ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 114.96us | 116.77us | 1.001 | [0.930, 1.078] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 161.50ms | 160.45ms | 1.023 | [0.985, 1.063] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.00us | 49.87us | 0.938 | [0.857, 1.028] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 158.15ms | 157.19ms | 1.023 | [0.984, 1.064] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.62ms | 21.31ms | 1.021 | [0.992, 1.050] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 90.48ms | 88.82ms | 1.015 | [1.008, 1.023] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 42.81us | 43.79us | 0.972 | [0.947, 0.998] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 87.70ms | 86.02ms | 1.016 | [1.008, 1.023] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.63ms | 4.63ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.51ms | 79.35ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 33.87us | 35.48us | 0.888 | [0.712, 1.109] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.17ms | 77.91ms | 1.003 | [0.995, 1.010] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.54ms | 10.64ms | 0.989 | [0.979, 0.999] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 251.39ms | 255.77ms | 0.986 | [0.967, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 47.98us | 49.52us | 0.981 | [0.921, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 246.12ms | 249.30ms | 0.991 | [0.972, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.39ms | 35.30ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.74ms | 334.31ms | 1.005 | [0.999, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 37.16us | 34.92us | 1.046 | [0.999, 1.096] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.87ms | 331.78ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 536.80us | 516.61us | 1.024 | [0.980, 1.071] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.17ms | 68.85ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 28.29us | 26.47us | 1.133 | [0.877, 1.463] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.94ms | 68.62ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.89ms | 2.91ms | 0.991 | [0.965, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 170.67ms | 169.64ms | 1.001 | [0.978, 1.026] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.67us | 36.18us | 0.990 | [0.921, 1.065] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 141.45ms | 141.26ms | 0.999 | [0.975, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.37ms | 8.52ms | 0.988 | [0.961, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.64ms | 125.47ms | 1.011 | [1.005, 1.017] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 42.81us | 41.83us | 1.066 | [0.897, 1.266] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.64ms | 122.44ms | 1.011 | [1.005, 1.017] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.13ms | 3.15ms | 0.997 | [0.928, 1.072] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.52ms | 58.06ms | 0.994 | [0.969, 1.019] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 84.16us | 84.86us | 0.964 | [0.877, 1.059] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.28ms | 52.49ms | 0.994 | [0.964, 1.026] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 226.56us | 226.63us | 0.980 | [0.907, 1.060] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.72ms | 161.78ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 24.79us | 26.19us | 0.980 | [0.918, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.66ms | 161.73ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 67.47us | 68.44us | 1.013 | [0.879, 1.166] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.45ms | 107.32ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 28.56us | 27.59us | 1.020 | [0.963, 1.080] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.29ms | 107.17ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 573.32us | 577.02us | 1.016 | [0.924, 1.118] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 179.35ms | 180.03ms | 0.995 | [0.971, 1.020] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.51us | 38.06us | 1.031 | [0.854, 1.245] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 150.05ms | 149.81ms | 0.996 | [0.972, 1.021] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.31ms | 8.35ms | 1.004 | [0.965, 1.045] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 236.10ms | 237.37ms | 0.995 | [0.975, 1.017] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.26ms | 72.00ms | 1.005 | [0.990, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 50.98us | 53.36us | 0.961 | [0.771, 1.197] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 158.28ms | 159.54ms | 0.993 | [0.979, 1.007] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.45ms | 21.55ms | 0.980 | [0.944, 1.018] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 210.52ms | 206.94ms | 1.010 | [0.977, 1.044] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.44ms | 41.22ms | 1.005 | [0.995, 1.016] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 38.90us | 38.13us | 0.961 | [0.716, 1.288] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 140.58ms | 139.30ms | 1.006 | [0.976, 1.038] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.84ms | 8.78ms | 1.001 | [0.972, 1.031] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.76ms | 194.79ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.94ms | 32.93ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 26.19us | 27.59us | 0.949 | [0.893, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.76ms | 161.77ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 121.59us | 124.74us | 1.000 | [0.919, 1.087] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.305s, B = 35.253s, saved = 51.83ms (1.001x)
Sum of medians (total, common cases, group expensive/): A = 15.667s, B = 15.670s, saved = -2868760.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.008s, B = 1.008s, saved = -198987.0ns (1.000x)
Sum of medians (total, common cases, group refine/): A = 1.224s, B = 1.225s, saved = -1031037.0ns (0.999x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.209s, B = 1.204s, saved = 4.60ms (1.004x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 99.5 MiB | 107.2 MiB | 1.078 | 17.6% / 16.9% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 13.0 MiB | 1.005 | 1.1% / 1.9% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.996 | 1.1% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 12.9 MiB | 0.998 | 1.5% / 0.9% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 14.0 MiB | 14.0 MiB | 0.999 | 2.3% / 1.9% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.3 MiB | 16.2 MiB | 0.998 | 0.8% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.3 MiB | 17.1 MiB | 0.990 | 0.9% / 1.8% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 0.994 | 2.9% / 3.0% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 176.8 MiB | 168.1 MiB | 0.951 | 7.0% / 7.1% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.4 MiB | 15.6 MiB | 1.011 | 6.2% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.006 | 3.3% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.1 MiB | 0.993 | 1.4% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.0 MiB | 1.003 | 2.0% / 1.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 46.7 MiB | 39.9 MiB | 0.853 | 1.3% / 1.3% | MEM- |
| quad/dsg/equi-exp/b0/d5/L12 | 19.6 MiB | 19.1 MiB | 0.973 | 5.6% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.4 MiB | 28.3 MiB | 0.995 | 1.8% / 1.1% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.1 MiB | 25.7 MiB | 0.986 | 8.7% / 6.5% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 34.3 MiB | 34.3 MiB | 1.001 | 0.4% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 52.5 MiB | 52.4 MiB | 0.998 | 0.2% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.7 MiB | 19.2 MiB | 0.975 | 1.2% / 1.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.6 MiB | 28.8 MiB | 1.009 | 2.5% / 4.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.1 MiB | 27.5 MiB | 1.013 | 9.7% / 2.2% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.6 MiB | 1.001 | 3.7% / 4.0% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.8 MiB | 0.995 | 2.4% / 2.0% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 1.3% / 0.9% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.9 MiB | 1.008 | 2.5% / 0.8% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 1.001 | 2.5% / 1.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 1.8% / 1.3% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.8 MiB | 0.995 | 2.7% / 2.4% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.9 MiB | 1.015 | 2.9% / 2.1% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 16.1 MiB | 1.005 | 2.1% / 3.2% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.001 | 2.6% / 1.4% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.0 MiB | 0.997 | 1.1% / 1.6% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 12.9 MiB | 0.991 | 1.1% / 2.1% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 1.002 | 1.5% / 1.3% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 1.006 | 1.0% / 1.1% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 22.4 MiB | 21.5 MiB | 0.958 | 7.4% / 4.7% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.1 MiB | 1.000 | 1.6% / 3.2% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.0 MiB | 12.9 MiB | 0.994 | 1.5% / 1.9% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.2 MiB | 13.1 MiB | 0.989 | 1.5% / 2.9% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 19.1 MiB | 19.1 MiB | 0.998 | 3.3% / 5.0% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.3 MiB | 1.006 | 1.8% / 2.8% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.7 MiB | 12.7 MiB | 0.995 | 1.8% / 1.1% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.5 MiB | 16.6 MiB | 1.010 | 3.2% / 4.9% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.3 MiB | 13.3 MiB | 1.004 | 0.5% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.0 MiB | 15.0 MiB | 1.002 | 0.8% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.2 MiB | 13.4 MiB | 1.012 | 2.7% / 1.9% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.4 MiB | 13.2 MiB | 0.989 | 2.6% / 1.5% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.0 MiB | 12.9 MiB | 0.998 | 1.9% / 1.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.1 MiB | 0.989 | 1.3% / 0.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.1 MiB | 0.993 | 1.8% / 0.5% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.3 MiB | 1.002 | 2.2% / 0.5% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.3 MiB | 1.010 | 1.4% / 2.3% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 13.2 MiB | 13.3 MiB | 1.009 | 1.4% / 1.4% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.9 MiB | 0.996 | 2.1% / 3.2% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.8 MiB | 0.991 | 1.1% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.8 MiB | 12.9 MiB | 1.005 | 1.3% / 1.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.9 MiB | 12.8 MiB | 0.994 | 0.6% / 1.0% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 13.3 MiB | 13.2 MiB | 0.999 | 3.3% / 1.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.9 MiB | 12.8 MiB | 0.996 | 1.3% / 1.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.9 MiB | 12.8 MiB | 0.991 | 1.7% / 2.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 14.0 MiB | 14.0 MiB | 0.996 | 1.2% / 2.3% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 14.6 MiB | 14.5 MiB | 0.994 | 1.8% / 1.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.8 MiB | 13.8 MiB | 1.003 | 1.4% / 1.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.9 MiB | 13.9 MiB | 1.001 | 1.1% / 2.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 13.0 MiB | 1.002 | 1.0% / 1.4% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.0 MiB | 1.004 | 1.6% / 2.0% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 12.9 MiB | 1.002 | 0.8% / 1.6% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.1 MiB | 13.9 MiB | 0.989 | 7.7% / 5.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 21.3 MiB | 21.3 MiB | 1.000 | 1.0% / 2.2% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.9 MiB | 14.0 MiB | 1.007 | 4.9% / 3.7% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.2 MiB | 14.1 MiB | 0.997 | 2.5% / 3.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 60.0 MiB | 60.0 MiB | 0.999 | 0.7% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.7 MiB | 34.0 MiB | 1.008 | 0.6% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 30.1 MiB | 30.3 MiB | 1.005 | 0.4% / 0.3% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.4 MiB | 1.004 | 1.2% / 1.1% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.1 MiB | 55.3 MiB | 1.199 | 0.5% / 0.2% | MEM+ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.6 MiB | 38.6 MiB | 1.000 | 0.4% / 0.2% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.6 MiB | 14.5 MiB | 0.996 | 1.5% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.2 MiB | 194.3 MiB | 1.001 | 0.4% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.4 MiB | 31.3 MiB | 0.999 | 0.6% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.9 MiB | 1.001 | 0.8% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.1 MiB | 1.004 | 0.9% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.2 MiB | 15.3 MiB | 1.005 | 2.2% / 1.0% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.6 MiB | 1.001 | 0.4% / 0.4% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.6 MiB | 48.8 MiB | 1.047 | 0.2% / 0.3% | MEM+ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.8 MiB | 196.7 MiB | 0.999 | 0.1% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 13.2 MiB | 1.001 | 0.9% / 3.0% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap` 46.1 MiB -> 55.3 MiB (1.199x); 2 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.1%, 0.1%, 0.1%
Round durations (s): 238, 238, 238, 237, 238 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1188s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

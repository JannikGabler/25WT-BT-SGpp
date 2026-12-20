A/B `micro`: A=`WP-139a-before` B=`WP-139a-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/global_tg/cc/b0/d5/L6 | call | 914.45us | 912.82us | 1.001 | [0.988, 1.014] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 233.76us | 233.78us | 1.000 | [0.979, 1.021] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.39ms | 39.39ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 926.67us | 925.05us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 31.88us | 31.90us | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 12.31ms | 12.34ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 5.55ms | 5.52ms | 0.998 | [0.989, 1.008] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 1.09ms | 1.09ms | 1.001 | [0.985, 1.017] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 1.29ms | 1.29ms | 0.995 | [0.982, 1.008] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 81.91us | 82.00us | 1.000 | [0.981, 1.020] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 1.64ms | 1.63ms | 1.007 | [0.982, 1.034] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 7.39us | 7.39us | 1.013 | [0.976, 1.050] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 9.25us | 9.30us | 1.007 | [0.953, 1.065] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 16.20us | 16.23us | 0.982 | [0.937, 1.028] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 4.80us | 4.81us | 1.001 | [0.966, 1.038] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 5.32us | 5.30us | 0.985 | [0.899, 1.081] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 11.44us | 11.31us | 1.020 | [0.954, 1.091] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 4.82us | 4.83us | 1.002 | [0.995, 1.009] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 5.38us | 5.35us | 0.995 | [0.938, 1.055] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 11.28us | 11.36us | 0.993 | [0.964, 1.023] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 7.19us | 7.23us | 1.003 | [0.969, 1.039] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 4.82us | 4.83us | 0.988 | [0.977, 0.999] | SLOWER |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.56us | 10.60us | 0.997 | [0.965, 1.030] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 7.67us | 7.76us | 0.969 | [0.935, 1.005] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 45.52us | 45.82us | 0.985 | [0.971, 1.000] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 193.93us | 193.38us | 0.992 | [0.961, 1.023] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 9.60us | 9.54us | 1.017 | [1.003, 1.031] | faster |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.32us | 8.41us | 0.987 | [0.969, 1.006] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 12.06us | 12.10us | 0.998 | [0.945, 1.054] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 31.86us | 31.55us | 1.006 | [0.918, 1.102] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 5.70us | 5.65us | 1.000 | [0.963, 1.039] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 19.95us | 20.08us | 0.998 | [0.968, 1.029] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 17.76us | 17.78us | 1.004 | [0.966, 1.043] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 7.24us | 7.15us | 1.025 | [1.009, 1.042] | faster |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 14.96us | 14.83us | 1.006 | [0.984, 1.029] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 12.84us | 13.11us | 1.094 | [0.818, 1.463] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 15.01us | 15.04us | 0.982 | [0.905, 1.065] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 22.79us | 22.86us | 0.999 | [0.966, 1.034] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 18.90us | 19.01us | 0.992 | [0.973, 1.011] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 227.86us | 227.41us | 1.003 | [0.974, 1.033] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 231.42us | 232.41us | 1.105 | [0.847, 1.441] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 50.90us | 49.59us | 1.024 | [0.973, 1.078] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 7.48us | 7.31us | 1.103 | [0.871, 1.397] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 12.39us | 12.48us | 0.965 | [0.884, 1.052] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 52.33us | 52.27us | 1.016 | [0.977, 1.057] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 136.74us | 136.31us | 1.003 | [0.997, 1.009] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.01us | 1.02us | 0.995 | [0.977, 1.013] | ~ (noise) |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.17us | 6.16us | 1.005 | [0.988, 1.023] | ~ (noise) |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 19.74us | 19.71us | 1.004 | [0.987, 1.021] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 3.34ms | 3.34ms | 0.996 | [0.977, 1.016] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 1.06ms | 1.06ms | 0.987 | [0.957, 1.018] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 305.21us | 302.09us | 1.020 | [0.985, 1.056] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 766.99us | 767.39us | 1.001 | [0.939, 1.067] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 38.21us | 38.07us | 0.998 | [0.950, 1.048] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 21.21ms | 21.19ms | 1.015 | [0.972, 1.060] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 3.46ms | 3.47ms | 0.997 | [0.987, 1.006] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 4.93ms | 4.95ms | 0.994 | [0.973, 1.014] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 2.45ms | 2.44ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 840.5ns | 842.1ns | 0.999 | [0.991, 1.006] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.15us | 37.18us | 0.999 | [0.990, 1.008] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 32.8ns | 32.8ns | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 197.5ns | 197.6ns | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 934.61us | 933.95us | 1.001 | [0.996, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.04ms | 1.05ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 911.39us | 912.65us | 0.997 | [0.991, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 967.76us | 968.16us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 233.60us | 233.94us | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 247.88us | 247.62us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.92ms | 40.97ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.32ms | 42.33ms | 0.991 | [0.966, 1.018] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.87ms | 1.87ms | 1.003 | [0.983, 1.024] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.08ms | 2.08ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.83ms | 1.82ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.94ms | 1.93ms | 0.986 | [0.943, 1.031] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 467.12us | 466.92us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 494.36us | 495.22us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.65ms | 81.88ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.58ms | 81.44ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.75ms | 3.75ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.67ms | 3.66ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.65ms | 3.65ms | 1.019 | [0.960, 1.081] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.66ms | 3.65ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 935.76us | 934.39us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 932.37us | 936.31us | 0.982 | [0.943, 1.022] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 163.41ms | 163.44ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 146.09ms | 145.95ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.47ms | 7.46ms | 1.000 | [0.990, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.84ms | 6.85ms | 0.889 | [0.641, 1.232] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.32ms | 7.31ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.20ms | 7.22ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.88ms | 1.88ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.84ms | 1.84ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 323.54ms | 323.70ms | 1.013 | [0.977, 1.050] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 280.40ms | 280.08ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 30.04ms | 30.26ms | 0.995 | [0.991, 0.998] | SLOWER |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.50ms | 26.47ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.58ms | 29.59ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.33ms | 28.37ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.60ms | 7.59ms | 1.011 | [0.982, 1.041] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.26ms | 7.27ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.313s | 1.320s | 0.990 | [0.983, 0.997] | SLOWER |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.040s | 1.041s | 1.000 | [0.996, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 3.807s, B = 3.815s, saved = -7384222.4ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 76, 76, 76, 77, 76 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 382s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

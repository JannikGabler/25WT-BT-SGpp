A/B `micro`: A=`WP-07-before` B=`WP-07-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/global_tg/cc/b0/d5/L6 | call | 910.13us | 908.18us | 1.003 | [0.990, 1.016] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.23us | 232.68us | 1.045 | [1.023, 1.067] | faster |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.21ms | 39.31ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 918.01us | 919.10us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.66us | 31.71us | 2.198 | [2.187, 2.209] | faster |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.65ms | 126.59ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.07ms | 62.17ms | 0.997 | [0.991, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.31ms | 1.001 | [0.952, 1.053] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.86ms | 12.87ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 822.18us | 1.351 | [1.346, 1.356] | faster |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.45ms | 18.25ms | 1.014 | [1.001, 1.028] | faster |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.38us | 4.54us | 0.965 | [0.959, 0.971] | SLOWER |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.31us | 26.42us | 0.996 | [0.991, 1.000] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.54us | 112.61us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.84us | 1.80us | 1.024 | [1.003, 1.046] | faster |
| micro/interp/sg/equi/b0/d2/L1 | call | 4.71us | 3.64us | 1.292 | [1.270, 1.314] | faster |
| micro/interp/sg/equi/b0/d3/L2 | call | 45.53us | 37.48us | 1.215 | [1.210, 1.219] | faster |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.84us | 1.81us | 1.028 | [0.998, 1.059] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 4.67us | 3.64us | 1.289 | [1.252, 1.327] | faster |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 45.40us | 37.52us | 1.211 | [1.206, 1.216] | faster |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.59us | 1.65us | 0.962 | [0.949, 0.975] | SLOWER |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.32us | 3.41us | 0.976 | [0.963, 0.990] | SLOWER |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.24us | 37.22us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 22.95us | 12.98us | 1.779 | [1.746, 1.813] | faster |
| micro/interp/sg/equi/b0/d2/L7 | call | 2.21ms | 274.05us | 8.042 | [7.980, 8.106] | faster |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 3.15ms | 2.08ms | 1.514 | [1.508, 1.520] | faster |
| micro/interp/dsg/equi/b0/d1/L0 | call | 4.19us | 3.88us | 1.076 | [1.061, 1.090] | faster |
| micro/interp/dsg/equi/b0/d2/L1 | call | 6.77us | 5.68us | 1.188 | [1.180, 1.197] | faster |
| micro/interp/dsg/equi/b0/d3/L2 | call | 25.70us | 21.56us | 1.193 | [1.182, 1.203] | faster |
| micro/interp/dsg/equi/b0/d2/L7 | call | 1.67ms | 132.96us | 12.540 | [12.467, 12.614] | faster |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 1.89us | 2.50us | 0.755 | [0.736, 0.774] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 6.99us | 7.63us | 0.916 | [0.902, 0.931] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 6.88us | 6.70us | 1.024 | [1.017, 1.032] | faster |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 4.77us | 4.84us | 0.982 | [0.973, 0.991] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 9.49us | 9.75us | 0.966 | [0.956, 0.977] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 9.34us | 8.40us | 1.112 | [1.105, 1.119] | faster |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 45.58us | 39.80us | 1.146 | [1.142, 1.150] | faster |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 29.84us | 28.16us | 1.060 | [1.053, 1.068] | faster |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 29.57us | 25.82us | 1.148 | [1.139, 1.156] | faster |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 2.20ms | 1.05ms | 1.914 | [1.464, 2.503] | faster |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 1.68ms | 916.45us | 1.835 | [1.828, 1.841] | faster |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 1.68ms | 143.97us | 11.665 | [11.585, 11.746] | faster |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 4.78us | 4.95us | 0.966 | [0.956, 0.977] | SLOWER |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 13.13us | 12.32us | 1.070 | [1.056, 1.084] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 55.37us | 51.43us | 1.081 | [1.070, 1.093] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 135.00us | 135.42us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.14us | 1.01us | 1.108 | [1.070, 1.146] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 294.33us | 6.16us | 47.855 | [47.475, 48.238] | faster |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 305.32us | 19.80us | 15.230 | [14.368, 16.144] | faster |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.91ms | 34.87ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.81ms | 10.81ms | 1.004 | [0.989, 1.020] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.07ms | 3.06ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.16ms | 5.17ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 413.06us | 257.37us | 1.612 | [1.591, 1.634] | faster |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 246.53ms | 246.64ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.27ms | 38.26ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.56ms | 52.49ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.51ms | 19.53ms | 0.991 | [0.967, 1.015] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 831.2ns | 834.8ns | 0.996 | [0.982, 1.011] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.73us | 36.87us | 1.024 | [1.015, 1.033] | faster |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 32.6ns | 32.6ns | 1.007 | [0.988, 1.026] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.9ns | 196.9ns | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d10/L2 | call | 41.05ms | 41.05ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d5/L6 | call | 1.00ms | 1.00ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/sol/interp_tg/cheb1/b0/d5/L4 | call | 478.26us | 260.34us | 1.853 | [1.814, 1.893] | faster |
| micro/sol/interp_tg/cc/b0/d2/L12 | call | 1.05ms | 1.05ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d10/L2 | call | 38.96ms | 39.71ms | 0.979 | [0.946, 1.013] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d5/L6 | call | 888.30us | 888.38us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/sol/interp_tg_integrand/cheb1/b0/d5/L4 | call | 227.00us | 227.43us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d2/L12 | call | 852.65us | 855.24us | 0.998 | [0.994, 1.001] | ~ (noise) |
| micro/sol/barycentric_1d/generic_cached_weights/n9 | call | 11.1ns | 11.0ns | 1.016 | [1.012, 1.020] | faster |
| micro/sol/barycentric_1d/generic_cached_weights/n65 | call | 84.1ns | 84.5ns | 0.996 | [0.991, 1.000] | SLOWER |
| micro/node_storage/lookup_hit/d20L6 | call | 963.6ns | 943.5ns | 1.035 | [0.969, 1.105] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 686.5ns | 648.7ns | 1.045 | [0.944, 1.157] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 255.01us | 245.00us | 1.018 | [0.937, 1.106] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 26.62us | 27.23us | 0.976 | [0.967, 0.985] | SLOWER |
| micro/node_storage/cold/cc/d2L20 | call | 68.29ms | 68.41ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.80ms | 2.79ms | 1.005 | [0.988, 1.022] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 928.42us | 928.92us | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.03ms | 1.03ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 908.36us | 907.93us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 961.41us | 963.26us | 0.988 | [0.959, 1.019] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 242.88us | 232.66us | 1.030 | [0.993, 1.069] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 256.73us | 246.46us | 1.036 | [1.021, 1.051] | faster |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.72ms | 40.73ms | 1.008 | [0.980, 1.036] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.25ms | 42.39ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.86ms | 1.86ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.07ms | 2.07ms | 0.996 | [0.992, 1.000] | SLOWER |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.81ms | 1.82ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.92ms | 1.92ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 485.08us | 465.00us | 1.046 | [1.039, 1.054] | faster |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 501.91us | 491.61us | 1.020 | [1.017, 1.024] | faster |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.61ms | 81.57ms | 0.995 | [0.979, 1.011] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.40ms | 81.16ms | 1.001 | [0.986, 1.015] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.71ms | 3.71ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.65ms | 3.65ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.63ms | 3.63ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.64ms | 3.64ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 970.27us | 930.00us | 1.043 | [1.039, 1.047] | faster |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 941.23us | 931.56us | 1.011 | [1.007, 1.015] | faster |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 162.66ms | 163.04ms | 1.005 | [0.976, 1.035] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 145.32ms | 145.21ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.44ms | 7.43ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.81ms | 6.79ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.29ms | 7.29ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.17ms | 7.14ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.95ms | 1.87ms | 1.043 | [1.040, 1.047] | faster |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.84ms | 1.83ms | 1.006 | [1.003, 1.010] | faster |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 322.30ms | 322.19ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 279.40ms | 278.90ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 29.84ms | 29.97ms | 0.954 | [0.841, 1.082] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.41ms | 26.36ms | 1.015 | [0.965, 1.067] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.41ms | 29.42ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.25ms | 28.28ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.87ms | 7.54ms | 1.044 | [1.041, 1.048] | faster |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.25ms | 7.24ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.307s | 1.307s | 1.001 | [0.988, 1.013] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.034s | 1.035s | 0.999 | [0.995, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 4.544s, B = 4.535s, saved = 8.57ms (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 87, 87, 87, 87, 87 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 433s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

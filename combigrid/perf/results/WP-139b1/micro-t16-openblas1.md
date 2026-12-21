A/B `micro`: A=`WP-139b1-before` B=`WP-139b1-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.94ms | 5.97ms | 1.004 | [0.972, 1.038] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.03ms | 3.04ms | 0.995 | [0.990, 1.001] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 14.06ms | 14.15ms | 0.993 | [0.981, 1.005] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.92ms | 5.98ms | 0.988 | [0.975, 1.002] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 14.06ms | 14.13ms | 0.997 | [0.989, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 107.69ms | 107.91ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.49ms | 44.51ms | 0.893 | [0.656, 1.217] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 18.66ms | 17.17ms | 1.094 | [1.051, 1.139] | faster |
| micro/quad/operator/equi/b0/d2/L16 | call | 12.09ms | 12.18ms | 0.991 | [0.985, 0.998] | SLOWER |
| micro/quad/operator/cc/b1/d10/L5 | call | 4.73ms | 4.73ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 10.89ms | 10.89ms | 1.018 | [0.967, 1.071] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 121.63us | 121.25us | 1.003 | [0.994, 1.011] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 118.56us | 118.81us | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 993.7ns | 966.9ns | 1.028 | [1.021, 1.034] | faster |
| micro/quadrule/cc_weights/n1025 | call | 27.98us | 27.94us | 1.000 | [0.993, 1.007] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.41ms | 1.41ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.28ms | 6.29ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.59ms | 69.62ms | 0.999 | [0.982, 1.016] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.99us | 3.97us | 1.017 | [0.976, 1.060] | ~ (noise) |
| micro/quadrule/fejer1_weights/n33 | call | 4.65us | 4.64us | 1.002 | [0.993, 1.012] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 115.40us | 115.80us | 0.996 | [0.988, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 209.14us | 209.28us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.35ms | 7.36ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.84ms | 11.82ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 32.02ms | 31.95ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.94ms | 55.63ms | 1.002 | [0.995, 1.010] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 340.01ms | 339.90ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1048577 | call | 711.69ms | 710.23ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.65ms | 30.45ms | 1.004 | [0.998, 1.011] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.05us | 1.03us | 1.022 | [1.017, 1.027] | faster |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.77us | 28.71us | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.44ms | 1.44ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.42ms | 6.39ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 73.26ms | 72.45ms | 1.004 | [0.987, 1.022] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n1023 | call | 140.7ns | 141.5ns | 0.995 | [0.992, 0.999] | SLOWER |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.65us | 25.02us | 0.984 | [0.975, 0.993] | SLOWER |
| micro/quad/operator/cc/b2/d2/L16 | call | 11.87ms | 11.00ms | 1.075 | [1.044, 1.107] | faster |
| micro/quad/operator/cc/b3/d5/L6 | call | 189.94us | 189.75us | 0.987 | [0.959, 1.016] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 182.88us | 184.48us | 0.994 | [0.944, 1.045] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 46.88ms | 44.06ms | 1.074 | [0.929, 1.241] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 418.02us | 435.33us | 0.953 | [0.933, 0.974] | SLOWER |
| micro/quad/operator/cc/b0/d3/L8 | call | 380.95us | 397.46us | 0.959 | [0.954, 0.963] | SLOWER |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 538.03us | 535.58us | 0.977 | [0.901, 1.060] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 534.59us | 529.55us | 1.018 | [0.926, 1.118] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 914.47us | 912.13us | 1.003 | [0.990, 1.016] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 234.02us | 233.94us | 1.000 | [0.979, 1.021] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.41ms | 39.44ms | 0.986 | [0.940, 1.033] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 927.76us | 926.25us | 1.006 | [0.986, 1.026] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 31.87us | 31.93us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 12.39ms | 12.36ms | 0.998 | [0.983, 1.012] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 5.53ms | 5.52ms | 0.981 | [0.925, 1.040] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 1.10ms | 1.10ms | 0.897 | [0.658, 1.224] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 1.30ms | 1.30ms | 0.995 | [0.955, 1.037] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 82.17us | 82.15us | 0.999 | [0.983, 1.016] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 1.64ms | 1.64ms | 0.993 | [0.951, 1.036] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 7.41us | 7.78us | 0.981 | [0.899, 1.071] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 9.44us | 9.39us | 0.959 | [0.854, 1.076] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 16.25us | 16.21us | 1.001 | [0.946, 1.060] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 4.82us | 7.36us | 0.642 | [0.618, 0.668] | SLOWER |
| micro/interp/sg/equi/b0/d2/L1 | call | 5.34us | 6.74us | 0.803 | [0.769, 0.840] | SLOWER |
| micro/interp/sg/equi/b0/d3/L2 | call | 11.48us | 10.86us | 0.899 | [0.567, 1.426] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 4.81us | 7.39us | 0.664 | [0.620, 0.711] | SLOWER |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 5.38us | 6.67us | 0.899 | [0.742, 1.089] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 11.47us | 10.71us | 1.074 | [1.042, 1.107] | faster |
| micro/interp/sg/cc/b0/d1/L0 | call | 7.18us | 7.28us | 0.982 | [0.955, 1.010] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 4.75us | 6.84us | 0.692 | [0.659, 0.726] | SLOWER |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.48us | 10.71us | 0.980 | [0.964, 0.996] | SLOWER |
| micro/interp/sg/equi/b0/d2/L3 | call | 7.68us | 6.88us | 1.128 | [1.067, 1.192] | faster |
| micro/interp/sg/equi/b0/d2/L7 | call | 45.51us | 44.01us | 1.027 | [1.013, 1.042] | faster |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 193.66us | 195.68us | 1.008 | [0.977, 1.039] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 10.20us | 9.00us | 1.131 | [1.117, 1.144] | faster |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.39us | 8.53us | 0.976 | [0.951, 1.001] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 12.09us | 12.17us | 1.024 | [0.931, 1.125] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 31.66us | 31.55us | 0.986 | [0.946, 1.028] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 5.64us | 10.50us | 0.530 | [0.512, 0.548] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 4.83us | 10.18us | 0.477 | [0.467, 0.487] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 20.52us | 20.76us | 0.998 | [0.980, 1.016] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 18.08us | 20.68us | 0.878 | [0.834, 0.924] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 7.15us | 34.34us | 0.212 | [0.197, 0.228] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 5.40us | 31.37us | 0.171 | [0.159, 0.184] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 14.97us | 41.43us | 0.363 | [0.357, 0.369] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 12.79us | 40.16us | 0.325 | [0.299, 0.352] | SLOWER |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 15.02us | 84.04us | 0.186 | [0.171, 0.202] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 11.36us | 68.88us | 0.167 | [0.158, 0.176] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 22.90us | 64.63us | 0.357 | [0.340, 0.374] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 18.92us | 61.47us | 0.308 | [0.292, 0.325] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 228.10us | 961.40us | 0.239 | [0.231, 0.247] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 45.45us | 935.56us | 0.048 | [0.047, 0.050] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 231.41us | 944.87us | 0.249 | [0.236, 0.262] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 48.94us | 958.00us | 0.051 | [0.050, 0.053] | SLOWER |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 7.28us | 9.66us | 0.762 | [0.748, 0.777] | SLOWER |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 5.38us | 9.51us | 0.574 | [0.550, 0.598] | SLOWER |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 12.44us | 10.63us | 1.134 | [1.031, 1.247] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 51.55us | 45.55us | 1.124 | [1.104, 1.145] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 136.12us | 135.55us | 1.004 | [1.000, 1.008] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.01us | 901.7ns | 1.123 | [1.119, 1.128] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.15us | 6.29us | 0.976 | [0.963, 0.989] | SLOWER |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 19.75us | 21.54us | 0.909 | [0.886, 0.934] | SLOWER |
| micro/interp/dsg/cc/b0/d8/L2 | call | 3.41ms | 3.38ms | 1.003 | [0.984, 1.021] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 1.06ms | 1.07ms | 0.997 | [0.980, 1.013] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 303.98us | 302.88us | 1.017 | [0.977, 1.059] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 768.19us | 768.51us | 1.002 | [0.973, 1.032] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 39.22us | 38.58us | 1.005 | [0.922, 1.096] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 21.23ms | 21.16ms | 1.007 | [1.000, 1.014] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 3.47ms | 3.46ms | 1.008 | [0.988, 1.029] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 4.94ms | 4.92ms | 1.011 | [0.991, 1.031] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 2.46ms | 2.45ms | 1.000 | [0.982, 1.018] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 841.8ns | 814.2ns | 1.032 | [1.025, 1.040] | faster |
| micro/interp/barycentric_1d/generic/n65 | call | 37.19us | 37.87us | 0.981 | [0.973, 0.990] | SLOWER |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 32.8ns | 72.4ns | 0.454 | [0.452, 0.455] | SLOWER |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 197.5ns | 265.9ns | 0.742 | [0.740, 0.745] | SLOWER |
| micro/gen/complete_closure/d20/L6 | call | 2.40ms | 2.42ms | 0.980 | [0.951, 1.010] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 99.38us | 98.41us | 0.964 | [0.778, 1.194] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 902.88us | 896.74us | 0.947 | [0.793, 1.132] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 898.05us | 916.18us | 0.917 | [0.750, 1.122] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 46.73ms | 43.94ms | 1.030 | [0.846, 1.254] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 210.36us | 216.27us | 0.970 | [0.902, 1.044] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.82ms | 3.77ms | 0.944 | [0.719, 1.239] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 1.97ms | 1.99ms | 1.108 | [0.753, 1.631] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 147.79us | 146.49us | 0.995 | [0.911, 1.086] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 838.45us | 833.51us | 1.012 | [0.984, 1.040] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 4.63ms | 7.60ms | 0.726 | [0.400, 1.317] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 65.59ms | 64.93ms | 1.044 | [0.930, 1.171] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 3.69ms | 3.69ms | 0.992 | [0.977, 1.008] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 3.69ms | 3.69ms | 1.012 | [0.992, 1.032] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 1.02ms | 1.63ms | 0.612 | [0.568, 0.659] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 4.77ms | 4.76ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 4.30ms | 4.45ms | 0.926 | [0.765, 1.122] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 32.38ms | 32.85ms | 0.994 | [0.988, 1.000] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 42.55ms | 41.85ms | 1.007 | [0.993, 1.020] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 954.5ns | 979.4ns | 0.972 | [0.894, 1.057] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 712.7ns | 717.3ns | 1.011 | [0.931, 1.097] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 12.08ms | 11.88ms | 0.990 | [0.925, 1.059] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 1.59ms | 1.52ms | 1.032 | [0.965, 1.105] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 51.11ms | 53.13ms | 0.936 | [0.764, 1.147] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 6.59ms | 5.99ms | 1.074 | [0.728, 1.584] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m1 | call | 6.31ms | 6.40ms | 0.987 | [0.979, 0.995] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m1 | call | 9.87ms | 9.61ms | 1.026 | [1.000, 1.052] | faster |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m1 | call | 33.80ms | 33.79ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m1 | call | 37.82ms | 37.80ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m1 | call | 251.05ms | 250.70ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m1 | call | 270.69ms | 270.88ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m2 | call | 12.67ms | 12.78ms | 0.993 | [0.982, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m2 | call | 15.52ms | 15.53ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m2 | call | 67.70ms | 67.47ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m2 | call | 49.08ms | 49.04ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m2 | call | 501.83ms | 501.73ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m2 | call | 348.98ms | 348.84ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m4 | call | 25.26ms | 25.50ms | 0.991 | [0.985, 0.996] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m4 | call | 24.91ms | 25.08ms | 0.909 | [0.722, 1.144] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m4 | call | 135.15ms | 134.95ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m4 | call | 77.88ms | 78.78ms | 0.988 | [0.985, 0.992] | SLOWER |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m4 | call | 1.004s | 1.004s | 0.993 | [0.973, 1.013] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m4 | call | 593.83ms | 595.19ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m8 | call | 50.80ms | 51.13ms | 0.996 | [0.980, 1.013] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m8 | call | 43.04ms | 42.94ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m8 | call | 270.20ms | 270.02ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m8 | call | 121.35ms | 121.66ms | 0.992 | [0.979, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m8 | call | 2.007s | 2.007s | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m8 | call | 943.56ms | 944.06ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m32 | call | 202.24ms | 204.16ms | 0.993 | [0.984, 1.002] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m32 | call | 160.45ms | 160.74ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m32 | call | 1.081s | 1.081s | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m32 | call | 405.83ms | 405.96ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m32 | call | 8.029s | 8.027s | 0.994 | [0.976, 1.012] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m32 | call | 3.294s | 3.305s | 0.994 | [0.974, 1.015] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 934.43us | 933.05us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.04ms | 1.05ms | 1.006 | [0.990, 1.021] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 913.09us | 912.39us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 966.33us | 968.36us | 0.998 | [0.993, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 233.56us | 233.66us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 247.97us | 247.83us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.91ms | 40.88ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.47ms | 42.31ms | 0.998 | [0.980, 1.018] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.87ms | 1.87ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.08ms | 2.08ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.83ms | 1.83ms | 0.995 | [0.961, 1.030] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.93ms | 1.94ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 467.32us | 469.00us | 0.996 | [0.993, 1.000] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 494.96us | 495.12us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.80ms | 81.83ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.43ms | 81.39ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.75ms | 3.74ms | 0.995 | [0.982, 1.008] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.67ms | 3.66ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.65ms | 3.66ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.66ms | 3.65ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 935.38us | 936.15us | 0.994 | [0.980, 1.007] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 934.55us | 934.32us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 163.36ms | 163.23ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 145.96ms | 146.30ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.48ms | 7.50ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.86ms | 6.84ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.33ms | 7.33ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.19ms | 7.22ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.88ms | 1.88ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.84ms | 1.84ms | 1.009 | [0.988, 1.030] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 323.77ms | 323.88ms | 1.193 | [0.731, 1.946] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 280.24ms | 280.49ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 30.05ms | 30.12ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.57ms | 26.48ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.56ms | 29.56ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.39ms | 28.38ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.58ms | 7.61ms | 0.992 | [0.984, 1.000] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.28ms | 7.28ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.317s | 1.319s | 1.000 | [0.992, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.041s | 1.042s | 0.998 | [0.994, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 25.830s, B = 25.845s, saved = -14736539.0ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 327, 327, 325, 326, 328 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1633s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

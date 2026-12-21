A/B `micro`: A=`WP-139b1-before` B=`WP-139b1-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.85ms | 5.90ms | 1.002 | [0.970, 1.036] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.00ms | 3.01ms | 0.992 | [0.951, 1.034] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.88ms | 14.04ms | 0.974 | [0.936, 1.013] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.85ms | 5.90ms | 0.981 | [0.961, 1.002] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.88ms | 13.98ms | 0.995 | [0.985, 1.007] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.88ms | 106.89ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 43.97ms | 44.16ms | 0.995 | [0.986, 1.004] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.43ms | 111.88ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.74ms | 99.75ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 43.96ms | 44.07ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.69ms | 106.95ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 119.51us | 119.51us | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 117.10us | 117.05us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 982.5ns | 952.9ns | 1.034 | [1.027, 1.040] | faster |
| micro/quadrule/cc_weights/n1025 | call | 27.71us | 27.69us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.40ms | 1.40ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.23ms | 6.23ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.94ms | 69.40ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.92us | 3.95us | 0.987 | [0.977, 0.997] | SLOWER |
| micro/quadrule/fejer1_weights/n33 | call | 4.64us | 4.63us | 1.002 | [0.990, 1.015] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 114.72us | 114.81us | 0.998 | [0.991, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 206.97us | 206.95us | 1.014 | [0.970, 1.060] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.30ms | 7.31ms | 1.014 | [0.971, 1.059] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.79ms | 11.77ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 32.08ms | 32.64ms | 0.993 | [0.979, 1.007] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.76ms | 57.39ms | 0.989 | [0.967, 1.011] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 345.27ms | 346.07ms | 0.994 | [0.979, 1.010] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1048577 | call | 717.42ms | 709.95ms | 1.014 | [0.982, 1.047] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.64ms | 30.54ms | 1.011 | [0.979, 1.045] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.04us | 1.02us | 1.020 | [1.015, 1.025] | faster |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.54us | 28.50us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.43ms | 1.42ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.34ms | 6.34ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 73.76ms | 73.14ms | 1.007 | [1.000, 1.014] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n1023 | call | 140.3ns | 141.2ns | 0.991 | [0.978, 1.004] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.74us | 24.90us | 0.994 | [0.981, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.60ms | 95.15ms | 0.995 | [0.991, 0.999] | SLOWER |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.61ms | 1.61ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.60ms | 0.988 | [0.944, 1.033] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.92ms | 156.50ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.41ms | 3.39ms | 1.004 | [1.001, 1.008] | faster |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.29ms | 1.006 | [1.002, 1.010] | faster |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.75ms | 4.74ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.70ms | 4.73ms | 0.992 | [0.988, 0.996] | SLOWER |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 909.97us | 908.13us | 1.002 | [0.989, 1.015] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 233.43us | 232.70us | 1.007 | [0.986, 1.029] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.31ms | 39.24ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 920.05us | 919.62us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 31.72us | 31.74us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.61ms | 127.37ms | 0.995 | [0.988, 1.001] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.19ms | 62.14ms | 1.002 | [0.995, 1.010] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.32ms | 12.29ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.87ms | 12.87ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 824.24us | 823.25us | 1.003 | [0.991, 1.014] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.27ms | 18.30ms | 0.993 | [0.967, 1.021] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.56us | 4.39us | 1.100 | [0.923, 1.311] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.47us | 26.23us | 1.016 | [0.995, 1.037] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.69us | 112.42us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.81us | 1.67us | 1.084 | [1.069, 1.100] | faster |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.67us | 3.34us | 1.099 | [1.092, 1.107] | faster |
| micro/interp/sg/equi/b0/d3/L2 | call | 37.62us | 37.05us | 1.016 | [1.011, 1.020] | faster |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.82us | 1.68us | 1.078 | [1.046, 1.111] | faster |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 3.64us | 3.35us | 1.087 | [1.080, 1.094] | faster |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 37.53us | 37.16us | 1.009 | [1.002, 1.016] | faster |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.66us | 1.66us | 0.994 | [0.986, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.43us | 3.34us | 1.028 | [1.016, 1.041] | faster |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.33us | 37.09us | 1.007 | [0.990, 1.024] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 12.92us | 12.43us | 1.041 | [1.034, 1.047] | faster |
| micro/interp/sg/equi/b0/d2/L7 | call | 273.56us | 272.76us | 1.004 | [1.001, 1.008] | faster |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 2.08ms | 2.08ms | 0.996 | [0.982, 1.009] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 3.89us | 3.89us | 1.002 | [0.994, 1.010] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.62us | 5.64us | 0.997 | [0.987, 1.006] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 21.50us | 21.54us | 0.993 | [0.973, 1.014] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 133.26us | 133.23us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 2.48us | 3.18us | 0.786 | [0.775, 0.796] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 1.80us | 3.09us | 0.582 | [0.574, 0.590] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 7.68us | 8.18us | 0.938 | [0.923, 0.954] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 6.74us | 8.18us | 0.826 | [0.815, 0.837] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 4.87us | 5.24us | 0.929 | [0.918, 0.940] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 3.66us | 5.10us | 0.719 | [0.711, 0.727] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 9.77us | 10.11us | 0.964 | [0.952, 0.976] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 8.40us | 9.93us | 0.843 | [0.835, 0.851] | SLOWER |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 39.86us | 40.00us | 1.000 | [0.992, 1.007] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 37.46us | 39.93us | 0.939 | [0.936, 0.943] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 28.30us | 28.10us | 1.005 | [0.996, 1.014] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 25.71us | 28.03us | 0.912 | [0.891, 0.934] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 1.05ms | 1.04ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 273.75us | 1.04ms | 0.259 | [0.248, 0.270] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 916.69us | 915.14us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 143.89us | 913.00us | 0.158 | [0.157, 0.158] | SLOWER |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 4.95us | 4.38us | 1.138 | [1.128, 1.148] | faster |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 3.67us | 4.26us | 0.861 | [0.851, 0.871] | SLOWER |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 12.32us | 10.55us | 1.158 | [1.134, 1.182] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 51.36us | 45.44us | 1.130 | [1.068, 1.194] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 134.95us | 133.73us | 1.007 | [1.002, 1.013] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.01us | 898.0ns | 1.119 | [1.094, 1.145] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.32us | 6.27us | 1.015 | [0.992, 1.039] | ~ (noise) |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 19.78us | 21.41us | 0.917 | [0.897, 0.937] | SLOWER |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.86ms | 34.88ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.80ms | 10.80ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.06ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.18ms | 5.17ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 258.26us | 257.29us | 1.000 | [0.992, 1.008] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 246.43ms | 246.48ms | 0.997 | [0.991, 1.002] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.27ms | 38.28ms | 0.990 | [0.961, 1.019] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.55ms | 52.42ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.47ms | 19.50ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 835.5ns | 806.0ns | 1.031 | [1.022, 1.041] | faster |
| micro/interp/barycentric_1d/generic/n65 | call | 36.86us | 37.70us | 0.962 | [0.917, 1.010] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 32.6ns | 72.1ns | 0.451 | [0.449, 0.453] | SLOWER |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.2ns | 265.2ns | 0.740 | [0.737, 0.742] | SLOWER |
| micro/gen/complete_closure/d20/L6 | call | 7.31ms | 7.27ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 376.32us | 376.53us | 0.998 | [0.992, 1.005] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.66ms | 3.66ms | 1.001 | [0.991, 1.010] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.67ms | 3.66ms | 1.004 | [0.999, 1.010] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.14ms | 68.17ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 196.31us | 198.06us | 0.997 | [0.982, 1.012] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.40ms | 16.39ms | 1.002 | [0.987, 1.017] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.94ms | 9.95ms | 0.999 | [0.977, 1.021] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 877.35us | 880.39us | 0.998 | [0.993, 1.002] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.43ms | 1.44ms | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.86ms | 2.94ms | 0.978 | [0.917, 1.043] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 170.35ms | 170.96ms | 0.986 | [0.954, 1.020] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.74ms | 9.64ms | 1.005 | [0.996, 1.014] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.71ms | 9.70ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.99ms | 3.91ms | 1.019 | [1.007, 1.032] | faster |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.39ms | 10.51ms | 0.990 | [0.980, 0.999] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.23ms | 12.32ms | 0.991 | [0.983, 0.999] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.34ms | 30.36ms | 0.995 | [0.974, 1.017] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 51.81ms | 51.87ms | 0.997 | [0.986, 1.009] | ~ (noise) |
| micro/node_storage/lookup_hit/d20L6 | call | 970.8ns | 948.9ns | 1.003 | [0.934, 1.076] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 648.5ns | 670.8ns | 0.990 | [0.933, 1.051] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 246.58us | 254.86us | 0.986 | [0.892, 1.090] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 27.23us | 26.18us | 1.051 | [1.023, 1.079] | faster |
| micro/node_storage/cold/cc/d2L20 | call | 99.71ms | 99.59ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 32.29ms | 32.15ms | 1.001 | [0.989, 1.012] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m1 | call | 6.25ms | 6.32ms | 0.989 | [0.986, 0.993] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m1 | call | 9.43ms | 9.45ms | 1.007 | [0.978, 1.037] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m1 | call | 33.77ms | 33.68ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m1 | call | 37.78ms | 37.69ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m1 | call | 250.62ms | 250.47ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m1 | call | 270.35ms | 270.56ms | 0.998 | [0.992, 1.003] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m2 | call | 12.52ms | 12.64ms | 0.991 | [0.986, 0.996] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m2 | call | 15.35ms | 15.37ms | 1.006 | [0.975, 1.038] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m2 | call | 67.46ms | 67.44ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m2 | call | 48.92ms | 48.91ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m2 | call | 500.50ms | 500.94ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m2 | call | 347.29ms | 347.11ms | 0.994 | [0.975, 1.012] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m4 | call | 25.07ms | 25.29ms | 0.991 | [0.987, 0.995] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m4 | call | 24.68ms | 24.63ms | 1.006 | [0.997, 1.014] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m4 | call | 134.99ms | 134.67ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m4 | call | 77.62ms | 77.87ms | 0.992 | [0.981, 1.003] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m4 | call | 1.002s | 1.002s | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m4 | call | 590.59ms | 591.77ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m8 | call | 49.98ms | 50.54ms | 0.983 | [0.961, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m8 | call | 42.61ms | 42.41ms | 1.007 | [1.001, 1.013] | faster |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m8 | call | 270.11ms | 269.38ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m8 | call | 120.50ms | 120.61ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m8 | call | 2.002s | 2.003s | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m8 | call | 937.27ms | 937.08ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m32 | call | 201.00ms | 202.09ms | 0.992 | [0.988, 0.997] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m32 | call | 159.23ms | 159.46ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m32 | call | 1.081s | 1.078s | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m32 | call | 402.48ms | 403.22ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m32 | call | 8.014s | 8.013s | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m32 | call | 3.277s | 3.273s | 1.004 | [0.988, 1.020] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 928.48us | 928.68us | 0.995 | [0.981, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.03ms | 1.03ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 908.00us | 906.46us | 0.997 | [0.983, 1.011] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 963.21us | 962.53us | 1.003 | [0.994, 1.013] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 232.28us | 232.33us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 246.33us | 246.57us | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.85ms | 40.75ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.23ms | 42.02ms | 1.031 | [0.958, 1.111] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.86ms | 1.86ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.07ms | 2.06ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.81ms | 1.82ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.92ms | 1.92ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 465.37us | 464.49us | 1.057 | [0.908, 1.229] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 492.12us | 492.18us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.38ms | 81.67ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.14ms | 81.26ms | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.71ms | 3.72ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.65ms | 3.64ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.63ms | 3.63ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.64ms | 3.63ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 932.08us | 929.06us | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 930.98us | 930.76us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 162.54ms | 162.66ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 145.16ms | 145.45ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.44ms | 7.42ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.81ms | 6.80ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.28ms | 7.30ms | 1.016 | [0.969, 1.065] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.16ms | 7.16ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.87ms | 1.87ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.83ms | 1.83ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 322.40ms | 322.49ms | 0.995 | [0.982, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 278.66ms | 278.91ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 29.83ms | 29.90ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.36ms | 26.29ms | 0.995 | [0.970, 1.020] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.43ms | 29.39ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.25ms | 28.27ms | 0.986 | [0.948, 1.025] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.53ms | 7.55ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.22ms | 7.22ms | 1.005 | [0.989, 1.022] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.307s | 1.308s | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.034s | 1.034s | 0.999 | [0.996, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 27.120s, B = 27.117s, saved = 2.47ms (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.8%, 1.3%, 1.7%, 1.4%
Round durations (s): 332, 332, 332, 332, 332 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1659s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

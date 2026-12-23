A/B `micro`: A=`WP-139b2-before` B=`WP-139b2-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.95ms | 5.90ms | 1.038 | [0.978, 1.103] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.00ms | 3.01ms | 0.997 | [0.991, 1.002] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 14.01ms | 14.02ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.91ms | 5.91ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 14.07ms | 14.01ms | 1.004 | [1.000, 1.008] | faster |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 111.15ms | 107.15ms | 1.104 | [0.888, 1.372] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.14ms | 43.94ms | 1.019 | [0.988, 1.052] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 112.13ms | 111.71ms | 1.125 | [0.816, 1.551] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.74ms | 99.74ms | 1.036 | [0.938, 1.144] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.03ms | 44.01ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 107.01ms | 107.17ms | 0.958 | [0.855, 1.073] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 119.75us | 119.62us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 117.09us | 116.79us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 954.8ns | 974.7ns | 0.977 | [0.967, 0.988] | SLOWER |
| micro/quadrule/cc_weights/n1025 | call | 27.74us | 27.80us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.40ms | 1.40ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.22ms | 6.25ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.40ms | 69.06ms | 1.007 | [0.995, 1.018] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.96us | 3.94us | 1.008 | [0.999, 1.016] | ~ (noise) |
| micro/quadrule/fejer1_weights/n33 | call | 4.63us | 4.60us | 1.006 | [1.003, 1.010] | faster |
| micro/quadrule/cheb1_weights/n1025 | call | 114.77us | 114.71us | 1.000 | [0.993, 1.008] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 207.41us | 207.42us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.28ms | 7.33ms | 0.995 | [0.991, 0.998] | SLOWER |
| micro/quadrule/fejer1_weights/n32769 | call | 11.71ms | 11.68ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 31.73ms | 31.58ms | 0.997 | [0.976, 1.018] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.55ms | 56.18ms | 0.988 | [0.983, 0.993] | SLOWER |
| micro/quadrule/cheb1_weights/n1048577 | call | 341.72ms | 336.75ms | 1.015 | [1.011, 1.019] | faster |
| micro/quadrule/fejer1_weights/n1048577 | call | 708.19ms | 709.75ms | 0.993 | [0.981, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.41ms | 30.22ms | 0.989 | [0.938, 1.042] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.02us | 1.02us | 1.004 | [0.965, 1.043] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.49us | 28.55us | 0.959 | [0.858, 1.072] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.44ms | 1.44ms | 1.000 | [0.990, 1.009] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.37ms | 6.34ms | 1.034 | [0.952, 1.122] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 73.07ms | 71.86ms | 0.983 | [0.900, 1.073] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n1023 | call | 140.9ns | 141.4ns | 1.003 | [0.986, 1.021] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.75us | 24.86us | 0.996 | [0.988, 1.003] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.96ms | 95.25ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.61ms | 1.61ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.60ms | 1.007 | [0.991, 1.024] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 156.22ms | 156.07ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.39ms | 3.39ms | 0.980 | [0.934, 1.029] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.29ms | 3.30ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.76ms | 4.74ms | 1.006 | [0.996, 1.016] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.71ms | 4.73ms | 0.959 | [0.855, 1.076] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 906.93us | 907.79us | 1.000 | [0.987, 1.013] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 232.65us | 232.03us | 1.002 | [0.981, 1.023] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.26ms | 39.23ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 918.54us | 918.91us | 0.999 | [0.992, 1.005] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 31.79us | 31.73us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.66ms | 126.73ms | 1.002 | [0.984, 1.020] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.27ms | 62.26ms | 0.996 | [0.978, 1.014] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.29ms | 12.32ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.88ms | 12.88ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 822.67us | 821.98us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.21ms | 18.27ms | 0.995 | [0.985, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.41us | 4.41us | 1.000 | [0.991, 1.010] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.37us | 26.30us | 0.991 | [0.958, 1.026] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.27us | 112.35us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.65us | 1.62us | 1.013 | [0.985, 1.042] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.34us | 3.40us | 0.981 | [0.958, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 37.25us | 37.14us | 1.002 | [0.997, 1.006] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.64us | 1.63us | 1.006 | [0.994, 1.017] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 3.34us | 3.44us | 0.972 | [0.953, 0.991] | SLOWER |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 37.16us | 37.29us | 0.995 | [0.988, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.65us | 1.65us | 1.003 | [0.986, 1.020] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.33us | 3.39us | 0.983 | [0.966, 1.000] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.12us | 37.24us | 0.997 | [0.991, 1.002] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 12.47us | 12.51us | 0.996 | [0.990, 1.002] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 272.37us | 273.06us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 2.08ms | 2.08ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 3.87us | 3.88us | 1.002 | [0.994, 1.011] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.59us | 5.66us | 0.984 | [0.971, 0.997] | SLOWER |
| micro/interp/dsg/equi/b0/d3/L2 | call | 21.49us | 21.57us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 133.50us | 133.55us | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 3.17us | 3.46us | 0.920 | [0.897, 0.944] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 3.07us | 3.39us | 0.910 | [0.898, 0.922] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 8.23us | 8.61us | 0.956 | [0.941, 0.972] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 8.12us | 8.60us | 0.946 | [0.941, 0.951] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 5.23us | 5.67us | 0.924 | [0.914, 0.933] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 5.11us | 5.59us | 0.914 | [0.901, 0.926] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 10.05us | 10.49us | 0.959 | [0.951, 0.967] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 9.90us | 10.34us | 0.958 | [0.948, 0.968] | SLOWER |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 39.99us | 40.36us | 0.990 | [0.985, 0.995] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 39.80us | 40.26us | 0.988 | [0.982, 0.994] | SLOWER |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 28.21us | 28.65us | 0.986 | [0.980, 0.991] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 28.02us | 28.41us | 0.983 | [0.975, 0.992] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 915.20us | 915.00us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 913.93us | 914.78us | 0.999 | [0.994, 1.004] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 4.38us | 4.74us | 0.923 | [0.919, 0.928] | SLOWER |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 4.31us | 4.67us | 0.923 | [0.915, 0.930] | SLOWER |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 10.57us | 10.22us | 1.049 | [1.008, 1.091] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 45.28us | 44.81us | 0.997 | [0.958, 1.039] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 133.94us | 134.57us | 0.998 | [0.990, 1.006] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 898.2ns | 890.9ns | 1.008 | [1.002, 1.015] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.26us | 6.25us | 1.003 | [0.990, 1.017] | ~ (noise) |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 21.41us | 21.10us | 1.027 | [0.984, 1.071] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.87ms | 34.87ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.80ms | 10.84ms | 0.996 | [0.992, 1.001] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.06ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.17ms | 5.17ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 257.53us | 257.53us | 0.999 | [0.994, 1.004] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 246.72ms | 246.82ms | 0.995 | [0.977, 1.014] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.35ms | 38.25ms | 1.005 | [0.995, 1.015] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.42ms | 52.51ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.47ms | 19.49ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 810.1ns | 803.1ns | 1.008 | [1.000, 1.017] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.51us | 37.41us | 1.002 | [0.993, 1.011] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 72.2ns | 71.4ns | 1.010 | [1.006, 1.013] | faster |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 266.0ns | 265.8ns | 1.001 | [0.993, 1.010] | ~ (noise) |
| micro/gen/complete_closure/d20/L6 | call | 7.22ms | 7.23ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 376.15us | 375.86us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.65ms | 3.66ms | 0.998 | [0.988, 1.007] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.64ms | 3.66ms | 0.994 | [0.988, 0.999] | SLOWER |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.19ms | 68.20ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 197.82us | 195.65us | 1.013 | [1.002, 1.024] | faster |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.40ms | 16.44ms | 1.004 | [0.981, 1.026] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.84ms | 9.80ms | 1.023 | [0.944, 1.109] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 873.30us | 867.21us | 1.007 | [1.000, 1.014] | faster |
| micro/gen/sg/cc/b1/d100/L0 | call | 12.90us | 14.36us | 0.893 | [0.875, 0.912] | SLOWER |
| micro/gen/sg/cc/b1/d100/L1 | call | 51.56us | 52.29us | 0.983 | [0.975, 0.991] | SLOWER |
| micro/gen/sg/cc/b1/d100/L2 | call | 1.50ms | 1.50ms | 0.994 | [0.972, 1.016] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2/shifted | call | 1.62ms | 1.65ms | 0.980 | [0.973, 0.987] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L2 | call | 1.50ms | 1.50ms | 1.004 | [0.945, 1.067] | ~ (noise) |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 1.75ms | 1.77ms | 0.987 | [0.976, 0.998] | SLOWER |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 382.42us | 386.04us | 0.991 | [0.983, 0.998] | SLOWER |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.44ms | 1.43ms | 1.006 | [0.999, 1.012] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.81ms | 2.81ms | 1.019 | [0.974, 1.067] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.60ms | 168.68ms | 0.994 | [0.985, 1.004] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.69ms | 9.64ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.67ms | 9.63ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.92ms | 3.97ms | 0.991 | [0.979, 1.003] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.50ms | 10.39ms | 1.008 | [0.976, 1.040] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 13.95ms | 12.39ms | 1.086 | [0.944, 1.250] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.11ms | 30.21ms | 0.995 | [0.975, 1.015] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 53.75ms | 51.56ms | 1.041 | [1.035, 1.047] | faster |
| micro/node_storage/lookup_hit/d20L6 | call | 996.9ns | 1.08us | 0.884 | [0.807, 0.970] | SLOWER |
| micro/node_storage/lookup_hit/d2L20 | call | 668.1ns | 708.9ns | 0.944 | [0.884, 1.008] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 261.17us | 280.79us | 0.978 | [0.839, 1.141] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 26.42us | 26.78us | 0.984 | [0.975, 0.993] | SLOWER |
| micro/node_storage/cold/cc/d2L20 | call | 68.36ms | 68.22ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.81ms | 2.80ms | 1.036 | [0.943, 1.140] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m1 | call | 6.31ms | 6.47ms | 0.957 | [0.906, 1.010] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m1 | call | 9.49ms | 9.45ms | 1.002 | [0.991, 1.013] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m1 | call | 33.77ms | 33.70ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m1 | call | 37.80ms | 37.78ms | 1.010 | [0.986, 1.034] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m1 | call | 250.23ms | 250.37ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m1 | call | 270.41ms | 270.71ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m2 | call | 12.67ms | 12.94ms | 0.984 | [0.969, 0.999] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m2 | call | 15.38ms | 15.52ms | 0.994 | [0.975, 1.014] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m2 | call | 67.44ms | 67.52ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m2 | call | 49.04ms | 48.83ms | 1.004 | [1.000, 1.008] | faster |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m2 | call | 500.89ms | 500.61ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m2 | call | 346.54ms | 347.07ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m4 | call | 25.25ms | 25.97ms | 0.972 | [0.968, 0.976] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m4 | call | 24.87ms | 24.67ms | 1.009 | [1.004, 1.015] | faster |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m4 | call | 134.98ms | 134.98ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m4 | call | 77.67ms | 77.72ms | 1.002 | [0.991, 1.012] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m4 | call | 1.002s | 1.001s | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m4 | call | 589.71ms | 591.77ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m8 | call | 50.56ms | 51.89ms | 0.975 | [0.967, 0.983] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m8 | call | 42.46ms | 42.64ms | 0.995 | [0.991, 0.998] | SLOWER |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m8 | call | 269.61ms | 269.95ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m8 | call | 121.30ms | 120.52ms | 1.010 | [1.001, 1.019] | faster |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m8 | call | 2.004s | 2.003s | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m8 | call | 938.90ms | 939.85ms | 0.998 | [0.988, 1.009] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m32 | call | 202.08ms | 207.31ms | 0.971 | [0.960, 0.982] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m32 | call | 159.60ms | 159.53ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m32 | call | 1.080s | 1.080s | 0.990 | [0.964, 1.018] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m32 | call | 403.69ms | 402.71ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m32 | call | 8.021s | 8.018s | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m32 | call | 3.269s | 3.271s | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 927.84us | 928.69us | 0.998 | [0.992, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.04ms | 1.03ms | 1.003 | [0.997, 1.010] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 908.01us | 906.62us | 1.089 | [0.862, 1.377] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 962.95us | 963.54us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 233.00us | 232.71us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 246.64us | 246.88us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.78ms | 40.83ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.15ms | 42.16ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.86ms | 1.86ms | 0.997 | [0.993, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.06ms | 2.07ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.82ms | 1.82ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.92ms | 1.92ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 464.68us | 465.04us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 492.89us | 491.94us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.44ms | 81.61ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.21ms | 81.16ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.71ms | 3.72ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.64ms | 3.64ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.63ms | 3.63ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.64ms | 3.64ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 929.99us | 930.94us | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 930.57us | 931.60us | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 162.62ms | 162.94ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 145.49ms | 145.51ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.43ms | 7.42ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.80ms | 6.81ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.28ms | 7.29ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.16ms | 7.17ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.87ms | 1.87ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.83ms | 1.83ms | 0.999 | [0.989, 1.009] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 323.21ms | 323.47ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 279.06ms | 279.71ms | 0.993 | [0.978, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 29.88ms | 29.88ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.27ms | 26.32ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.44ms | 29.48ms | 1.006 | [0.986, 1.025] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.21ms | 28.28ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.54ms | 7.54ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.23ms | 7.24ms | 0.994 | [0.976, 1.012] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.310s | 1.310s | 1.002 | [0.995, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.036s | 1.036s | 1.002 | [0.997, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 27.071s, B = 27.068s, saved = 2.88ms (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 1.4%, 1.6%, 0.5%, 0.2%, 0.1%
Round durations (s): 335, 334, 335, 335, 334 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1672s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

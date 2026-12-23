A/B `micro`: A=`WP-139b2-before` B=`WP-139b2-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.98ms | 6.00ms | 0.983 | [0.939, 1.030] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.06ms | 3.04ms | 1.009 | [0.995, 1.024] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 14.15ms | 14.14ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 6.00ms | 5.98ms | 1.006 | [0.989, 1.023] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 14.13ms | 14.15ms | 1.003 | [0.990, 1.017] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 108.17ms | 108.10ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.56ms | 44.46ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 16.49ms | 16.14ms | 1.009 | [0.939, 1.084] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 12.17ms | 12.23ms | 0.997 | [0.986, 1.009] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 4.72ms | 4.72ms | 1.003 | [0.970, 1.038] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 10.88ms | 10.88ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 121.06us | 122.03us | 0.994 | [0.988, 0.999] | SLOWER |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 118.43us | 118.23us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 963.1ns | 980.7ns | 0.981 | [0.973, 0.989] | SLOWER |
| micro/quadrule/cc_weights/n1025 | call | 28.01us | 27.88us | 1.003 | [0.995, 1.010] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.40ms | 1.40ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.25ms | 6.28ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.28ms | 69.01ms | 1.005 | [0.996, 1.014] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.97us | 3.97us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n33 | call | 4.63us | 4.62us | 0.990 | [0.948, 1.033] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 115.43us | 115.36us | 0.998 | [0.979, 1.018] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 208.40us | 208.65us | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.29ms | 7.30ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.77ms | 11.77ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 31.80ms | 31.70ms | 1.005 | [0.999, 1.012] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.46ms | 55.86ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 342.32ms | 336.50ms | 1.018 | [1.013, 1.022] | faster |
| micro/quadrule/fejer1_weights/n1048577 | call | 707.61ms | 707.56ms | 0.998 | [0.975, 1.023] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.35ms | 30.24ms | 1.004 | [0.995, 1.013] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.04us | 1.03us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.62us | 28.66us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.43ms | 1.43ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.35ms | 6.35ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 73.13ms | 71.81ms | 1.017 | [1.005, 1.028] | faster |
| micro/quadrule/inner_weights/equi/n1023 | call | 141.9ns | 141.9ns | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.76us | 24.66us | 1.004 | [0.997, 1.011] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 11.08ms | 10.99ms | 1.006 | [0.975, 1.038] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 189.45us | 191.38us | 0.999 | [0.980, 1.017] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 183.61us | 185.47us | 0.993 | [0.980, 1.006] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 44.54ms | 46.50ms | 0.936 | [0.873, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 430.25us | 434.07us | 0.967 | [0.924, 1.012] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 396.83us | 395.38us | 1.006 | [0.990, 1.022] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 534.45us | 536.87us | 0.997 | [0.973, 1.022] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 528.74us | 532.58us | 1.131 | [0.778, 1.644] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 913.81us | 913.10us | 1.038 | [0.933, 1.154] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 233.53us | 233.76us | 0.999 | [0.978, 1.021] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.33ms | 39.28ms | 1.003 | [0.990, 1.017] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 926.74us | 924.87us | 0.997 | [0.984, 1.010] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 31.95us | 31.83us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 12.34ms | 12.45ms | 0.992 | [0.988, 0.995] | SLOWER |
| micro/interp/sg/cc/b0/d5/L5 | call | 5.51ms | 5.56ms | 0.990 | [0.975, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 1.09ms | 1.10ms | 0.991 | [0.970, 1.013] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 1.29ms | 1.29ms | 1.002 | [0.985, 1.020] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 80.86us | 81.04us | 1.004 | [0.991, 1.016] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 1.63ms | 1.64ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 7.77us | 7.61us | 1.025 | [1.007, 1.043] | faster |
| micro/interp/sg/cc/b0/d2/L4 | call | 9.33us | 9.26us | 0.982 | [0.921, 1.048] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 16.17us | 16.20us | 0.987 | [0.958, 1.017] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 7.04us | 7.00us | 1.009 | [0.981, 1.038] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 6.34us | 6.41us | 0.981 | [0.960, 1.002] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L2 | call | 10.74us | 10.67us | 1.017 | [0.984, 1.052] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 7.02us | 6.99us | 1.025 | [0.954, 1.101] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 6.37us | 6.36us | 1.006 | [0.954, 1.060] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 10.58us | 10.75us | 0.992 | [0.978, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 7.00us | 7.00us | 0.984 | [0.948, 1.022] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 6.36us | 6.36us | 1.003 | [0.988, 1.018] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.50us | 10.62us | 0.987 | [0.972, 1.002] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 6.98us | 6.97us | 0.999 | [0.978, 1.019] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 43.75us | 44.20us | 1.009 | [0.921, 1.106] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 195.97us | 192.84us | 1.015 | [0.987, 1.045] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 8.99us | 9.00us | 1.004 | [0.980, 1.030] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 8.39us | 8.38us | 1.009 | [0.983, 1.035] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 12.22us | 12.32us | 0.994 | [0.967, 1.022] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 31.96us | 31.73us | 1.004 | [0.987, 1.022] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 10.89us | 11.12us | 0.984 | [0.962, 1.007] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 10.60us | 10.91us | 0.982 | [0.946, 1.019] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 20.56us | 21.30us | 0.970 | [0.921, 1.022] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 20.04us | 21.28us | 0.942 | [0.932, 0.952] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 35.05us | 32.61us | 1.045 | [0.956, 1.143] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 31.31us | 32.49us | 0.976 | [0.931, 1.022] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 42.40us | 38.40us | 1.109 | [1.072, 1.147] | faster |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 40.15us | 39.16us | 1.029 | [0.973, 1.088] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 86.92us | 79.28us | 1.087 | [1.040, 1.136] | faster |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 69.01us | 74.32us | 0.991 | [0.784, 1.252] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 63.34us | 64.77us | 0.999 | [0.943, 1.059] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 63.93us | 64.45us | 0.993 | [0.976, 1.009] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 941.84us | 932.25us | 1.007 | [0.990, 1.024] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 939.15us | 940.91us | 0.990 | [0.974, 1.007] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 941.86us | 952.82us | 0.993 | [0.965, 1.022] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 942.16us | 954.85us | 1.009 | [0.963, 1.058] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 9.04us | 9.89us | 0.922 | [0.901, 0.944] | SLOWER |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 9.38us | 9.82us | 0.960 | [0.946, 0.974] | SLOWER |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 10.65us | 10.29us | 1.078 | [0.953, 1.220] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 45.72us | 45.12us | 1.014 | [1.005, 1.023] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 135.58us | 136.34us | 0.993 | [0.988, 0.998] | SLOWER |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 905.0ns | 909.6ns | 0.995 | [0.987, 1.003] | ~ (noise) |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.31us | 6.27us | 1.006 | [1.003, 1.010] | faster |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 21.49us | 21.32us | 1.014 | [0.997, 1.032] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 3.37ms | 3.38ms | 0.998 | [0.982, 1.013] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 1.07ms | 1.07ms | 1.004 | [0.987, 1.021] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 302.02us | 308.62us | 0.970 | [0.936, 1.005] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 776.76us | 766.60us | 1.017 | [1.008, 1.027] | faster |
| micro/interp/dsg/equi/b0/d3/L5 | call | 38.13us | 38.41us | 0.993 | [0.966, 1.020] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 21.16ms | 21.17ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 3.45ms | 3.47ms | 0.992 | [0.981, 1.003] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 4.94ms | 4.93ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 2.45ms | 2.45ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 808.7ns | 808.7ns | 0.998 | [0.991, 1.006] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.81us | 37.68us | 1.004 | [0.995, 1.013] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 72.5ns | 72.0ns | 1.007 | [1.004, 1.011] | faster |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 266.5ns | 266.3ns | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/gen/complete_closure/d20/L6 | call | 2.40ms | 2.42ms | 0.995 | [0.979, 1.012] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 99.14us | 99.50us | 0.996 | [0.983, 1.010] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 911.57us | 914.21us | 1.004 | [0.968, 1.041] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 899.74us | 901.28us | 0.994 | [0.968, 1.021] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 45.97ms | 46.33ms | 1.023 | [0.890, 1.175] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 210.36us | 215.18us | 0.994 | [0.961, 1.028] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.76ms | 3.81ms | 0.977 | [0.950, 1.004] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 2.00ms | 1.99ms | 1.023 | [0.983, 1.065] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 147.21us | 149.92us | 0.985 | [0.961, 1.010] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L0 | call | 12.98us | 14.42us | 0.904 | [0.889, 0.918] | SLOWER |
| micro/gen/sg/cc/b1/d100/L1 | call | 51.80us | 52.72us | 0.990 | [0.957, 1.024] | ~ (noise) |
| micro/gen/sg/cc/b1/d100/L2 | call | 514.11us | 503.76us | 1.018 | [1.008, 1.029] | faster |
| micro/gen/sg/cc/b1/d100/L2/shifted | call | 691.93us | 729.89us | 0.942 | [0.928, 0.955] | SLOWER |
| micro/gen/dsg/cc/b1/d100/L2 | call | 511.16us | 510.40us | 1.012 | [1.002, 1.023] | faster |
| micro/gen/sg_concurrent/cc/b1/d100/L1 | call | 2.95ms | 4.14ms | 0.720 | [0.706, 0.734] | SLOWER |
| micro/gen/sg_concurrent/cc/b1/d5/L1 | call | 692.23us | 722.38us | 0.968 | [0.946, 0.990] | SLOWER |
| micro/gen/sg/equi/b1/d10/L7 | call | 831.04us | 843.78us | 0.986 | [0.974, 0.998] | SLOWER |
| micro/gen/sg/equi/b0/d2/L20 | call | 5.39ms | 5.71ms | 0.949 | [0.613, 1.468] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 63.29ms | 63.78ms | 0.969 | [0.856, 1.096] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 3.68ms | 3.67ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 3.69ms | 3.68ms | 1.028 | [0.971, 1.090] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 1.62ms | 1.02ms | 1.556 | [1.455, 1.664] | faster |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 4.79ms | 5.16ms | 0.953 | [0.918, 0.989] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 4.34ms | 4.28ms | 1.026 | [0.967, 1.089] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 32.34ms | 32.57ms | 0.994 | [0.990, 0.999] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 43.68ms | 42.20ms | 1.038 | [1.025, 1.050] | faster |
| micro/node_storage/lookup_hit/d20L6 | call | 969.0ns | 1.09us | 0.889 | [0.881, 0.896] | SLOWER |
| micro/node_storage/lookup_hit/d2L20 | call | 743.2ns | 770.4ns | 0.968 | [0.901, 1.039] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/d20L6 | call | 11.71ms | 12.61ms | 0.954 | [0.878, 1.036] | ~ (noise) |
| micro/node_storage/lookup_hit_concurrent/n1 | call | 1.61ms | 1.56ms | 1.010 | [0.930, 1.097] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 50.72ms | 50.63ms | 0.995 | [0.882, 1.122] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 3.89ms | 4.43ms | 0.857 | [0.487, 1.509] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m1 | call | 6.40ms | 6.53ms | 0.963 | [0.900, 1.031] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m1 | call | 9.66ms | 9.53ms | 1.028 | [0.976, 1.083] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m1 | call | 33.75ms | 33.82ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m1 | call | 37.81ms | 37.78ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m1 | call | 250.37ms | 250.34ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m1 | call | 270.38ms | 270.63ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m2 | call | 12.79ms | 13.10ms | 0.973 | [0.942, 1.005] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m2 | call | 15.53ms | 15.62ms | 0.977 | [0.922, 1.036] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m2 | call | 67.49ms | 67.53ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m2 | call | 49.20ms | 48.97ms | 1.004 | [1.001, 1.008] | faster |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m2 | call | 501.46ms | 501.19ms | 0.996 | [0.985, 1.008] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m2 | call | 348.25ms | 348.25ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m4 | call | 25.60ms | 26.10ms | 0.980 | [0.974, 0.986] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m4 | call | 25.09ms | 25.00ms | 1.007 | [0.996, 1.018] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m4 | call | 134.84ms | 135.08ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m4 | call | 78.04ms | 78.06ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m4 | call | 1.003s | 1.002s | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m4 | call | 591.80ms | 594.51ms | 0.996 | [0.992, 0.999] | SLOWER |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m8 | call | 51.20ms | 52.38ms | 0.981 | [0.972, 0.990] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m8 | call | 42.81ms | 43.02ms | 0.997 | [0.983, 1.011] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m8 | call | 269.74ms | 270.49ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m8 | call | 122.10ms | 121.75ms | 0.928 | [0.747, 1.152] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m8 | call | 2.006s | 2.006s | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m8 | call | 943.75ms | 942.46ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d2/L16/m32 | call | 203.43ms | 208.92ms | 0.972 | [0.958, 0.985] | SLOWER |
| micro/quad/process_tg_vec/equi/b0/d2/L16/m32 | call | 160.70ms | 160.45ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/process_tg_scalar_x_m/equi/b0/d10/L4/m32 | call | 1.081s | 1.081s | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/process_tg_vec/equi/b0/d10/L4/m32 | call | 406.20ms | 405.18ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs_scalar_x_m/equi/b1/d20/L4/m32 | call | 8.030s | 8.021s | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs_vec/equi/b1/d20/L4/m32 | call | 3.298s | 3.312s | 0.998 | [0.984, 1.012] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 936.19us | 936.74us | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.04ms | 1.04ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 913.03us | 911.12us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 968.52us | 965.87us | 1.005 | [0.994, 1.017] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 233.46us | 233.73us | 1.000 | [0.992, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 247.78us | 248.35us | 0.992 | [0.976, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.78ms | 41.02ms | 0.986 | [0.959, 1.013] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.48ms | 42.22ms | 0.979 | [0.904, 1.060] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.87ms | 1.87ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.08ms | 2.08ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.82ms | 1.83ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.93ms | 1.93ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 466.77us | 467.72us | 0.994 | [0.980, 1.008] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 493.61us | 495.37us | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.59ms | 81.79ms | 0.979 | [0.929, 1.032] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.49ms | 81.58ms | 0.998 | [0.986, 1.011] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.74ms | 3.74ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.65ms | 3.66ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.64ms | 3.64ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.65ms | 3.66ms | 1.103 | [0.833, 1.461] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 932.86us | 933.95us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 934.04us | 935.01us | 1.003 | [0.989, 1.016] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 163.30ms | 163.17ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 146.15ms | 146.17ms | 0.987 | [0.949, 1.027] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.49ms | 7.47ms | 1.005 | [0.982, 1.029] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.83ms | 6.83ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.33ms | 7.32ms | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.20ms | 7.20ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.88ms | 1.88ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.84ms | 1.84ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 323.76ms | 324.35ms | 1.000 | [0.993, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 280.20ms | 280.32ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 30.13ms | 30.06ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.48ms | 26.50ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.60ms | 29.58ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.35ms | 28.38ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.56ms | 7.57ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.27ms | 7.26ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.313s | 1.316s | 1.002 | [0.987, 1.017] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.041s | 1.042s | 0.998 | [0.995, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 25.824s, B = 25.837s, saved = -12916922.9ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.0%, 0.1%, 0.1%, 0.1%
Round durations (s): 328, 329, 329, 329, 328 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1643s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

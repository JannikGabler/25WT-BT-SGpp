A/B `micro`: A=`WP-117-before` B=`WP-117-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.84ms | 5.92ms | 0.981 | [0.964, 0.997] | SLOWER |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.98ms | 2.99ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.90ms | 14.12ms | 0.985 | [0.974, 0.997] | SLOWER |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.85ms | 5.91ms | 0.991 | [0.983, 1.000] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.90ms | 14.14ms | 0.971 | [0.939, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.98ms | 107.09ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.07ms | 44.38ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.34ms | 111.47ms | 1.011 | [0.989, 1.033] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.90ms | 99.92ms | 1.008 | [0.983, 1.033] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 43.92ms | 44.37ms | 0.991 | [0.986, 0.996] | SLOWER |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.66ms | 106.75ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 118.93us | 118.88us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 116.21us | 116.57us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/dsg/compensated_combination/equi/b1/d20/L6 | call | 451.78us | 451.57us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dsg/compensated_combination/equi/b1/d15/L7 | call | 334.63us | 334.83us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/dsg/operator/equi/b0/d3/L12 | call | 25.36ms | 25.29ms | 1.004 | [0.992, 1.016] | ~ (noise) |
| micro/dsg/operator/equi/b0/d5/L8 | call | 49.96ms | 49.62ms | 1.016 | [0.997, 1.034] | ~ (noise) |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.48ms | 20.46ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/sol/quad_tg/equi/b0/d5/L10 | call | 3.47ms | 3.45ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| micro/sol/quad_tg/equi/b0/d10/L4 | call | 15.94ms | 15.84ms | 1.008 | [1.000, 1.017] | ~ (noise) |
| micro/tg/iterate_mutable/equi/b0/d10/L4 | call | 7.10ms | 7.27ms | 0.996 | [0.929, 1.068] | ~ (noise) |
| micro/sourcefunc/eval_normalized_in_place/d10 | call | 35.84us | 35.81us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 991.9ns | 952.5ns | 1.025 | [0.999, 1.052] | ~ (noise) |
| micro/quadrule/cc_weights/n1025 | call | 27.36us | 27.38us | 1.006 | [0.989, 1.024] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.39ms | 1.39ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.20ms | 6.20ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.24ms | 68.71ms | 1.007 | [0.995, 1.019] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.98us | 3.89us | 1.023 | [1.010, 1.035] | faster |
| micro/quadrule/fejer1_weights/n33 | call | 4.62us | 4.58us | 1.007 | [1.003, 1.011] | faster |
| micro/quadrule/cheb1_weights/n1025 | call | 113.49us | 113.25us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 206.60us | 205.79us | 1.004 | [1.001, 1.008] | faster |
| micro/quadrule/cheb1_weights/n32769 | call | 7.28ms | 7.24ms | 1.008 | [1.002, 1.013] | faster |
| micro/quadrule/fejer1_weights/n32769 | call | 11.63ms | 11.57ms | 1.004 | [0.999, 1.010] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 31.49ms | 31.46ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.82ms | 55.87ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 336.89ms | 336.31ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1048577 | call | 706.55ms | 704.58ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.14ms | 30.01ms | 1.004 | [1.001, 1.008] | faster |
| micro/quadrule/inner_weights/cc/n31 | call | 1.05us | 1.01us | 1.027 | [0.992, 1.063] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.19us | 28.13us | 1.011 | [0.993, 1.029] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.42ms | 1.42ms | 1.000 | [0.990, 1.011] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.30ms | 6.31ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 71.38ms | 71.64ms | 0.990 | [0.970, 1.011] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n1023 | call | 141.4ns | 141.7ns | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.66us | 24.67us | 0.996 | [0.975, 1.019] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.65ms | 94.71ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.62ms | 1.62ms | 0.989 | [0.975, 1.004] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.61ms | 0.994 | [0.988, 1.001] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.73ms | 155.72ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.40ms | 3.41ms | 0.999 | [0.989, 1.010] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.31ms | 0.997 | [0.991, 1.003] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.77ms | 4.78ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.75ms | 4.77ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.51ms | 7.48ms | 1.009 | [0.988, 1.031] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 65.15ms | 65.31ms | 0.990 | [0.970, 1.012] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 123.68us | 123.81us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dsg/prepare/equi/b1/d20/L6 | call | 98.20ms | 97.74ms | 1.002 | [0.993, 1.010] | ~ (noise) |
| micro/dsg/sub_tries/equi/b1/d20/L6/s256 | call | 19.50ms | 19.46ms | 1.001 | [0.989, 1.014] | ~ (noise) |
| micro/dsg/sub_tries/equi/b0/d10/L7/s16 | call | 8.99ms | 8.17ms | 1.102 | [1.096, 1.107] | faster |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.60ms | 54.45ms | 1.005 | [0.999, 1.011] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 90.49ms | 90.58ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 284.01ms | 266.99ms | 1.068 | [1.056, 1.081] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 224.08ms | 241.96ms | 0.922 | [0.906, 0.937] | SLOWER |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 145.03ms | 125.61ms | 1.199 | [0.943, 1.524] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 87.66ms | 111.36ms | 0.854 | [0.747, 0.976] | SLOWER |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 89.33ms | 113.78ms | 0.838 | [0.756, 0.929] | SLOWER |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.85ms | 30.73ms | 1.008 | [1.001, 1.014] | faster |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 911.76us | 911.02us | 1.003 | [0.990, 1.016] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.53us | 243.22us | 1.000 | [0.979, 1.022] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.21ms | 39.23ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 923.98us | 922.01us | 1.003 | [0.998, 1.007] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.61us | 69.59us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.50ms | 126.84ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.08ms | 62.14ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.34ms | 12.32ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.90ms | 12.87ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 1.005 | [0.999, 1.012] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.38ms | 18.57ms | 0.991 | [0.983, 1.001] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.45us | 4.43us | 1.004 | [0.991, 1.016] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.67us | 26.56us | 1.005 | [0.999, 1.011] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 113.53us | 113.58us | 1.000 | [0.994, 1.006] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 35.05ms | 35.08ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.88ms | 10.83ms | 1.023 | [0.970, 1.079] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.14ms | 3.14ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.29ms | 5.30ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 416.81us | 416.39us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 824.0ns | 824.8ns | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.45us | 37.26us | 0.988 | [0.946, 1.032] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 31.8ns | 31.7ns | 1.001 | [0.992, 1.011] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.6ns | 196.3ns | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interplin/tg/equi/b1/d8/L5 | call | 36.39us | 36.37us | 1.001 | [0.996, 1.007] | ~ (noise) |
| micro/interplin/tg/equi/b1/d10/L5 | call | 177.79us | 177.98us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interplin/tg/equi/b1/d2/L16 | call | 200.9ns | 201.1ns | 0.997 | [0.983, 1.012] | ~ (noise) |
| micro/interplin/tg/equi/b1/d5/L8 | call | 2.98us | 2.98us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interplin/tg/equi/b1/d16/L2 | call | 23.47ms | 23.51ms | 0.994 | [0.967, 1.021] | ~ (noise) |
| micro/interplin/sg/equi/b1/d10/L5 | call | 605.23ms | 609.28ms | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/interplin/sg/equi/b1/d8/L5 | call | 47.99ms | 48.81ms | 0.987 | [0.976, 0.998] | SLOWER |
| micro/interplin/sg/equi/b1/d5/L8 | call | 3.76ms | 3.79ms | 0.990 | [0.978, 1.003] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.95us | 8.99us | 0.999 | [0.978, 1.020] | ~ (noise) |
| micro/interplin/sg/equi/b1/d1/L10 | call | 1.35us | 1.36us | 1.002 | [0.983, 1.020] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.96us | 4.97us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L6 | call | 35.41us | 35.50us | 0.998 | [0.987, 1.009] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L10 | call | 92.77us | 92.28us | 1.006 | [1.002, 1.009] | faster |
| micro/interplin/sg/equi/b1/d4/L6 | call | 250.38us | 250.37us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.31ms | 88.27ms | 0.994 | [0.977, 1.011] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 9.02ms | 9.00ms | 1.002 | [0.991, 1.012] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 706.72us | 705.89us | 1.000 | [0.994, 1.007] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.61us | 7.62us | 0.999 | [0.989, 1.009] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d10/L2 | call | 41.22ms | 41.20ms | 0.996 | [0.982, 1.011] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d5/L6 | call | 999.07us | 994.57us | 1.006 | [1.002, 1.009] | faster |
| micro/sol/interp_tg/cheb1/b0/d5/L4 | call | 478.96us | 477.81us | 0.991 | [0.967, 1.016] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d2/L12 | call | 1.05ms | 1.04ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d10/L5 | call | 192.19us | 191.27us | 1.020 | [0.975, 1.068] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d8/L5 | call | 36.05us | 36.09us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d2/L16 | call | 206.1ns | 206.0ns | 0.998 | [0.991, 1.006] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d5/L8 | call | 2.96us | 2.96us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d16/L2 | call | 22.83ms | 22.79ms | 1.020 | [0.968, 1.076] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d10/L2 | call | 38.97ms | 38.84ms | 1.004 | [1.000, 1.008] | faster |
| micro/sol/interp_tg_integrand/cc/b0/d5/L6 | call | 888.53us | 886.84us | 1.003 | [0.999, 1.006] | ~ (noise) |
| micro/sol/interp_tg_integrand/cheb1/b0/d5/L4 | call | 226.96us | 227.41us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d2/L12 | call | 854.65us | 854.97us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d10/L5 | call | 191.52us | 191.51us | 1.000 | [0.991, 1.009] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d8/L5 | call | 35.95us | 35.99us | 0.994 | [0.979, 1.008] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d2/L16 | call | 196.4ns | 196.4ns | 0.999 | [0.989, 1.008] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d5/L8 | call | 2.92us | 2.92us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d16/L2 | call | 22.78ms | 22.82ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/sol/barycentric_1d/generic_cached_weights/n9 | call | 11.0ns | 11.0ns | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/sol/barycentric_1d/generic_cached_weights/n65 | call | 83.7ns | 83.8ns | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.20ms | 45.00ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 1.01ms | 1.01ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.20ms | 11.96ms | 0.935 | [0.926, 0.944] | SLOWER |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.11ms | 11.96ms | 0.929 | [0.925, 0.932] | SLOWER |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.15ms | 68.24ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 102.18us | 266.45us | 0.383 | [0.377, 0.388] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.74ms | 19.61ms | 0.802 | [0.799, 0.805] | SLOWER |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.26ms | 11.48ms | 0.808 | [0.802, 0.814] | SLOWER |
| micro/gen/dsg/equi/b0/d3/L16 | call | 120.88us | 137.48us | 0.879 | [0.873, 0.886] | SLOWER |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.30ms | 2.48ms | 0.926 | [0.921, 0.931] | SLOWER |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.79ms | 2.79ms | 1.003 | [0.980, 1.027] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 166.56ms | 166.76ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 16.62ms | 16.23ms | 1.023 | [1.018, 1.028] | faster |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 16.91ms | 17.82ms | 0.946 | [0.940, 0.951] | SLOWER |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 11.18ms | 11.52ms | 0.971 | [0.962, 0.980] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 6.20ms | 11.33ms | 0.541 | [0.523, 0.560] | SLOWER |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 9.51ms | 13.44ms | 0.707 | [0.702, 0.711] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 6.21ms | 27.57ms | 0.225 | [0.223, 0.227] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 9.56ms | 48.13ms | 0.198 | [0.197, 0.198] | SLOWER |
| micro/node_storage/lookup_hit/d20L6 | call | 3.61us | 3.61us | 1.007 | [0.975, 1.041] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 2.29us | 2.02us | 1.134 | [1.107, 1.161] | faster |
| micro/node_storage/cold/cc/d2L20 | call | 68.24ms | 68.31ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.81ms | 2.80ms | 1.003 | [0.987, 1.020] | ~ (noise) |
| micro/mivec/downwards_closure/d10/S10/n300 | call | 319.55us | 318.75us | 1.003 | [0.991, 1.015] | ~ (noise) |
| micro/mivec/downwards_closure/d20/S6/n100 | call | 11.20us | 11.28us | 0.999 | [0.975, 1.023] | ~ (noise) |
| micro/mivec/downwards_closure/d5/S16/n1000 | call | 495.74us | 491.37us | 1.012 | [1.002, 1.021] | faster |
| micro/mivec/downwards_closure/d10/S12/n1000 | call | 1.53ms | 1.53ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/mivec/downwards_closure/d15/S10/n300 | call | 564.64us | 565.70us | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/mivec/downwards_closure/d20/S7/n300 | call | 99.54us | 99.72us | 1.005 | [0.996, 1.014] | ~ (noise) |
| micro/mivec/pareto_maxima/d10/S12/n1000 | call | 5.80ms | 6.00ms | 0.976 | [0.933, 1.020] | ~ (noise) |
| micro/mivec/pareto_maxima/d20/S7/n300 | call | 90.85us | 91.51us | 0.993 | [0.987, 0.999] | SLOWER |
| micro/mivec/ct_coeffs/d10/S12/n1000 | call | 15.05ms | 15.02ms | 1.008 | [0.999, 1.017] | ~ (noise) |
| micro/crosscall/quad_sg/build/cc/b0/d2/L20 | call | 256.49ms | 256.20ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d2/L20 | call | 2.188s | 2.190s | 1.001 | [0.994, 1.007] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/cc/b0/d2/L20 | call | 1.931s | 1.932s | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/crosscall/quad_sg/build/cc/b0/d5/L10 | call | 119.20us | 118.82us | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d5/L10 | call | 2.251s | 2.250s | 0.999 | [0.988, 1.011] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/cc/b0/d5/L10 | call | 2.251s | 2.249s | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/crosscall/quad_sg/build/equi/b1/d20/L4 | call | 6.05us | 6.06us | 0.996 | [0.992, 0.999] | SLOWER |
| micro/crosscall/quad_sg/call/equi/b1/d20/L4 | call | 106.69ms | 106.50ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/equi/b1/d20/L4 | call | 106.93ms | 106.63ms | 1.006 | [0.994, 1.018] | ~ (noise) |
| micro/crosscall/quad_dsg/build/cc/b0/d5/L10 | call | 1.26ms | 1.27ms | 0.992 | [0.984, 1.000] | ~ (noise) |
| micro/crosscall/quad_dsg/call/cc/b0/d5/L10 | call | 301.79ms | 301.77ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/crosscall/quad_dsg/call_flipped/cc/b0/d5/L10 | call | 302.99ms | 303.51ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| micro/crosscall/quad_dsg/build/equi/b1/d15/L5 | call | 5.25ms | 5.32ms | 0.987 | [0.979, 0.996] | SLOWER |
| micro/crosscall/quad_dsg/call/equi/b1/d15/L5 | call | 185.25ms | 185.08ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/quad_dsg/call_flipped/equi/b1/d15/L5 | call | 190.63ms | 190.33ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| micro/crosscall/quad_dsg/build/equi/b0/d3/L14 | call | 3.96ms | 3.97ms | 0.997 | [0.988, 1.006] | ~ (noise) |
| micro/crosscall/quad_dsg/call/equi/b0/d3/L14 | call | 120.11ms | 120.25ms | 1.017 | [0.965, 1.073] | ~ (noise) |
| micro/crosscall/quad_dsg/call_flipped/equi/b0/d3/L14 | call | 124.29ms | 124.28ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d7/L4 | call | 52.74us | 48.55us | 1.085 | [1.070, 1.099] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 104.73ms | 104.69ms | 1.003 | [0.996, 1.009] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d7/L4 | call | 104.90ms | 104.79ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d2/L12 | call | 829.84us | 1.04ms | 0.795 | [0.789, 0.801] | SLOWER |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.30ms | 5.31ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d2/L12 | call | 6.18ms | 6.15ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| micro/crosscall/interp_dsg/build/equi/b0/d3/L5 | call | 12.17us | 11.61us | 1.051 | [1.021, 1.081] | faster |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 417.33us | 416.13us | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/equi/b0/d3/L5 | call | 430.74us | 429.26us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d10/L2 | call | 22.33us | 21.75us | 1.027 | [1.005, 1.050] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 544.70ms | 544.97ms | 0.996 | [0.987, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d10/L2 | call | 544.69ms | 544.69ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d2/L16 | call | 5.08ms | 5.09ms | 0.997 | [0.992, 1.001] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d2/L16 | call | 7.33us | 7.28us | 1.003 | [0.993, 1.012] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d2/L16 | call | 5.10ms | 5.09ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d10/L5 | call | 2.36ms | 2.37ms | 0.993 | [0.985, 1.002] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d10/L5 | call | 84.22ms | 84.11ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d10/L5 | call | 86.04ms | 86.08ms | 0.973 | [0.903, 1.048] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d5/L8 | call | 375.35us | 376.50us | 0.995 | [0.982, 1.009] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d5/L8 | call | 692.24us | 691.22us | 1.002 | [0.992, 1.012] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d5/L8 | call | 1.22ms | 1.22ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| micro/textbook/quad/textbook/cc/b0/d3/L6 | call | 4.60ms | 4.62ms | 0.996 | [0.989, 1.004] | ~ (noise) |
| micro/textbook/quad/optimized/cc/b0/d3/L6 | call | 2.08ms | 2.08ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/textbook/quad/textbook/equi/b1/d5/L5 | call | 12.17ms | 12.13ms | 1.008 | [0.992, 1.025] | ~ (noise) |
| micro/textbook/quad/optimized/equi/b1/d5/L5 | call | 6.32ms | 6.33ms | 1.001 | [0.989, 1.014] | ~ (noise) |
| micro/textbook/interp/textbook/cc/b0/d3/L5 | call | 1.89ms | 1.91ms | 0.960 | [0.872, 1.057] | ~ (noise) |
| micro/textbook/interp/optimized/cc/b0/d3/L5 | call | 824.86us | 822.69us | 1.003 | [1.000, 1.007] | ~ (noise) |
| micro/textbook/interp/textbook/cc/b0/d5/L4 | call | 34.38ms | 34.74ms | 0.990 | [0.977, 1.003] | ~ (noise) |
| micro/textbook/interp/optimized/cc/b0/d5/L4 | call | 18.25ms | 18.41ms | 0.998 | [0.982, 1.015] | ~ (noise) |
| micro/textbook/interplin/textbook/equi/b1/d5/L5 | call | 1.21ms | 1.21ms | 0.984 | [0.941, 1.029] | ~ (noise) |
| micro/textbook/interplin/optimized/equi/b1/d5/L5 | call | 728.18us | 728.04us | 0.996 | [0.981, 1.011] | ~ (noise) |
| micro/textbook/interplin/textbook/equi/b1/d8/L4 | call | 29.33ms | 29.60ms | 0.986 | [0.974, 0.998] | SLOWER |
| micro/textbook/interplin/optimized/equi/b1/d8/L4 | call | 18.34ms | 18.33ms | 1.002 | [0.988, 1.018] | ~ (noise) |
| micro/parallel/exception_capture/captured/n1024 | call | 16.77us | 16.78us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/parallel/exception_capture/plain/n1024 | call | 16.77us | 16.78us | 0.999 | [0.995, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 17.188s, B = 17.300s, saved = -111207295.7ns (0.994x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 212, 212, 212, 212, 212 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1060s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

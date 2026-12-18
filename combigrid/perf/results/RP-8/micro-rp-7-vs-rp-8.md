A/B `micro`: A=`rp-7` B=`rp-8`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.84ms | 5.84ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.01ms | 2.99ms | 1.007 | [1.002, 1.011] | faster |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.90ms | 13.93ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.86ms | 5.86ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.91ms | 13.90ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.71ms | 106.70ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.02ms | 44.04ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.28ms | 111.31ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.86ms | 99.75ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 43.92ms | 43.99ms | 0.995 | [0.985, 1.004] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.72ms | 106.71ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 119.47us | 119.40us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 116.94us | 116.78us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dsg/compensated_combination/equi/b1/d20/L6 | call | 451.54us | 451.98us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/dsg/compensated_combination/equi/b1/d15/L7 | call | 334.93us | 334.65us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dsg/operator/equi/b0/d3/L12 | call | 25.56ms | 24.21ms | 1.061 | [1.050, 1.072] | faster |
| micro/dsg/operator/equi/b0/d5/L8 | call | 50.59ms | 47.39ms | 1.061 | [1.036, 1.086] | faster |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.51ms | 20.13ms | 1.020 | [1.013, 1.027] | faster |
| micro/sol/quad_tg/equi/b0/d5/L10 | call | 3.46ms | 3.52ms | 0.981 | [0.973, 0.989] | SLOWER |
| micro/sol/quad_tg/equi/b0/d10/L4 | call | 15.78ms | 15.72ms | 1.005 | [0.997, 1.014] | ~ (noise) |
| micro/tg/iterate_mutable/equi/b0/d10/L4 | call | 7.27ms | 7.44ms | 0.983 | [0.963, 1.003] | ~ (noise) |
| micro/sourcefunc/eval_normalized_in_place/d10 | call | 35.62us | 35.68us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 988.3ns | 957.4ns | 1.032 | [1.025, 1.038] | faster |
| micro/quadrule/cc_weights/n1025 | call | 28.07us | 27.85us | 1.005 | [0.993, 1.018] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.40ms | 1.40ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.20ms | 6.21ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.41ms | 69.65ms | 0.996 | [0.992, 0.999] | SLOWER |
| micro/quadrule/cheb1_weights/n33 | call | 3.89us | 3.91us | 0.996 | [0.992, 0.999] | SLOWER |
| micro/quadrule/fejer1_weights/n33 | call | 4.62us | 4.59us | 1.005 | [0.995, 1.015] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 114.19us | 114.23us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 207.03us | 206.71us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.24ms | 7.24ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.67ms | 11.62ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 31.64ms | 31.65ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.49ms | 55.16ms | 1.006 | [0.998, 1.014] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 340.43ms | 336.88ms | 1.010 | [1.003, 1.018] | faster |
| micro/quadrule/fejer1_weights/n1048577 | call | 706.81ms | 710.38ms | 0.984 | [0.944, 1.025] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.19ms | 30.27ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.05us | 1.01us | 1.042 | [1.014, 1.070] | faster |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.55us | 28.54us | 0.994 | [0.977, 1.011] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.42ms | 1.42ms | 1.004 | [0.995, 1.012] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.34ms | 6.32ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 73.00ms | 71.78ms | 1.014 | [1.004, 1.025] | faster |
| micro/quadrule/inner_weights/equi/n1023 | call | 140.6ns | 141.8ns | 0.991 | [0.988, 0.995] | SLOWER |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.70us | 24.90us | 0.996 | [0.985, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.75ms | 94.64ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.62ms | 1.62ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.60ms | 0.994 | [0.970, 1.019] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.52ms | 155.61ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.40ms | 3.41ms | 0.997 | [0.983, 1.011] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.32ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.75ms | 4.75ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.70ms | 4.74ms | 0.993 | [0.989, 0.998] | SLOWER |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.45ms | 7.05ms | 1.054 | [1.038, 1.071] | faster |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 64.97ms | 62.65ms | 1.035 | [1.015, 1.055] | faster |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 126.69us | 120.77us | 1.051 | [1.047, 1.055] | faster |
| micro/dsg/prepare/equi/b1/d20/L6 | call | 94.73ms | 32.01ms | 2.960 | [2.934, 2.987] | faster |
| micro/dsg/sub_tries/equi/b1/d20/L6/s256 | call | 19.48ms | 19.76ms | 0.984 | [0.962, 1.006] | ~ (noise) |
| micro/dsg/sub_tries/equi/b0/d10/L7/s16 | call | 8.36ms | 8.26ms | 1.010 | [0.987, 1.034] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.53ms | 53.65ms | 1.018 | [1.009, 1.026] | faster |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 90.70ms | 88.80ms | 1.023 | [1.019, 1.026] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 268.12ms | 258.63ms | 1.032 | [1.019, 1.044] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 241.33ms | 230.61ms | 1.041 | [1.025, 1.058] | faster |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.01ms | 104.75ms | 1.216 | [1.197, 1.236] | faster |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 124.43ms | 90.72ms | 1.355 | [1.283, 1.431] | faster |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 123.85ms | 90.92ms | 1.402 | [1.284, 1.532] | faster |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 31.09ms | 30.02ms | 1.037 | [1.018, 1.057] | faster |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 909.88us | 909.77us | 1.003 | [0.990, 1.016] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 242.83us | 243.08us | 0.999 | [0.978, 1.020] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.21ms | 39.24ms | 0.998 | [0.990, 1.005] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 923.22us | 920.15us | 1.042 | [0.937, 1.159] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.42us | 69.63us | 0.996 | [0.987, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.54ms | 126.67ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.25ms | 62.12ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.32ms | 12.30ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.89ms | 12.86ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 0.993 | [0.983, 1.002] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.56ms | 18.54ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.48us | 4.38us | 1.024 | [1.015, 1.033] | faster |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.65us | 26.29us | 1.013 | [1.009, 1.017] | faster |
| micro/interp/sg/cc/b0/d3/L3 | call | 113.42us | 112.57us | 1.008 | [1.004, 1.012] | faster |
| micro/interp/dsg/cc/b0/d8/L2 | call | 35.09ms | 34.90ms | 1.006 | [1.002, 1.009] | faster |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.91ms | 10.82ms | 1.013 | [1.000, 1.026] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.15ms | 3.06ms | 1.027 | [1.024, 1.031] | faster |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.29ms | 5.15ms | 1.026 | [1.022, 1.030] | faster |
| micro/interp/dsg/equi/b0/d3/L5 | call | 417.98us | 411.34us | 1.022 | [1.004, 1.040] | faster |
| micro/interp/barycentric_1d/generic/n9 | call | 827.5ns | 829.0ns | 1.000 | [0.988, 1.012] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.38us | 37.62us | 0.994 | [0.985, 1.003] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 31.7ns | 32.3ns | 0.983 | [0.969, 0.997] | SLOWER |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 197.1ns | 196.5ns | 1.003 | [0.999, 1.006] | ~ (noise) |
| micro/interplin/tg/equi/b1/d8/L5 | call | 36.40us | 36.33us | 1.002 | [0.996, 1.007] | ~ (noise) |
| micro/interplin/tg/equi/b1/d10/L5 | call | 178.61us | 177.95us | 1.004 | [0.998, 1.011] | ~ (noise) |
| micro/interplin/tg/equi/b1/d2/L16 | call | 202.5ns | 200.9ns | 1.009 | [0.999, 1.019] | ~ (noise) |
| micro/interplin/tg/equi/b1/d5/L8 | call | 3.00us | 2.98us | 1.004 | [0.996, 1.012] | ~ (noise) |
| micro/interplin/tg/equi/b1/d16/L2 | call | 23.55ms | 23.53ms | 0.987 | [0.944, 1.031] | ~ (noise) |
| micro/interplin/sg/equi/b1/d10/L5 | call | 609.18ms | 609.82ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interplin/sg/equi/b1/d8/L5 | call | 48.82ms | 48.90ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interplin/sg/equi/b1/d5/L8 | call | 3.81ms | 3.79ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.99us | 9.01us | 1.005 | [0.984, 1.027] | ~ (noise) |
| micro/interplin/sg/equi/b1/d1/L10 | call | 1.36us | 1.37us | 0.995 | [0.986, 1.004] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.93us | 4.93us | 1.007 | [0.990, 1.025] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L6 | call | 35.73us | 35.38us | 1.009 | [1.005, 1.013] | faster |
| micro/interplin/sg/equi/b1/d3/L10 | call | 92.89us | 92.41us | 1.000 | [0.987, 1.014] | ~ (noise) |
| micro/interplin/sg/equi/b1/d4/L6 | call | 254.54us | 249.89us | 1.001 | [0.955, 1.050] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.22ms | 88.23ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 9.01ms | 9.09ms | 0.996 | [0.986, 1.005] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 704.26us | 706.03us | 0.998 | [0.988, 1.007] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.58us | 7.58us | 0.992 | [0.965, 1.019] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d10/L2 | call | 41.23ms | 41.11ms | 1.004 | [0.994, 1.013] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d5/L6 | call | 993.70us | 1.00ms | 0.993 | [0.988, 0.999] | SLOWER |
| micro/sol/interp_tg/cheb1/b0/d5/L4 | call | 476.91us | 478.20us | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d2/L12 | call | 1.05ms | 1.06ms | 0.992 | [0.985, 0.999] | SLOWER |
| micro/sol/interplin_tg/equi/b1/d10/L5 | call | 192.44us | 191.60us | 1.004 | [0.991, 1.017] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d8/L5 | call | 36.02us | 36.05us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d2/L16 | call | 204.7ns | 205.1ns | 0.998 | [0.994, 1.001] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d5/L8 | call | 2.95us | 2.95us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d16/L2 | call | 23.49ms | 22.88ms | 1.048 | [0.963, 1.139] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d10/L2 | call | 38.86ms | 38.96ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d5/L6 | call | 887.23us | 887.02us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/sol/interp_tg_integrand/cheb1/b0/d5/L4 | call | 227.23us | 226.96us | 1.015 | [0.976, 1.055] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d2/L12 | call | 853.45us | 856.31us | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d10/L5 | call | 190.93us | 191.51us | 0.999 | [0.989, 1.009] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d8/L5 | call | 35.89us | 35.93us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d2/L16 | call | 195.1ns | 194.8ns | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d5/L8 | call | 2.91us | 2.91us | 1.004 | [0.990, 1.019] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d16/L2 | call | 23.04ms | 22.86ms | 1.007 | [0.991, 1.024] | ~ (noise) |
| micro/sol/barycentric_1d/generic_cached_weights/n9 | call | 11.0ns | 11.1ns | 0.995 | [0.991, 0.999] | SLOWER |
| micro/sol/barycentric_1d/generic_cached_weights/n65 | call | 83.5ns | 84.5ns | 0.989 | [0.985, 0.992] | SLOWER |
| micro/gen/complete_closure/d20/L6 | call | 7.21ms | 7.20ms | 0.999 | [0.992, 1.005] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 376.70us | 375.51us | 1.016 | [0.978, 1.056] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.66ms | 3.68ms | 1.035 | [0.927, 1.155] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.67ms | 3.68ms | 1.010 | [0.964, 1.059] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.18ms | 68.18ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 196.50us | 198.19us | 0.984 | [0.973, 0.996] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.46ms | 16.51ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.74ms | 9.75ms | 1.002 | [0.991, 1.012] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 149.48us | 871.46us | 0.172 | [0.170, 0.174] | SLOWER |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.44ms | 1.45ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.81ms | 2.81ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.72ms | 168.19ms | 0.997 | [0.986, 1.007] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.66ms | 9.62ms | 1.004 | [0.993, 1.015] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.67ms | 9.63ms | 1.004 | [0.996, 1.013] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.95ms | 3.94ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.47ms | 10.41ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.37ms | 14.99ms | 0.827 | [0.820, 0.834] | SLOWER |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.26ms | 30.25ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 53.63ms | 52.07ms | 1.034 | [1.031, 1.038] | faster |
| micro/node_storage/lookup_hit/d20L6 | call | 3.66us | 3.64us | 1.008 | [0.999, 1.018] | ~ (noise) |
| micro/node_storage/lookup_hit/d2L20 | call | 2.03us | 2.06us | 0.989 | [0.957, 1.022] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 68.30ms | 68.27ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.78ms | 2.80ms | 0.996 | [0.992, 1.001] | ~ (noise) |
| micro/mivec/closing_ctor/d10/S10/n300 | call | 1.07ms | 1.07ms | 0.994 | [0.989, 1.000] | SLOWER |
| micro/mivec/closing_ctor/d20/S6/n100 | call | 32.16us | 33.78us | 0.957 | [0.947, 0.967] | SLOWER |
| micro/mivec/closing_ctor/d5/S16/n1000 | call | 1.46ms | 1.45ms | 1.006 | [0.998, 1.015] | ~ (noise) |
| micro/mivec/closing_ctor/d10/S12/n1000 | call | 5.44ms | 5.42ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/mivec/closing_ctor/d15/S10/n300 | call | 1.41ms | 1.43ms | 0.994 | [0.987, 1.001] | ~ (noise) |
| micro/mivec/closing_ctor/d20/S7/n300 | call | 215.34us | 219.68us | 0.985 | [0.976, 0.994] | SLOWER |
| micro/crosscall/quad_sg/build/cc/b0/d2/L20 | call | 255.74ms | 257.41ms | 0.991 | [0.984, 0.999] | SLOWER |
| micro/crosscall/quad_sg/call/cc/b0/d2/L20 | call | 2.189s | 2.187s | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/cc/b0/d2/L20 | call | 1.930s | 1.929s | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/quad_sg/build/cc/b0/d5/L10 | call | 120.00us | 119.62us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d5/L10 | call | 2.250s | 2.251s | 0.995 | [0.980, 1.011] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/cc/b0/d5/L10 | call | 2.254s | 2.246s | 1.021 | [0.974, 1.071] | ~ (noise) |
| micro/crosscall/quad_sg/build/equi/b1/d20/L4 | call | 6.06us | 6.01us | 1.007 | [0.988, 1.027] | ~ (noise) |
| micro/crosscall/quad_sg/call/equi/b1/d20/L4 | call | 106.96ms | 106.55ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/equi/b1/d20/L4 | call | 106.64ms | 106.37ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/crosscall/quad_dsg/build/cc/b0/d5/L10 | call | 1.26ms | 1.13ms | 1.115 | [1.108, 1.122] | faster |
| micro/crosscall/quad_dsg/call/cc/b0/d5/L10 | call | 307.08ms | 287.71ms | 1.068 | [1.061, 1.074] | faster |
| micro/crosscall/quad_dsg/call_flipped/cc/b0/d5/L10 | call | 309.04ms | 288.58ms | 1.072 | [1.064, 1.081] | faster |
| micro/crosscall/quad_dsg/build/equi/b1/d15/L5 | call | 5.11ms | 2.25ms | 2.272 | [2.260, 2.284] | faster |
| micro/crosscall/quad_dsg/call/equi/b1/d15/L5 | call | 185.93ms | 181.46ms | 1.024 | [1.020, 1.028] | faster |
| micro/crosscall/quad_dsg/call_flipped/equi/b1/d15/L5 | call | 190.99ms | 183.61ms | 1.039 | [1.035, 1.043] | faster |
| micro/crosscall/quad_dsg/build/equi/b0/d3/L14 | call | 4.00ms | 4.13ms | 0.967 | [0.964, 0.971] | SLOWER |
| micro/crosscall/quad_dsg/call/equi/b0/d3/L14 | call | 121.43ms | 114.87ms | 1.060 | [0.991, 1.134] | ~ (noise) |
| micro/crosscall/quad_dsg/call_flipped/equi/b0/d3/L14 | call | 125.30ms | 118.57ms | 1.059 | [1.047, 1.070] | faster |
| micro/crosscall/interp_dsg/build/cc/b0/d7/L4 | call | 47.29us | 28.92us | 1.627 | [1.586, 1.670] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 105.00ms | 104.29ms | 1.010 | [1.004, 1.016] | faster |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d7/L4 | call | 105.19ms | 104.23ms | 1.017 | [0.997, 1.039] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d2/L12 | call | 1.03ms | 917.44us | 1.120 | [1.113, 1.126] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.30ms | 5.16ms | 1.026 | [1.022, 1.030] | faster |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d2/L12 | call | 6.14ms | 6.09ms | 1.011 | [1.005, 1.016] | faster |
| micro/crosscall/interp_dsg/build/equi/b0/d3/L5 | call | 11.03us | 9.33us | 1.199 | [1.145, 1.255] | faster |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 417.94us | 412.34us | 1.008 | [0.989, 1.028] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/equi/b0/d3/L5 | call | 430.37us | 422.35us | 1.021 | [1.014, 1.028] | faster |
| micro/crosscall/interp_dsg/build/cc/b0/d10/L2 | call | 20.58us | 12.82us | 1.604 | [1.582, 1.626] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 546.20ms | 543.45ms | 1.051 | [0.926, 1.192] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d10/L2 | call | 545.12ms | 543.65ms | 1.008 | [0.991, 1.026] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d2/L16 | call | 5.11ms | 5.17ms | 0.989 | [0.985, 0.992] | SLOWER |
| micro/crosscall/interplin_dsg/call/equi/b1/d2/L16 | call | 7.32us | 7.32us | 1.021 | [0.970, 1.074] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d2/L16 | call | 5.09ms | 5.16ms | 0.989 | [0.977, 1.000] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d10/L5 | call | 1.68ms | 1.68ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d10/L5 | call | 84.10ms | 84.25ms | 0.998 | [0.989, 1.007] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d10/L5 | call | 85.34ms | 85.51ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d5/L8 | call | 204.68us | 205.10us | 0.983 | [0.945, 1.021] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d5/L8 | call | 691.60us | 696.34us | 0.984 | [0.956, 1.014] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d5/L8 | call | 977.25us | 976.04us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/textbook/quad/textbook/cc/b0/d3/L6 | call | 4.63ms | 4.65ms | 0.991 | [0.974, 1.009] | ~ (noise) |
| micro/textbook/quad/optimized/cc/b0/d3/L6 | call | 2.08ms | 2.08ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/textbook/quad/textbook/equi/b1/d5/L5 | call | 12.13ms | 12.11ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/textbook/quad/optimized/equi/b1/d5/L5 | call | 6.41ms | 6.41ms | 1.000 | [0.989, 1.012] | ~ (noise) |
| micro/textbook/interp/textbook/cc/b0/d3/L5 | call | 1.91ms | 1.91ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/textbook/interp/optimized/cc/b0/d3/L5 | call | 822.08us | 820.93us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/textbook/interp/textbook/cc/b0/d5/L4 | call | 34.63ms | 34.60ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/textbook/interp/optimized/cc/b0/d5/L4 | call | 18.45ms | 18.36ms | 1.007 | [0.989, 1.024] | ~ (noise) |
| micro/textbook/interplin/textbook/equi/b1/d5/L5 | call | 1.22ms | 1.22ms | 0.998 | [0.990, 1.007] | ~ (noise) |
| micro/textbook/interplin/optimized/equi/b1/d5/L5 | call | 737.76us | 732.92us | 1.006 | [1.001, 1.011] | faster |
| micro/textbook/interplin/textbook/equi/b1/d8/L4 | call | 29.86ms | 29.99ms | 1.000 | [0.990, 1.009] | ~ (noise) |
| micro/textbook/interplin/optimized/equi/b1/d8/L4 | call | 18.42ms | 18.46ms | 0.995 | [0.984, 1.007] | ~ (noise) |
| micro/parallel/exception_capture/captured/n1024 | call | 16.77us | 17.34us | 0.968 | [0.961, 0.974] | SLOWER |
| micro/parallel/exception_capture/plain/n1024 | call | 16.76us | 17.28us | 0.970 | [0.966, 0.973] | SLOWER |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.99ms | 7.89ms | 1.002 | [0.977, 1.028] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.04ms | 14.93ms | 1.001 | [0.992, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.26ms | 7.28ms | 0.993 | [0.957, 1.031] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 767.80us | 752.70us | 1.016 | [0.998, 1.034] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d10/n4892 | call | 531.89us | 531.14us | 1.000 | [0.980, 1.020] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d10/n4892 | call | 137.34us | 137.51us | 0.998 | [0.986, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 18.26us | 18.48us | 0.984 | [0.970, 0.999] | SLOWER |
| micro/dim_adapt_ref/assign_grown/cc/b1/d10/n4892 | call | 457.59us | 475.36us | 0.963 | [0.958, 0.968] | SLOWER |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.36ms | 2.38ms | 0.989 | [0.984, 0.993] | SLOWER |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d10/n4892 | call | 2.07ms | 2.09ms | 0.993 | [0.985, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.34ms | 2.36ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 36.38ms | 33.93ms | 1.074 | [1.070, 1.078] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 66.46ms | 66.01ms | 1.003 | [0.994, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 33.01ms | 32.84ms | 1.006 | [0.992, 1.019] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.90ms | 4.83ms | 1.013 | [1.009, 1.018] | faster |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 5.88ms | 5.95ms | 0.986 | [0.976, 0.997] | SLOWER |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.84ms | 1.91ms | 0.960 | [0.944, 0.977] | SLOWER |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 186.09us | 191.72us | 0.968 | [0.960, 0.976] | SLOWER |
| micro/dim_adapt_ref/assign_grown/cc/b1/d50/n17794 | call | 5.88ms | 5.97ms | 0.984 | [0.973, 0.996] | SLOWER |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.70ms | 19.47ms | 1.015 | [1.009, 1.020] | faster |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d50/n17794 | call | 25.75ms | 25.51ms | 1.010 | [1.004, 1.016] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.14ms | 30.14ms | 0.996 | [0.967, 1.025] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.69ms | 67.19ms | 1.170 | [1.156, 1.185] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.32ms | 119.27ms | 1.018 | [1.014, 1.021] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 54.58ms | 64.10ms | 0.856 | [0.846, 0.866] | SLOWER |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.97ms | 7.73ms | 1.030 | [1.024, 1.037] | faster |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 14.88ms | 14.96ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.28ms | 5.37ms | 0.978 | [0.960, 0.996] | SLOWER |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 670.95us | 660.92us | 1.016 | [0.994, 1.038] | ~ (noise) |
| micro/dim_adapt_ref/assign_grown/cc/b1/d100/n22033 | call | 8.17ms | 8.15ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 39.75ms | 38.83ms | 1.024 | [1.017, 1.031] | faster |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d100/n22033 | call | 68.37ms | 67.85ms | 1.007 | [1.003, 1.011] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 78.95ms | 78.96ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | (not in A) | 12.99us | - | - | new case |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | (not in A) | 55.16us | - | - | new case |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | (not in A) | 135.22us | - | - | new case |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | (not in A) | 1.13us | - | - | new case |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | (not in A) | 294.09us | - | - | new case |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | (not in A) | 306.43us | - | - | new case |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d10/n4892 | call | (not in A) | 8.09ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d10/n4892 | call | (not in A) | 15.48ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d10/n4892 | call | (not in A) | 794.31us | - | - | new case |
| micro/dsg/index_build/refined/cc/b1/d10/n4892 | call | (not in A) | 461.35us | - | - | new case |
| micro/dsg/coeff_trie/refined/cc/b1/d10/n4892 | call | (not in A) | 336.63us | - | - | new case |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | (not in A) | 38.13ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | (not in A) | 66.52ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d50/n17794 | call | (not in A) | 4.86ms | - | - | new case |
| micro/dsg/index_build/refined/cc/b1/d50/n17794 | call | (not in A) | 5.55ms | - | - | new case |
| micro/dsg/coeff_trie/refined/cc/b1/d50/n17794 | call | (not in A) | 5.34ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | (not in A) | 56.87ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | (not in A) | 131.76ms | - | - | new case |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d100/n22033 | call | (not in A) | 7.80ms | - | - | new case |
| micro/dsg/index_build/refined/cc/b1/d100/n22033 | call | (not in A) | 18.31ms | - | - | new case |
| micro/dsg/coeff_trie/refined/cc/b1/d100/n22033 | call | (not in A) | 18.08ms | - | - | new case |

Sum of medians (call, common cases): A = 18.005s, B = 17.731s, saved = 274.76ms (1.015x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 235, 236, 236, 236, 235 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1178s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

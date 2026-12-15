A/B `micro`: A=`rp-6` B=`rp-7`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.91ms | 5.85ms | 1.007 | [1.001, 1.013] | faster |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.97ms | 2.99ms | 1.011 | [0.974, 1.050] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 14.01ms | 13.92ms | 1.013 | [0.993, 1.034] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.91ms | 5.85ms | 1.073 | [0.906, 1.271] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 14.03ms | 13.85ms | 1.016 | [1.004, 1.027] | faster |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.95ms | 106.67ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.09ms | 44.00ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.98ms | 110.99ms | 1.008 | [1.004, 1.011] | faster |
| micro/quad/operator/equi/b0/d2/L16 | call | 100.42ms | 99.67ms | 1.008 | [1.004, 1.011] | faster |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.05ms | 44.01ms | 0.995 | [0.978, 1.012] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.53ms | 106.82ms | 1.008 | [0.973, 1.043] | ~ (noise) |
| micro/sol/quad_tg/equi/b0/d5/L10 | call | 3.49ms | 3.46ms | 0.991 | [0.958, 1.025] | ~ (noise) |
| micro/sol/quad_tg/equi/b0/d10/L4 | call | 15.83ms | 15.77ms | 0.997 | [0.979, 1.016] | ~ (noise) |
| micro/tg/iterate_mutable/equi/b0/d10/L4 | call | 7.89ms | 7.26ms | 1.084 | [1.071, 1.096] | faster |
| micro/sourcefunc/eval_normalized_in_place/d10 | call | 35.75us | 35.48us | 1.009 | [0.994, 1.025] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 976.2ns | 981.4ns | 1.001 | [0.980, 1.022] | ~ (noise) |
| micro/quadrule/cc_weights/n1025 | call | 27.73us | 27.77us | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.40ms | 1.40ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.21ms | 6.24ms | 0.996 | [0.988, 1.005] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 67.98ms | 69.12ms | 0.983 | [0.975, 0.992] | SLOWER |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.47ms | 7.48ms | 0.993 | [0.972, 1.014] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 65.32ms | 64.99ms | 1.021 | [0.975, 1.069] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 123.83us | 126.72us | 0.957 | [0.900, 1.016] | ~ (noise) |
| micro/dsg/prepare/equi/b1/d20/L6 | call | 96.78ms | 94.43ms | 1.026 | [1.017, 1.035] | faster |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 909.53us | 908.77us | 1.001 | [0.988, 1.014] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.66us | 243.00us | 0.998 | [0.977, 1.019] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.15ms | 39.20ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 919.53us | 921.99us | 0.995 | [0.990, 1.001] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.55us | 69.48us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.66ms | 126.53ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 61.67ms | 62.15ms | 0.993 | [0.984, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.29ms | 12.32ms | 0.997 | [0.990, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.90ms | 12.90ms | 1.025 | [0.962, 1.091] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 0.995 | [0.974, 1.016] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.48ms | 18.56ms | 0.996 | [0.989, 1.002] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 35.13ms | 35.06ms | 1.020 | [0.967, 1.076] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.88ms | 10.88ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.16ms | 3.14ms | 1.007 | [0.998, 1.015] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.30ms | 5.30ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 417.82us | 418.59us | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 835.0ns | 825.5ns | 1.001 | [0.985, 1.018] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.31us | 37.38us | 0.999 | [0.990, 1.008] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 31.7ns | 31.7ns | 0.962 | [0.854, 1.084] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.4ns | 197.7ns | 0.995 | [0.991, 0.998] | SLOWER |
| micro/interplin/tg/equi/b1/d8/L5 | call | 36.32us | 36.39us | 0.999 | [0.994, 1.005] | ~ (noise) |
| micro/interplin/tg/equi/b1/d10/L5 | call | 177.52us | 177.75us | 1.000 | [0.995, 1.006] | ~ (noise) |
| micro/interplin/tg/equi/b1/d2/L16 | call | 205.7ns | 201.4ns | 1.019 | [1.011, 1.027] | faster |
| micro/interplin/tg/equi/b1/d5/L8 | call | 2.99us | 2.98us | 1.004 | [1.000, 1.008] | faster |
| micro/interplin/tg/equi/b1/d16/L2 | call | 23.66ms | 23.22ms | 1.037 | [0.957, 1.124] | ~ (noise) |
| micro/interplin/sg/equi/b1/d10/L5 | call | 606.60ms | 609.44ms | 0.996 | [0.993, 1.000] | SLOWER |
| micro/interplin/sg/equi/b1/d8/L5 | call | 47.89ms | 48.80ms | 0.997 | [0.951, 1.046] | ~ (noise) |
| micro/interplin/sg/equi/b1/d5/L8 | call | 3.77ms | 3.77ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.51us | 9.00us | 0.945 | [0.939, 0.950] | SLOWER |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.19ms | 88.24ms | 1.002 | [0.993, 1.010] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 9.06ms | 9.04ms | 1.011 | [0.982, 1.040] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 698.19us | 706.80us | 0.989 | [0.984, 0.994] | SLOWER |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.49us | 7.60us | 0.985 | [0.979, 0.992] | SLOWER |
| micro/sol/interp_tg/cc/b0/d10/L2 | call | 41.32ms | 41.29ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d5/L6 | call | 992.44us | 993.11us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/sol/interp_tg/cheb1/b0/d5/L4 | call | 476.76us | 476.94us | 1.019 | [0.943, 1.101] | ~ (noise) |
| micro/sol/interp_tg/cc/b0/d2/L12 | call | 1.05ms | 1.04ms | 1.009 | [0.996, 1.021] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d10/L5 | call | 192.18us | 192.21us | 1.023 | [0.947, 1.104] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d8/L5 | call | 36.07us | 36.03us | 1.006 | [0.991, 1.020] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d2/L16 | call | 203.6ns | 203.9ns | 0.995 | [0.982, 1.008] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d5/L8 | call | 2.95us | 2.95us | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d16/L2 | call | 22.73ms | 22.75ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d10/L2 | call | 38.80ms | 38.81ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d5/L6 | call | 885.59us | 887.51us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/sol/interp_tg_integrand/cheb1/b0/d5/L4 | call | 226.79us | 226.39us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/sol/interp_tg_integrand/cc/b0/d2/L12 | call | 852.95us | 852.80us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d10/L5 | call | 189.32us | 190.58us | 1.006 | [0.956, 1.058] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d8/L5 | call | 35.86us | 35.88us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d2/L16 | call | 190.4ns | 194.3ns | 0.980 | [0.976, 0.984] | SLOWER |
| micro/sol/interplin_tg_integrand/equi/b1/d5/L8 | call | 2.91us | 2.91us | 0.999 | [0.990, 1.009] | ~ (noise) |
| micro/sol/interplin_tg_integrand/equi/b1/d16/L2 | call | 22.71ms | 22.90ms | 0.987 | [0.973, 1.002] | ~ (noise) |
| micro/sol/barycentric_1d/generic_cached_weights/n9 | call | 11.1ns | 11.0ns | 1.002 | [0.994, 1.011] | ~ (noise) |
| micro/sol/barycentric_1d/generic_cached_weights/n65 | call | 83.6ns | 83.3ns | 1.003 | [0.997, 1.008] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.54ms | 3.66ms | 3.157 | [3.128, 3.187] | faster |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.58ms | 3.65ms | 3.176 | [3.157, 3.195] | faster |
| micro/gen/sg/cc/b0/d2/L20 | call | 137.71ms | 68.11ms | 2.019 | [2.003, 2.035] | faster |
| micro/gen/sg/equi/b0/d5/L10 | call | 92.51us | 197.24us | 0.468 | [0.457, 0.479] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.85ms | 16.45ms | 1.023 | [1.012, 1.035] | faster |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.91ms | 9.81ms | 1.009 | [0.998, 1.020] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 1.78ms | 151.06us | 11.814 | [11.684, 11.945] | faster |
| micro/crosscall/quad_sg/build/cc/b0/d2/L20 | call | 260.37ms | 257.54ms | 1.008 | [0.996, 1.020] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d2/L20 | call | 2.206s | 2.187s | 1.008 | [1.005, 1.012] | faster |
| micro/crosscall/quad_sg/call_flipped/cc/b0/d2/L20 | call | 1.945s | 1.929s | 1.036 | [0.960, 1.119] | ~ (noise) |
| micro/crosscall/quad_sg/build/cc/b0/d5/L10 | call | 118.91us | 120.42us | 0.988 | [0.983, 0.993] | SLOWER |
| micro/crosscall/quad_sg/call/cc/b0/d5/L10 | call | 2.248s | 2.256s | 0.996 | [0.992, 1.000] | SLOWER |
| micro/crosscall/quad_sg/call_flipped/cc/b0/d5/L10 | call | 2.260s | 2.254s | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/crosscall/quad_sg/build/equi/b1/d20/L4 | call | 5.04us | 6.02us | 0.838 | [0.828, 0.848] | SLOWER |
| micro/crosscall/quad_sg/call/equi/b1/d20/L4 | call | 106.74ms | 106.82ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| micro/crosscall/quad_sg/call_flipped/equi/b1/d20/L4 | call | 106.88ms | 106.80ms | 0.990 | [0.962, 1.019] | ~ (noise) |
| micro/crosscall/quad_dsg/build/cc/b0/d5/L10 | call | 1.21ms | 1.26ms | 0.967 | [0.957, 0.976] | SLOWER |
| micro/crosscall/quad_dsg/call/cc/b0/d5/L10 | call | 301.67ms | 307.66ms | 0.980 | [0.971, 0.990] | SLOWER |
| micro/crosscall/quad_dsg/call_flipped/cc/b0/d5/L10 | call | 302.95ms | 308.79ms | 0.983 | [0.978, 0.989] | SLOWER |
| micro/crosscall/quad_dsg/build/equi/b1/d15/L5 | call | 4.02ms | 5.17ms | 0.780 | [0.772, 0.788] | SLOWER |
| micro/crosscall/quad_dsg/call/equi/b1/d15/L5 | call | 185.39ms | 185.88ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/crosscall/quad_dsg/call_flipped/equi/b1/d15/L5 | call | 190.42ms | 191.67ms | 0.994 | [0.988, 0.999] | SLOWER |
| micro/crosscall/quad_dsg/build/equi/b0/d3/L14 | call | 4.05ms | 4.02ms | 1.009 | [1.001, 1.016] | faster |
| micro/crosscall/quad_dsg/call/equi/b0/d3/L14 | call | 119.95ms | 121.22ms | 0.990 | [0.986, 0.993] | SLOWER |
| micro/crosscall/quad_dsg/call_flipped/equi/b0/d3/L14 | call | 124.12ms | 125.05ms | 0.994 | [0.988, 1.000] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d7/L4 | call | 59.17us | 47.79us | 1.237 | [1.225, 1.248] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 104.70ms | 105.05ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d7/L4 | call | 104.80ms | 104.97ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d2/L12 | call | 1.53ms | 1.03ms | 1.486 | [1.477, 1.496] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.31ms | 5.30ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d2/L12 | call | 6.34ms | 6.14ms | 1.033 | [1.026, 1.039] | faster |
| micro/crosscall/interp_dsg/build/equi/b0/d3/L5 | call | 10.77us | 11.73us | 0.917 | [0.910, 0.923] | SLOWER |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 417.97us | 418.47us | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/equi/b0/d3/L5 | call | 429.89us | 430.29us | 0.998 | [0.990, 1.005] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d10/L2 | call | 22.54us | 20.68us | 1.093 | [1.052, 1.137] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 545.36ms | 545.48ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d10/L2 | call | 545.61ms | 544.79ms | 1.004 | [0.995, 1.013] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d2/L16 | call | 7.34ms | 5.10ms | 1.441 | [1.426, 1.456] | faster |
| micro/crosscall/interplin_dsg/call/equi/b1/d2/L16 | call | 7.20us | 7.33us | 0.986 | [0.974, 0.998] | SLOWER |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d2/L16 | call | 7.39ms | 5.12ms | 1.447 | [1.439, 1.456] | faster |
| micro/crosscall/interplin_dsg/build/equi/b1/d10/L5 | call | 2.35ms | 1.68ms | 1.401 | [1.392, 1.410] | faster |
| micro/crosscall/interplin_dsg/call/equi/b1/d10/L5 | call | 84.11ms | 84.08ms | 1.002 | [0.997, 1.008] | ~ (noise) |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d10/L5 | call | 86.23ms | 85.50ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| micro/crosscall/interplin_dsg/build/equi/b1/d5/L8 | call | 420.54us | 203.71us | 2.067 | [2.033, 2.101] | faster |
| micro/crosscall/interplin_dsg/call/equi/b1/d5/L8 | call | 686.01us | 692.32us | 0.990 | [0.986, 0.995] | SLOWER |
| micro/crosscall/interplin_dsg/call_flipped/equi/b1/d5/L8 | call | 1.24ms | 981.12us | 1.263 | [1.246, 1.279] | faster |

Sum of medians (call, common cases): A = 14.130s, B = 14.016s, saved = 113.27ms (1.008x)
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 0.1%, 0.1%, 0.1%, 1.9%
Round durations (s): 154, 154, 154, 153, 153 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 768s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

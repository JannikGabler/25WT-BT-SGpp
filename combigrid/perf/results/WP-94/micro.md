A/B `micro`: A=`WP-94-before` B=`WP-94-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/global_tg/cc/b0/d5/L6 | call | 908.62us | 908.99us | 1.000 | [0.987, 1.013] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.32us | 243.24us | 1.001 | [0.980, 1.022] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.17ms | 39.34ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 921.64us | 920.33us | 1.005 | [0.997, 1.014] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.60us | 69.49us | 1.006 | [0.990, 1.023] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.56ms | 126.69ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 61.57ms | 62.20ms | 0.992 | [0.984, 1.001] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.30ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.88ms | 12.88ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.55ms | 18.55ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.44us | 4.38us | 1.011 | [0.988, 1.035] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.58us | 26.31us | 1.010 | [1.006, 1.013] | faster |
| micro/interp/sg/cc/b0/d3/L3 | call | 113.44us | 112.62us | 1.012 | [0.997, 1.026] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 19.06us | 13.04us | 1.469 | [1.457, 1.481] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 73.84us | 55.26us | 1.333 | [1.323, 1.344] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 147.65us | 135.13us | 1.092 | [1.088, 1.096] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.33us | 1.13us | 1.173 | [1.156, 1.190] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 292.00us | 295.99us | 0.987 | [0.981, 0.992] | SLOWER |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 307.03us | 305.70us | 1.006 | [0.995, 1.016] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.87ms | 34.92ms | 0.992 | [0.971, 1.014] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.78ms | 10.80ms | 0.995 | [0.977, 1.013] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.07ms | 3.06ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.16ms | 5.17ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 411.25us | 412.19us | 0.996 | [0.987, 1.005] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 245.32ms | 246.36ms | 0.997 | [0.990, 1.005] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.32ms | 38.23ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.58ms | 52.56ms | 0.993 | [0.966, 1.019] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.47ms | 19.50ms | 1.034 | [0.936, 1.142] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 834.1ns | 828.9ns | 0.999 | [0.979, 1.019] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.42us | 37.54us | 0.999 | [0.990, 1.008] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 31.9ns | 32.4ns | 0.984 | [0.978, 0.991] | SLOWER |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.6ns | 196.6ns | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d7/L4 | call | 30.41us | 28.70us | 1.059 | [1.044, 1.075] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 104.22ms | 104.27ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d7/L4 | call | 104.30ms | 104.34ms | 0.995 | [0.985, 1.006] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d2/L12 | call | 1.04ms | 914.95us | 1.131 | [1.122, 1.140] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.17ms | 5.16ms | 1.042 | [0.930, 1.168] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d2/L12 | call | 6.11ms | 6.10ms | 0.995 | [0.979, 1.011] | ~ (noise) |
| micro/crosscall/interp_dsg/build/equi/b0/d3/L5 | call | 9.97us | 9.27us | 1.081 | [1.058, 1.104] | faster |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 410.97us | 411.82us | 0.997 | [0.985, 1.008] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/equi/b0/d3/L5 | call | 421.24us | 422.79us | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d10/L2 | call | 13.76us | 12.81us | 1.087 | [1.062, 1.113] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 543.17ms | 543.25ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d10/L2 | call | 543.22ms | 543.44ms | 1.004 | [0.991, 1.016] | ~ (noise) |

Sum of medians (call, common cases): A = 1.993s, B = 1.996s, saved = -2187233.8ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.3%, 0.3%, 0.4%, 0.2%
Round durations (s): 31, 31, 31, 31, 31 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 155s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

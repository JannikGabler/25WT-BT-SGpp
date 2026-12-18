A/B `micro`: A=`WP-94-before` B=`WP-94-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/global_tg/cc/b0/d5/L6 | call | 909.76us | 909.53us | 1.000 | [0.987, 1.013] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.38us | 243.36us | 1.003 | [0.982, 1.024] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.34ms | 39.20ms | 1.003 | [0.994, 1.011] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 923.25us | 917.59us | 1.004 | [1.001, 1.008] | faster |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.53us | 69.55us | 0.998 | [0.993, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.61ms | 126.89ms | 0.998 | [0.993, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.74ms | 62.27ms | 1.010 | [0.978, 1.043] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.33ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.89ms | 12.88ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 0.995 | [0.985, 1.006] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.36ms | 18.54ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.43us | 4.40us | 1.010 | [1.004, 1.016] | faster |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.66us | 26.27us | 1.016 | [1.012, 1.020] | faster |
| micro/interp/sg/cc/b0/d3/L3 | call | 113.58us | 112.35us | 1.011 | [1.006, 1.015] | faster |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 19.07us | 12.97us | 1.468 | [1.454, 1.483] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 73.76us | 54.98us | 1.339 | [1.328, 1.350] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 148.16us | 135.47us | 1.094 | [1.089, 1.099] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.33us | 1.08us | 1.233 | [1.199, 1.269] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 292.10us | 293.98us | 0.991 | [0.985, 0.997] | SLOWER |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 306.95us | 308.24us | 0.989 | [0.965, 1.014] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.85ms | 34.90ms | 0.997 | [0.985, 1.008] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.81ms | 10.78ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.07ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.16ms | 5.17ms | 0.997 | [0.991, 1.004] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 411.21us | 410.78us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 246.63ms | 246.83ms | 0.995 | [0.986, 1.004] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.31ms | 38.30ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.43ms | 52.55ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.45ms | 19.51ms | 0.990 | [0.971, 1.010] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 839.5ns | 835.1ns | 1.007 | [0.999, 1.014] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.42us | 37.69us | 0.994 | [0.985, 1.003] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 31.9ns | 31.8ns | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.8ns | 196.7ns | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d7/L4 | call | 30.16us | 28.54us | 1.062 | [1.045, 1.081] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 104.14ms | 104.36ms | 0.995 | [0.987, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d7/L4 | call | 104.15ms | 104.33ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d2/L12 | call | 1.04ms | 915.49us | 1.128 | [1.116, 1.139] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.16ms | 5.17ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d2/L12 | call | 6.10ms | 6.11ms | 0.992 | [0.970, 1.015] | ~ (noise) |
| micro/crosscall/interp_dsg/build/equi/b0/d3/L5 | call | 9.82us | 8.78us | 1.110 | [1.076, 1.145] | faster |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 411.04us | 411.97us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/equi/b0/d3/L5 | call | 421.30us | 420.86us | 1.002 | [0.996, 1.009] | ~ (noise) |
| micro/crosscall/interp_dsg/build/cc/b0/d10/L2 | call | 13.99us | 12.73us | 1.096 | [1.080, 1.113] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 543.30ms | 543.59ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/interp_dsg/call_flipped/cc/b0/d10/L2 | call | 543.28ms | 544.11ms | 1.003 | [0.989, 1.017] | ~ (noise) |

Sum of medians (call, common cases): A = 1.996s, B = 1.997s, saved = -1663233.9ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 31, 31, 31, 31, 31 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 155s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

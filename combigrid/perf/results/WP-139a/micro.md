A/B `micro`: A=`WP-139a-before` B=`WP-139a-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/global_tg/cc/b0/d5/L6 | call | 909.86us | 908.34us | 1.002 | [0.989, 1.015] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 232.70us | 232.65us | 0.999 | [0.978, 1.021] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.20ms | 39.21ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 920.09us | 918.87us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 31.68us | 31.68us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.46ms | 127.00ms | 0.920 | [0.736, 1.150] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.11ms | 62.27ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.29ms | 12.30ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.87ms | 12.85ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 822.17us | 822.01us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.19ms | 18.27ms | 0.995 | [0.987, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.53us | 4.58us | 0.988 | [0.982, 0.994] | SLOWER |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.46us | 26.42us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.84us | 112.71us | 1.034 | [0.944, 1.132] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.81us | 1.81us | 0.997 | [0.984, 1.010] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.62us | 3.64us | 0.995 | [0.991, 0.999] | SLOWER |
| micro/interp/sg/equi/b0/d3/L2 | call | 37.44us | 37.54us | 0.997 | [0.991, 1.003] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.83us | 1.81us | 1.004 | [0.987, 1.022] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 3.65us | 3.68us | 0.991 | [0.979, 1.003] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 37.45us | 37.49us | 0.999 | [0.990, 1.008] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.67us | 1.69us | 0.989 | [0.968, 1.011] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.43us | 3.44us | 1.003 | [0.981, 1.025] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.30us | 37.26us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 12.97us | 12.93us | 1.002 | [0.996, 1.008] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 274.27us | 274.07us | 0.994 | [0.977, 1.012] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 2.08ms | 2.08ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 3.87us | 3.91us | 0.993 | [0.978, 1.009] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.66us | 5.65us | 0.998 | [0.990, 1.007] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L2 | call | 21.55us | 21.65us | 0.995 | [0.989, 1.001] | ~ (noise) |
| micro/interp/dsg/equi/b0/d2/L7 | call | 133.11us | 133.34us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 2.51us | 2.51us | 0.990 | [0.954, 1.028] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d1/L0 | call | 7.67us | 7.66us | 1.000 | [0.992, 1.009] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 6.73us | 6.75us | 0.997 | [0.990, 1.003] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 4.90us | 4.88us | 1.008 | [0.997, 1.019] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L1 | call | 9.75us | 9.81us | 0.997 | [0.982, 1.012] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 8.42us | 8.41us | 1.003 | [0.981, 1.025] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 39.83us | 39.88us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d3/L2 | call | 28.24us | 28.35us | 0.999 | [0.984, 1.014] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 25.72us | 25.84us | 0.992 | [0.985, 1.000] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/dsg_cold/equi/b0/d2/L7 | call | 916.67us | 917.47us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 144.04us | 144.27us | 1.002 | [0.993, 1.012] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 4.95us | 4.97us | 0.995 | [0.981, 1.010] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 12.30us | 12.30us | 0.999 | [0.994, 1.004] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 51.35us | 51.28us | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 135.24us | 135.09us | 1.000 | [0.993, 1.006] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 1.02us | 1.01us | 1.005 | [0.993, 1.017] | ~ (noise) |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.18us | 6.08us | 1.006 | [0.988, 1.025] | ~ (noise) |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 19.72us | 19.58us | 1.042 | [0.943, 1.152] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.97ms | 34.85ms | 0.997 | [0.977, 1.017] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.80ms | 10.80ms | 0.996 | [0.985, 1.008] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.06ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.17ms | 5.16ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 257.61us | 257.72us | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 246.61ms | 244.49ms | 1.007 | [0.997, 1.016] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.24ms | 38.26ms | 0.998 | [0.987, 1.009] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.48ms | 52.56ms | 0.992 | [0.976, 1.008] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.50ms | 19.47ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 833.6ns | 834.5ns | 0.999 | [0.992, 1.007] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 36.85us | 36.91us | 0.999 | [0.991, 1.008] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 32.5ns | 32.5ns | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 197.0ns | 196.8ns | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m1 | call | 927.21us | 930.27us | 0.997 | [0.993, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m1 | call | 1.03ms | 1.03ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m1 | call | 907.38us | 908.71us | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m1 | call | 961.90us | 962.87us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m1 | call | 232.03us | 232.15us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m1 | call | 246.68us | 246.56us | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m1 | call | 40.80ms | 40.85ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m1 | call | 42.17ms | 42.23ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m2 | call | 1.85ms | 1.86ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m2 | call | 2.07ms | 2.07ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m2 | call | 1.81ms | 1.82ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m2 | call | 1.92ms | 1.92ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m2 | call | 465.29us | 464.23us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m2 | call | 491.26us | 490.61us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m2 | call | 81.57ms | 81.62ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m2 | call | 81.24ms | 81.18ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m4 | call | 3.72ms | 3.71ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m4 | call | 3.65ms | 3.64ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m4 | call | 3.63ms | 3.62ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m4 | call | 3.64ms | 3.64ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m4 | call | 930.73us | 930.52us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m4 | call | 931.19us | 929.47us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m4 | call | 163.07ms | 162.56ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m4 | call | 145.46ms | 145.53ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m8 | call | 7.44ms | 7.44ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m8 | call | 6.78ms | 6.80ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m8 | call | 7.29ms | 7.27ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m8 | call | 7.13ms | 7.12ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m8 | call | 1.87ms | 1.87ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m8 | call | 1.82ms | 1.82ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m8 | call | 322.27ms | 322.42ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m8 | call | 278.77ms | 279.30ms | 1.004 | [0.987, 1.020] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | call | 29.88ms | 29.86ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d2/L12/m32 | call | 26.34ms | 26.34ms | 1.003 | [0.960, 1.048] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d5/L6/m32 | call | 29.42ms | 29.42ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d5/L6/m32 | call | 28.26ms | 28.27ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cheb1/b0/d5/L4/m32 | call | 7.54ms | 7.53ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/global_tg_vec/cheb1/b0/d5/L4/m32 | call | 7.23ms | 7.23ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| micro/interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | call | 1.308s | 1.308s | 0.994 | [0.975, 1.014] | ~ (noise) |
| micro/interp/global_tg_vec/cc/b0/d10/L2/m32 | call | 1.035s | 1.034s | 1.011 | [0.987, 1.034] | ~ (noise) |

Sum of medians (call, common cases): A = 4.379s, B = 4.377s, saved = 2.14ms (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 79, 79, 79, 79, 79 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 395s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

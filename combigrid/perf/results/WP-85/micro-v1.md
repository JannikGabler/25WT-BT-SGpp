A/B `micro`: A=`WP-85-before` B=`WP-85-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.89ms | 106.82ms | 1.004 | [0.993, 1.014] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.10ms | 43.88ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.39ms | 111.34ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.76ms | 99.90ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.23ms | 43.95ms | 1.011 | [0.997, 1.025] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.75ms | 106.80ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dsg/operator/equi/b0/d3/L12 | call | 25.50ms | 25.30ms | 1.008 | [1.004, 1.012] | faster |
| micro/dsg/operator/equi/b0/d5/L8 | call | 50.52ms | 49.71ms | 1.017 | [1.014, 1.021] | faster |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.45ms | 20.60ms | 0.977 | [0.932, 1.025] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.53ms | 94.64ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.62ms | 1.61ms | 1.004 | [1.000, 1.008] | faster |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.60ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.89ms | 155.46ms | 1.010 | [0.992, 1.029] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.40ms | 3.40ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.32ms | 3.30ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.76ms | 4.76ms | 1.004 | [0.991, 1.018] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.73ms | 4.72ms | 1.006 | [0.986, 1.028] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 132.48ms | 165.14ms | 0.865 | [0.791, 0.945] | SLOWER |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 100.46ms | 86.39ms | 1.163 | [0.969, 1.396] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 94.90ms | 86.41ms | 1.099 | [0.972, 1.242] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 31.03ms | 30.58ms | 1.016 | [1.000, 1.033] | faster |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.81ms | 126.66ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.08ms | 62.15ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.33ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.89ms | 12.89ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.53ms | 18.57ms | 0.994 | [0.986, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.36us | 4.43us | 0.984 | [0.973, 0.996] | SLOWER |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.60us | 26.86us | 0.990 | [0.985, 0.994] | SLOWER |
| micro/interp/sg/cc/b0/d3/L3 | call | 113.59us | 114.26us | 0.996 | [0.992, 0.999] | SLOWER |
| micro/interp/dsg/cc/b0/d8/L2 | call | 35.23ms | 35.02ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.92ms | 10.79ms | 1.010 | [1.004, 1.017] | faster |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.15ms | 3.13ms | 1.005 | [1.001, 1.008] | faster |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.30ms | 5.29ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 418.77us | 417.96us | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 246.31ms | 246.26ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.56ms | 38.47ms | 1.003 | [1.000, 1.007] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.48ms | 52.55ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.65ms | 19.67ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interplin/sg/equi/b1/d10/L5 | call | 604.44ms | 605.04ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/interplin/sg/equi/b1/d8/L5 | call | 47.94ms | 47.96ms | 1.011 | [0.978, 1.045] | ~ (noise) |
| micro/interplin/sg/equi/b1/d5/L8 | call | 3.77ms | 3.76ms | 1.003 | [0.999, 1.008] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.85us | 8.88us | 0.993 | [0.981, 1.005] | ~ (noise) |
| micro/interplin/sg/equi/b1/d1/L10 | call | 1.33us | 1.37us | 0.975 | [0.961, 0.989] | SLOWER |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.97us | 4.99us | 0.996 | [0.987, 1.004] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L6 | call | 35.52us | 35.52us | 1.003 | [0.988, 1.018] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L10 | call | 92.85us | 92.83us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interplin/sg/equi/b1/d4/L6 | call | 250.64us | 249.98us | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.39ms | 88.14ms | 1.009 | [0.988, 1.030] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 9.01ms | 9.00ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 704.64us | 710.03us | 0.991 | [0.978, 1.004] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.60us | 7.89us | 0.949 | [0.888, 1.015] | ~ (noise) |
| micro/interplin/sg_vec/equi/b1/d8/L5/m4 | call | 193.66ms | 193.52ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interplin/dsg_vec/equi/b1/d8/L5/m4 | call | 32.21ms | 31.91ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| micro/interplin/sg_vec/equi/b1/d2/L16/m4 | call | 25.11us | 25.12us | 1.000 | [0.993, 1.006] | ~ (noise) |
| micro/interplin/dsg_vec/equi/b1/d2/L16/m4 | call | 15.52us | 16.17us | 0.959 | [0.956, 0.963] | SLOWER |
| micro/expensive/quad_vec/sg/cc/b1/d7/L4/m4/c1us | call | 61.11ms | 61.16ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/expensive/quad_vec/dsg/cc/b1/d7/L4/m4/c1us | call | 22.23ms | 22.29ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d2/L20 | call | 2.189s | 2.187s | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d5/L10 | call | 2.256s | 2.250s | 1.004 | [0.998, 1.011] | ~ (noise) |
| micro/crosscall/quad_sg/call/equi/b1/d20/L4 | call | 106.90ms | 106.84ms | 1.016 | [0.959, 1.077] | ~ (noise) |
| micro/crosscall/quad_dsg/call/cc/b0/d5/L10 | call | 307.20ms | 302.09ms | 1.018 | [1.012, 1.024] | faster |
| micro/crosscall/quad_dsg/call/equi/b1/d15/L5 | call | 185.61ms | 185.14ms | 1.017 | [0.977, 1.058] | ~ (noise) |
| micro/crosscall/quad_dsg/call/equi/b0/d3/L14 | call | 121.07ms | 120.31ms | 1.003 | [0.985, 1.020] | ~ (noise) |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 106.34ms | 104.97ms | 1.014 | [1.002, 1.027] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.29ms | 5.31ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 418.22us | 416.43us | 1.004 | [1.000, 1.008] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 545.95ms | 545.02ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d2/L16 | call | 7.35us | 7.56us | 0.975 | [0.964, 0.985] | SLOWER |
| micro/crosscall/interplin_dsg/call/equi/b1/d10/L5 | call | 84.27ms | 84.17ms | 1.008 | [0.976, 1.041] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d5/L8 | call | 692.95us | 694.69us | 0.997 | [0.989, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 8.857s, B = 8.848s, saved = 8.74ms (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 90, 90, 90, 90, 90 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 449s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

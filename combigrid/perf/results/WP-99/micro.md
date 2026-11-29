A/B `micro`: A=`WP-99-before` B=`WP-99-after`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.91ms | 5.85ms | 1.011 | [1.008, 1.014] | faster |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.01ms | 3.00ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 14.14ms | 13.91ms | 1.014 | [1.006, 1.022] | faster |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.91ms | 5.85ms | 1.011 | [1.005, 1.016] | faster |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 14.12ms | 13.89ms | 1.015 | [1.012, 1.019] | faster |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.43ms | 111.29ms | 1.001 | [0.998, 1.003] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 100.01ms | 99.84ms | 1.002 | [0.999, 1.004] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.32ms | 43.97ms | 1.010 | [1.005, 1.015] | faster |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.59ms | 106.62ms | 1.057 | [0.921, 1.214] | ~ (noise) |
| micro/dsg/operator/equi/b0/d3/L12 | call | 25.29ms | 25.50ms | 0.990 | [0.987, 0.994] | SLOWER |
| micro/dsg/operator/equi/b0/d5/L8 | call | 49.66ms | 50.45ms | 0.987 | [0.975, 0.998] | SLOWER |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.54ms | 20.63ms | 0.996 | [0.993, 1.000] | SLOWER |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.79ms | 155.79ms | 1.003 | [0.996, 1.011] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.40ms | 3.40ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.30ms | 3.30ms | 0.999 | [0.996, 1.002] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.77ms | 4.75ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.72ms | 4.73ms | 0.994 | [0.973, 1.014] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.53ms | 7.47ms | 0.994 | [0.941, 1.050] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 65.36ms | 64.88ms | 1.006 | [1.000, 1.012] | faster |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 123.83us | 123.98us | 0.976 | [0.925, 1.030] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.53ms | 54.55ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 90.35ms | 90.87ms | 1.000 | [0.985, 1.015] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 284.41ms | 286.52ms | 0.991 | [0.988, 0.994] | SLOWER |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 223.68ms | 225.78ms | 0.989 | [0.984, 0.994] | SLOWER |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 199.53ms | 145.32ms | 1.176 | [1.001, 1.381] | faster |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 96.01ms | 109.39ms | 0.888 | [0.788, 1.000] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 90.22ms | 109.43ms | 0.882 | [0.787, 0.988] | SLOWER |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.37ms | 30.98ms | 0.982 | [0.977, 0.986] | SLOWER |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 910.63us | 908.08us | 1.002 | [0.993, 1.011] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.31us | 243.28us | 0.999 | [0.985, 1.013] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.25ms | 39.20ms | 0.999 | [0.993, 1.004] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 921.93us | 921.97us | 1.000 | [0.997, 1.002] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.65us | 69.54us | 1.018 | [0.994, 1.043] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.83us | 8.88us | 0.999 | [0.981, 1.018] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.91us | 4.92us | 0.990 | [0.971, 1.010] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.11ms | 45.40ms | 0.995 | [0.990, 0.999] | SLOWER |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.17ms | 11.21ms | 0.996 | [0.990, 1.003] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.16ms | 11.18ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 98.64ms | 98.51ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 103.02us | 103.00us | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.78ms | 15.83ms | 0.997 | [0.993, 1.002] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.19ms | 9.20ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 833.88us | 833.49us | 1.001 | [0.998, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.28ms | 2.31ms | 0.989 | [0.984, 0.993] | SLOWER |
| micro/gen/sg/equi/b0/d2/L20 | call | 31.44ms | 31.52ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 167.60ms | 167.76ms | 0.998 | [0.996, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 2.250s, B = 2.233s, saved = 16.45ms (1.007x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.3%, 0.2%, 0.2%, 0.1%, 0.2%, 0.2%
Round durations (s): 32, 32, 33, 32, 33, 32, 33, 32 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 260s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

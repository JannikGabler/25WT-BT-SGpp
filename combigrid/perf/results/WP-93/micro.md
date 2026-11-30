A/B `micro`: A=`WP-93-before` B=`WP-93-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.85ms | 5.85ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.99ms | 3.00ms | 0.989 | [0.958, 1.021] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.90ms | 13.98ms | 0.982 | [0.941, 1.026] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.87ms | 5.86ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.93ms | 13.90ms | 1.005 | [0.995, 1.014] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.65ms | 106.72ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.26ms | 44.26ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.24ms | 111.30ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.85ms | 99.87ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.20ms | 44.15ms | 1.007 | [0.988, 1.026] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.94ms | 106.56ms | 1.005 | [0.996, 1.014] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 119.06us | 119.20us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 116.67us | 116.52us | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/tg/iterate_mutable/equi/b0/d10/L4 | call | 7.56ms | 7.23ms | 1.042 | [1.031, 1.052] | faster |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 156.08ms | 156.44ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.41ms | 3.40ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.32ms | 3.31ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.74ms | 4.77ms | 0.995 | [0.984, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.75ms | 4.74ms | 0.987 | [0.934, 1.043] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.20ms | 135.47ms | 0.896 | [0.789, 1.017] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 89.35ms | 94.77ms | 0.895 | [0.759, 1.055] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 89.55ms | 108.76ms | 0.863 | [0.779, 0.956] | SLOWER |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.99ms | 30.99ms | 1.003 | [0.976, 1.031] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 910.57us | 910.70us | 0.997 | [0.984, 1.011] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.61us | 243.32us | 1.001 | [0.980, 1.023] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.21ms | 39.24ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 923.45us | 922.15us | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.52us | 69.79us | 0.996 | [0.991, 1.001] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.90us | 8.86us | 1.006 | [0.987, 1.025] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.92us | 4.92us | 0.999 | [0.980, 1.019] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d10/L5 | call | 192.07us | 192.42us | 0.987 | [0.949, 1.026] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d8/L5 | call | 36.00us | 36.05us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d2/L16 | call | 209.4ns | 205.5ns | 1.018 | [1.007, 1.029] | faster |
| micro/sol/interplin_tg/equi/b1/d5/L8 | call | 2.96us | 2.96us | 0.993 | [0.965, 1.022] | ~ (noise) |
| micro/sol/interplin_tg/equi/b1/d16/L2 | call | 22.78ms | 22.81ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 45.39ms | 45.23ms | 1.001 | [0.991, 1.010] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 11.29ms | 11.21ms | 1.004 | [0.982, 1.026] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 11.17ms | 11.19ms | 0.996 | [0.976, 1.017] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 98.65ms | 98.53ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 103.19us | 102.94us | 1.000 | [0.991, 1.008] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 15.98ms | 15.86ms | 1.006 | [0.994, 1.019] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.19ms | 9.29ms | 0.991 | [0.986, 0.997] | SLOWER |
| micro/gen/dsg/equi/b0/d3/L16 | call | 833.62us | 835.17us | 1.000 | [0.989, 1.012] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 2.31ms | 2.31ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 31.63ms | 31.52ms | 1.002 | [0.986, 1.018] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 168.13ms | 168.21ms | 1.001 | [0.995, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 1.533s, B = 1.564s, saved = -31366628.5ns (0.980x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.3%, 0.3%, 0.3%
Round durations (s): 28, 28, 28, 28, 28 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 141s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

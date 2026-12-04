A/B `micro`: A=`WP-84-before` B=`WP-84-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.86ms | 5.86ms | 1.070 | [0.877, 1.306] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.99ms | 3.00ms | 0.986 | [0.929, 1.045] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.91ms | 13.90ms | 1.001 | [0.989, 1.012] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.85ms | 5.85ms | 1.005 | [0.988, 1.022] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.90ms | 13.91ms | 0.987 | [0.953, 1.021] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.75ms | 106.69ms | 0.995 | [0.977, 1.013] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.00ms | 43.96ms | 0.998 | [0.989, 1.008] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.31ms | 111.46ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.99ms | 99.92ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.12ms | 44.17ms | 0.988 | [0.954, 1.022] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.64ms | 106.68ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 118.98us | 118.97us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 116.48us | 116.42us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 940.1ns | 969.3ns | 0.971 | [0.953, 0.990] | SLOWER |
| micro/quadrule/cc_weights/n1025 | call | 27.80us | 27.77us | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.39ms | 1.39ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.19ms | 6.20ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 68.83ms | 69.05ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.92us | 3.90us | 1.003 | [0.997, 1.009] | ~ (noise) |
| micro/quadrule/fejer1_weights/n33 | call | 4.61us | 4.64us | 0.996 | [0.989, 1.003] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 114.31us | 114.22us | 0.998 | [0.988, 1.008] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 206.70us | 206.84us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.25ms | 7.23ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.67ms | 11.65ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 31.68ms | 31.60ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.51ms | 55.05ms | 1.007 | [1.003, 1.012] | faster |
| micro/quadrule/cheb1_weights/n1048577 | call | 337.16ms | 338.33ms | 0.998 | [0.990, 1.007] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1048577 | call | 708.93ms | 707.15ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.25ms | 30.15ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 921.9ns | 1.03us | 0.899 | [0.882, 0.917] | SLOWER |
| micro/quadrule/inner_weights/cc/n1023 | call | 201.75us | 28.65us | 7.046 | [6.967, 7.126] | faster |
| micro/quadrule/inner_weights/cc/n32767 | call | 16.04ms | 1.42ms | 11.302 | [11.184, 11.421] | faster |
| micro/quadrule/inner_weights/cc/n131071 | call | 91.69ms | 6.29ms | 14.612 | [14.433, 14.793] | faster |
| micro/quadrule/inner_weights/equi/n1023 | call | 157.5ns | 142.3ns | 1.099 | [1.081, 1.118] | faster |
| micro/quadrule/inner_weights/equi/n131071 | call | 30.92us | 24.76us | 1.246 | [1.236, 1.256] | faster |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.51ms | 94.56ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.62ms | 1.62ms | 0.999 | [0.975, 1.023] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.60ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.85ms | 155.92ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.40ms | 3.40ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.30ms | 3.31ms | 0.995 | [0.990, 1.000] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.76ms | 4.76ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.75ms | 4.73ms | 1.008 | [0.990, 1.026] | ~ (noise) |

Sum of medians (call, common cases): A = 2.193s, B = 2.091s, saved = 101.07ms (1.048x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 30, 30, 30, 30, 30 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 152s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

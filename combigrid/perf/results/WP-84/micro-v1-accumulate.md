A/B `micro`: A=`WP-84-before` B=`WP-84-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.86ms | 5.88ms | 0.993 | [0.970, 1.017] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 3.00ms | 2.99ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.93ms | 13.88ms | 1.003 | [0.991, 1.015] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.86ms | 5.86ms | 1.011 | [0.978, 1.044] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.91ms | 13.97ms | 0.980 | [0.947, 1.014] | ~ (noise) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 107.01ms | 106.86ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.12ms | 43.97ms | 1.002 | [0.991, 1.013] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.39ms | 111.48ms | 1.006 | [0.989, 1.024] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.94ms | 100.09ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.07ms | 44.00ms | 1.005 | [0.992, 1.017] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.80ms | 106.76ms | 1.004 | [0.996, 1.013] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d15/L6 | call | 119.14us | 119.48us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/quad/compensated_combination/equi/b1/d20/L5 | call | 116.80us | 116.83us | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/quadrule/cc_weights/n33 | call | 941.0ns | 951.2ns | 0.986 | [0.976, 0.997] | SLOWER |
| micro/quadrule/cc_weights/n1025 | call | 27.72us | 27.88us | 0.995 | [0.991, 0.999] | SLOWER |
| micro/quadrule/cc_weights/n32769 | call | 1.39ms | 1.39ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.20ms | 6.18ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 68.79ms | 69.42ms | 0.989 | [0.986, 0.993] | SLOWER |
| micro/quadrule/cheb1_weights/n33 | call | 3.93us | 3.91us | 1.008 | [0.996, 1.020] | ~ (noise) |
| micro/quadrule/fejer1_weights/n33 | call | 4.62us | 4.62us | 0.994 | [0.972, 1.015] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 114.82us | 114.91us | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 207.07us | 207.55us | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.25ms | 7.24ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.66ms | 11.63ms | 1.007 | [1.001, 1.013] | faster |
| micro/quadrule/cheb1_weights/n131073 | call | 31.53ms | 31.67ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.42ms | 55.33ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 337.89ms | 338.63ms | 0.998 | [0.992, 1.003] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1048577 | call | 710.42ms | 711.26ms | 1.000 | [0.978, 1.022] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.24ms | 30.28ms | 0.997 | [0.990, 1.005] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 929.5ns | 1.01us | 0.919 | [0.906, 0.933] | SLOWER |
| micro/quadrule/inner_weights/cc/n1023 | call | 201.80us | 28.68us | 7.035 | [6.966, 7.104] | faster |
| micro/quadrule/inner_weights/cc/n32767 | call | 16.12ms | 1.42ms | 11.325 | [11.254, 11.397] | faster |
| micro/quadrule/inner_weights/cc/n131071 | call | 91.55ms | 6.34ms | 14.442 | [14.386, 14.498] | faster |
| micro/quadrule/inner_weights/equi/n1023 | call | 158.0ns | 616.8ns | 0.257 | [0.256, 0.257] | SLOWER |
| micro/quadrule/inner_weights/equi/n131071 | call | 30.94us | 100.63us | 0.307 | [0.299, 0.315] | SLOWER |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.82ms | 94.72ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.62ms | 1.62ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.61ms | 1.60ms | 1.004 | [0.989, 1.019] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.86ms | 155.70ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.41ms | 3.40ms | 1.017 | [0.976, 1.058] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.31ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.76ms | 4.78ms | 0.979 | [0.916, 1.047] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.74ms | 4.74ms | 1.000 | [0.986, 1.015] | ~ (noise) |

Sum of medians (call, common cases): A = 2.195s, B = 2.097s, saved = 98.16ms (1.047x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 30, 30, 30, 30, 30 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 152s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

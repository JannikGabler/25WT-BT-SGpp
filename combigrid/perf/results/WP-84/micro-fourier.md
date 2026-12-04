A/B `micro`: A=`WP-84-split` B=`WP-84-fourier`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quadrule/cc_weights/n33 | call | 945.7ns | 988.0ns | 0.959 | [0.953, 0.965] | SLOWER |
| micro/quadrule/cc_weights/n1025 | call | 27.80us | 27.75us | 1.006 | [0.994, 1.018] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.39ms | 1.40ms | 0.993 | [0.985, 1.000] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.17ms | 6.18ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 68.81ms | 68.93ms | 1.001 | [0.986, 1.015] | ~ (noise) |
| micro/quadrule/cheb1_weights/n33 | call | 3.89us | 3.94us | 0.977 | [0.934, 1.022] | ~ (noise) |
| micro/quadrule/fejer1_weights/n33 | call | 4.64us | 4.60us | 1.011 | [0.998, 1.024] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1025 | call | 114.69us | 114.31us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1025 | call | 207.21us | 206.88us | 1.001 | [0.996, 1.007] | ~ (noise) |
| micro/quadrule/cheb1_weights/n32769 | call | 7.26ms | 7.23ms | 1.003 | [1.000, 1.007] | ~ (noise) |
| micro/quadrule/fejer1_weights/n32769 | call | 11.64ms | 11.69ms | 0.995 | [0.989, 1.001] | ~ (noise) |
| micro/quadrule/cheb1_weights/n131073 | call | 31.70ms | 31.66ms | 1.010 | [0.991, 1.030] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131073 | call | 55.29ms | 55.23ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/quadrule/cheb1_weights/n1048577 | call | 335.82ms | 337.79ms | 0.993 | [0.981, 1.005] | ~ (noise) |
| micro/quadrule/fejer1_weights/n1048577 | call | 700.00ms | 701.27ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/quadrule/fejer1_weights/n131071 | call | 30.17ms | 30.11ms | 1.003 | [0.994, 1.011] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.00us | 1.06us | 0.944 | [0.936, 0.952] | SLOWER |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.49us | 28.56us | 0.997 | [0.988, 1.005] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.42ms | 1.42ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.30ms | 6.31ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n1048575 | call | 71.53ms | 71.63ms | 0.998 | [0.987, 1.009] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n1023 | call | 142.1ns | 142.1ns | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quadrule/inner_weights/equi/n131071 | call | 24.74us | 24.86us | 0.995 | [0.991, 0.998] | SLOWER |

Sum of medians (call, common cases): A = 1.328s, B = 1.331s, saved = -3367536.5ns (0.997x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.2%, 0.2%
Round durations (s): 18, 18, 18, 18, 18 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 89s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

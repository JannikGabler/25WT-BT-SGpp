A/B `micro`: A=`WP-94-before` B=`WP-94-after`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 292.50us | 295.28us | 0.990 | [0.985, 0.996] | SLOWER |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 306.92us | 306.17us | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n9 | call | 836.9ns | 830.1ns | 1.007 | [0.998, 1.015] | ~ (noise) |
| micro/interp/barycentric_1d/generic/n65 | call | 37.43us | 37.65us | 0.997 | [0.988, 1.006] | ~ (noise) |
| micro/interp/barycentric_1d/opt_cc/n9 | call | 31.9ns | 32.4ns | 0.984 | [0.982, 0.987] | SLOWER |
| micro/interp/barycentric_1d/opt_cc/n65 | call | 196.5ns | 196.5ns | 1.001 | [0.999, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 637.91us, B = 640.17us, saved = -2256.5ns (0.996x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 3, 3, 3, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 21s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

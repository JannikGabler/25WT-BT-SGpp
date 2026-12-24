A/B `micro`: A=`WP-139d-before` B=`WP-139d-before`, 16 thread(s), 12 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/equi/b0/d2/L16 | call | 11.86ms | 11.88ms | 1.008 | [0.985, 1.032] | ~ (noise) |
| micro/quad/operator/cc/b2/d2/L16 | call | 10.83ms | 10.81ms | 0.979 | [0.931, 1.029] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 388.13us | 387.59us | 1.007 | [0.990, 1.024] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 37.66us | 36.94us | 0.999 | [0.960, 1.039] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 47.65ms | 45.76ms | 1.012 | [0.938, 1.093] | ~ (noise) |

Sum of medians (call, common cases): A = 70.77ms, B = 68.88ms, saved = 1.89ms (1.027x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 33s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

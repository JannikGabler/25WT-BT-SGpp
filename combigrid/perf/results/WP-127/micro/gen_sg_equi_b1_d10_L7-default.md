A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b1/d10/L7 | call | 1.40ms | 1.46ms | 0.960 | [0.954, 0.966] | SLOWER |

Sum of medians (call, common cases): A = 1.40ms, B = 1.46ms, saved = -62205.7ns (0.957x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.5%, 0.0%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

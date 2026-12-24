A/B `micro`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 14 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b0/d2/L20 | call | 1.46ms | 1.52ms | 1.019 | [0.868, 1.196] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 5.17ms | 5.55ms | 0.914 | [0.728, 1.147] | ~ (noise) |

Sum of medians (call, common cases): A = 6.63ms, B = 7.08ms, saved = -442099.8ns (0.938x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.6%, 0.3%, 0.1%, 0.2%, 0.1%, 0.2%, 0.1%, 0.2%, 0.1%, 0.1%, 0.2%, 0.4%
Round durations (s): 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 19s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

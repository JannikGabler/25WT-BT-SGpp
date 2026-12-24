A/B `micro`: A=`WP-139d-g1` B=`WP-139d-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/tg/iterate/equi/b0/d10/L4 | call | 4.04ms | 4.04ms | 1.002 | [0.998, 1.005] | ~ (noise) |

Sum of medians (call, common cases): A = 4.04ms, B = 4.04ms, saved = 6.38us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.5%, 0.0%, 0.0%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

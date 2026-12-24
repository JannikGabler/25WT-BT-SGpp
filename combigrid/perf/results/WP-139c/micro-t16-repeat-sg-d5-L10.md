A/B `micro`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 14 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d5/L10 | call | 210.68us | 218.91us | 0.969 | [0.938, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 210.68us, B = 218.91us, saved = -8229.5ns (0.962x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.1%, 0.9%, 0.0%, 0.3%, 0.2%, 0.1%, 0.1%, 0.1%, 0.2%, 0.0%, 0.2%, 0.0%, 0.1%
Round durations (s): 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 6s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

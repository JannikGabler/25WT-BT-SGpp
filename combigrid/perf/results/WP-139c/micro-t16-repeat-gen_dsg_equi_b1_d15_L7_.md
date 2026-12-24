A/B `micro`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 14 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 1.93ms | 2.00ms | 0.988 | [0.957, 1.020] | ~ (noise) |

Sum of medians (call, common cases): A = 1.93ms, B = 2.00ms, saved = -72517.6ns (0.964x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.9%, 0.1%, 0.0%, 0.0%, 0.3%, 0.5%, 0.0%, 0.4%, 0.0%, 0.2%, 0.0%, 0.1%
Round durations (s): 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 7s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

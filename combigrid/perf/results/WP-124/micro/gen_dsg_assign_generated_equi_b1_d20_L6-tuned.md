A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 14.71ms | 14.81ms | 1.002 | [0.975, 1.030] | ~ (noise) |

Sum of medians (call, common cases): A = 14.71ms, B = 14.81ms, saved = -98763.9ns (0.993x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 0.1%, 0.5%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

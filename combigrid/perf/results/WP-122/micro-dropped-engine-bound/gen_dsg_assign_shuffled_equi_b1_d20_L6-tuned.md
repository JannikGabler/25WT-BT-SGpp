A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 46.59ms | 53.10ms | 0.875 | [0.870, 0.881] | SLOWER |

Sum of medians (call, common cases): A = 46.59ms, B = 53.10ms, saved = -6513983.3ns (0.877x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

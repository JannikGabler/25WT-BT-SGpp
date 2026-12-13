A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 8.35ms | 9.78ms | 0.857 | [0.840, 0.875] | SLOWER |

Sum of medians (call, common cases): A = 8.35ms, B = 9.78ms, saved = -1433343.0ns (0.853x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.4%, 0.3%, 0.1%
Round durations (s): 0, 0, 1, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-122-before` B=`WP-122-v3`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 28.84ms | 31.28ms | 0.922 | [0.918, 0.926] | SLOWER |

Sum of medians (call, common cases): A = 28.84ms, B = 31.28ms, saved = -2441479.0ns (0.922x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.6%, 0.2%, 0.2%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

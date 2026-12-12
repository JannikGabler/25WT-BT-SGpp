A/B `micro`: A=`WP-121-after` B=`WP-121-composed`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.48ms | 89.53ms | 0.913 | [0.908, 0.919] | SLOWER |

Sum of medians (call, common cases): A = 81.48ms, B = 89.53ms, saved = -8049009.5ns (0.910x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.4%, 0.1%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

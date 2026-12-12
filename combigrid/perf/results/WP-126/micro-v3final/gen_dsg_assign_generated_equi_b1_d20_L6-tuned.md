A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 13.19ms | 12.44ms | 1.060 | [1.055, 1.065] | faster |

Sum of medians (call, common cases): A = 13.19ms, B = 12.44ms, saved = 753.53us (1.061x)
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 0.2%, 0.1%, 0.1%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

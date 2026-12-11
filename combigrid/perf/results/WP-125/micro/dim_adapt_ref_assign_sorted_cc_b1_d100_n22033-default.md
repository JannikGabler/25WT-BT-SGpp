A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.73ms | 5.65ms | 1.016 | [1.008, 1.024] | faster |

Sum of medians (call, common cases): A = 5.73ms, B = 5.65ms, saved = 88.11us (1.016x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.1%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

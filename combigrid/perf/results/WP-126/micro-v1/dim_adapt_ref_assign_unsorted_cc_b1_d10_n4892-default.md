A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d10/n4892 | call | 722.67us | 751.12us | 0.961 | [0.953, 0.970] | SLOWER |

Sum of medians (call, common cases): A = 722.67us, B = 751.12us, saved = -28458.5ns (0.962x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.3%, 0.1%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

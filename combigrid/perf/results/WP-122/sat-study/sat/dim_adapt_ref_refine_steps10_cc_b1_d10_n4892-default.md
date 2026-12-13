A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 16.27ms | 14.89ms | 1.090 | [1.066, 1.114] | faster |

Sum of medians (call, common cases): A = 16.27ms, B = 14.89ms, saved = 1.37ms (1.092x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.1%, 0.4%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 5.96ms | 5.89ms | 1.015 | [1.001, 1.029] | faster |

Sum of medians (call, common cases): A = 5.96ms, B = 5.89ms, saved = 74.07us (1.013x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 1.3%, 0.1%, 0.9%
Round durations (s): 1, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

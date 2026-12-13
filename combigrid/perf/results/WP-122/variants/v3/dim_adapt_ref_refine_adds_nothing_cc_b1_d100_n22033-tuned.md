A/B `micro`: A=`WP-122-before` B=`WP-122-v3`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.65ms | 5.07ms | 1.510 | [1.500, 1.519] | faster |

Sum of medians (call, common cases): A = 7.65ms, B = 5.07ms, saved = 2.57ms (1.508x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.6%, 0.4%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

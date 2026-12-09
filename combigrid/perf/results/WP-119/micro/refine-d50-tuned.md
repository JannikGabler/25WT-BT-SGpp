A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 30.50ms | 28.60ms | 1.065 | [1.057, 1.073] | faster |

Sum of medians (call, common cases): A = 30.50ms, B = 28.60ms, saved = 1.90ms (1.066x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.7%, 0.3%, 0.7%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-122-before` B=`WP-122-v7diag`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 16.16ms | 15.80ms | 1.019 | [1.005, 1.032] | faster |

Sum of medians (call, common cases): A = 16.16ms, B = 15.80ms, saved = 364.26us (1.023x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.8%, 0.2%, 0.3%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

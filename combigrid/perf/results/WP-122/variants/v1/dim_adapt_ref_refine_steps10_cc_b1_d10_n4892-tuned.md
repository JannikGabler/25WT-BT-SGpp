A/B `micro`: A=`WP-122-before` B=`WP-122-v1`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.14ms | 13.92ms | 1.082 | [1.059, 1.107] | faster |

Sum of medians (call, common cases): A = 15.14ms, B = 13.92ms, saved = 1.22ms (1.088x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.7%, 0.2%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

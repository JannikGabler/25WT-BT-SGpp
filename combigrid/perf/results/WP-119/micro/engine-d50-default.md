A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 37.41ms | 31.90ms | 1.168 | [1.143, 1.193] | faster |

Sum of medians (call, common cases): A = 37.41ms, B = 31.90ms, saved = 5.51ms (1.173x)
Foreign CPU load per round (other processes, share of all CPUs): 1.1%, 0.8%, 0.5%, 0.7%, 0.9%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 10.30ms | 10.13ms | 1.015 | [1.008, 1.022] | faster |

Sum of medians (call, common cases): A = 10.30ms, B = 10.13ms, saved = 169.11us (1.017x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.1%, 0.3%, 0.3%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

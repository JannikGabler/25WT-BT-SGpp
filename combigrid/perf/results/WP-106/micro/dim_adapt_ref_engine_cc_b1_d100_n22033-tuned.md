A/B `micro`: A=`WP-106-before` B=`WP-106-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 45.31ms | 44.12ms | 1.027 | [1.016, 1.038] | faster |

Sum of medians (call, common cases): A = 45.31ms, B = 44.12ms, saved = 1.19ms (1.027x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.1%, 0.2%, 0.1%, 0.7%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

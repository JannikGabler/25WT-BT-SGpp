A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.89ms | 6.75ms | 1.176 | [1.157, 1.195] | faster |

Sum of medians (call, common cases): A = 7.89ms, B = 6.75ms, saved = 1.14ms (1.169x)
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 1.9%, 0.6%, 1.1%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

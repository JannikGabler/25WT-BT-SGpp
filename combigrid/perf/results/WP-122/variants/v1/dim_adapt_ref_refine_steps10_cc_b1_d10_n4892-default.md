A/B `micro`: A=`WP-122-before` B=`WP-122-v1`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 16.09ms | 14.91ms | 1.074 | [1.064, 1.084] | faster |

Sum of medians (call, common cases): A = 16.09ms, B = 14.91ms, saved = 1.17ms (1.079x)
Foreign CPU load per round (other processes, share of all CPUs): 2.6%, 0.5%, 0.7%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

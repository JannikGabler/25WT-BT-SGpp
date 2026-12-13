A/B `micro`: A=`WP-106-before` B=`WP-106-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.75ms | 15.92ms | 0.992 | [0.970, 1.013] | ~ (noise) |

Sum of medians (call, common cases): A = 15.75ms, B = 15.92ms, saved = -162318.9ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.0%, 0.3%, 0.9%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

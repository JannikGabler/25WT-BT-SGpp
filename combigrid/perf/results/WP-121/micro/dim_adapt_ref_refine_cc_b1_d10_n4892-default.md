A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.07ms | 8.35ms | 0.979 | [0.952, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 8.07ms, B = 8.35ms, saved = -277082.5ns (0.967x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.2%, 0.2%, 0.3%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

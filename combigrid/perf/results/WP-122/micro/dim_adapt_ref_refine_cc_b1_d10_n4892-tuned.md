A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.18ms | 7.40ms | 0.990 | [0.951, 1.031] | ~ (noise) |

Sum of medians (call, common cases): A = 7.18ms, B = 7.40ms, saved = -222594.0ns (0.970x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.5%, 0.5%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

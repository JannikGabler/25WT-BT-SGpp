A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.45ms | 81.99ms | 0.992 | [0.983, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 81.45ms, B = 81.99ms, saved = -535889.0ns (0.993x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.1%, 0.3%, 0.3%, 0.8%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

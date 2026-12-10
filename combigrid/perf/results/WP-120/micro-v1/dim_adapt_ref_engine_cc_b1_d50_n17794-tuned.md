A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 22.99ms | 23.38ms | 0.986 | [0.971, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 22.99ms, B = 23.38ms, saved = -388956.8ns (0.983x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.2%, 0.7%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

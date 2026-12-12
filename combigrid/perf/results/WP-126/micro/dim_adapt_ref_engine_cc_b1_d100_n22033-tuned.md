A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 43.99ms | 44.17ms | 0.993 | [0.977, 1.010] | ~ (noise) |

Sum of medians (call, common cases): A = 43.99ms, B = 44.17ms, saved = -179089.3ns (0.996x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.1%, 0.2%, 0.2%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

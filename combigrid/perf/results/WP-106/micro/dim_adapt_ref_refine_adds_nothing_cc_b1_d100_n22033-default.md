A/B `micro`: A=`WP-106-before` B=`WP-106-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.73ms | 7.70ms | 1.003 | [0.997, 1.010] | ~ (noise) |

Sum of medians (call, common cases): A = 7.73ms, B = 7.70ms, saved = 20.72us (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.4%, 0.0%, 0.4%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

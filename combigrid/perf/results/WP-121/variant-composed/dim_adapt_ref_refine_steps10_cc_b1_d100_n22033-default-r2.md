A/B `micro`: A=`WP-121-after` B=`WP-121-composed`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 155.47ms | 180.59ms | 0.858 | [0.855, 0.862] | SLOWER |

Sum of medians (call, common cases): A = 155.47ms, B = 180.59ms, saved = -25119421.0ns (0.861x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 0.2%, 0.3%, 0.3%, 0.2%, 0.3%, 0.2%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 12s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

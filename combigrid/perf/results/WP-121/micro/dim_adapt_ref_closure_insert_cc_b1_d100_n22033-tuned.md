A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 18.53ms | 18.14ms | 1.018 | [0.999, 1.036] | ~ (noise) |

Sum of medians (call, common cases): A = 18.53ms, B = 18.14ms, saved = 396.07us (1.022x)
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 1.5%, 0.3%, 0.1%, 1.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

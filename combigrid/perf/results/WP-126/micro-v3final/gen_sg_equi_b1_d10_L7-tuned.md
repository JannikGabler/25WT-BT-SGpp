A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b1/d10/L7 | call | 1.40ms | 1.39ms | 0.969 | [0.873, 1.075] | ~ (noise) |

Sum of medians (call, common cases): A = 1.40ms, B = 1.39ms, saved = 4.16us (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.1%, 0.3%, 0.7%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 12.64ms | 12.45ms | 1.034 | [0.987, 1.083] | ~ (noise) |

Sum of medians (call, common cases): A = 12.64ms, B = 12.45ms, saved = 181.25us (1.015x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.4%, 0.2%, 0.2%, 0.1%
Round durations (s): 1, 1, 1, 0, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

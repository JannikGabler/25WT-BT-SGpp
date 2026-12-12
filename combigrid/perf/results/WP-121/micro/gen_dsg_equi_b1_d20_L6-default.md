A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 21.31ms | 19.06ms | 1.117 | [1.112, 1.121] | faster |

Sum of medians (call, common cases): A = 21.31ms, B = 19.06ms, saved = 2.25ms (1.118x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.1%, 0.1%, 0.3%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 12.59ms | 12.43ms | 1.012 | [1.006, 1.019] | faster |

Sum of medians (call, common cases): A = 12.59ms, B = 12.43ms, saved = 153.26us (1.012x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.2%, 0.3%, 0.1%, 0.2%
Round durations (s): 1, 0, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

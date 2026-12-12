A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 98.50ms | 96.36ms | 1.019 | [1.006, 1.033] | faster |

Sum of medians (call, common cases): A = 98.50ms, B = 96.36ms, saved = 2.14ms (1.022x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.6%, 1.3%, 1.6%, 0.5%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

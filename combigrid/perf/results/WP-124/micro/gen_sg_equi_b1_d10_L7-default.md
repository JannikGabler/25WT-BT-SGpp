A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b1/d10/L7 | call | 2.65ms | 2.67ms | 0.992 | [0.986, 0.998] | SLOWER |

Sum of medians (call, common cases): A = 2.65ms, B = 2.67ms, saved = -14739.6ns (0.994x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.1%, 1.0%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

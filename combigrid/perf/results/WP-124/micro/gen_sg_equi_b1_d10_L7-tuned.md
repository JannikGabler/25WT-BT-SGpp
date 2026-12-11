A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b1/d10/L7 | call | 1.46ms | 1.48ms | 0.986 | [0.981, 0.992] | SLOWER |

Sum of medians (call, common cases): A = 1.46ms, B = 1.48ms, saved = -21383.3ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.1%, 0.0%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

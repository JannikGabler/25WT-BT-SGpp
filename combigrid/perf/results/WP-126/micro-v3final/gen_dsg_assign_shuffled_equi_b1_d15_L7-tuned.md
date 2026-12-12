A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 27.56ms | 28.73ms | 0.955 | [0.947, 0.963] | SLOWER |

Sum of medians (call, common cases): A = 27.56ms, B = 28.73ms, saved = -1172121.5ns (0.959x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.6%, 0.7%, 0.2%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 12.11ms | 10.56ms | 1.151 | [1.137, 1.165] | faster |

Sum of medians (call, common cases): A = 12.11ms, B = 10.56ms, saved = 1.55ms (1.147x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.4%, 0.6%, 0.1%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 9.55ms | 9.00ms | 1.059 | [1.049, 1.068] | faster |

Sum of medians (call, common cases): A = 9.55ms, B = 9.00ms, saved = 545.59us (1.061x)
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 0.5%, 0.4%, 0.6%, 0.5%
Round durations (s): 1, 1, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

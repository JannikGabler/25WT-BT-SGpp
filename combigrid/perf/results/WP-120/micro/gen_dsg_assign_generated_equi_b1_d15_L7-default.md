A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 11.64ms | 13.14ms | 0.886 | [0.874, 0.898] | SLOWER |

Sum of medians (call, common cases): A = 11.64ms, B = 13.14ms, saved = -1503744.4ns (0.886x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.3%, 0.2%, 0.1%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

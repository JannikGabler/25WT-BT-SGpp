A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.69ms | 5.77ms | 0.989 | [0.973, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 5.69ms, B = 5.77ms, saved = -80163.7ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

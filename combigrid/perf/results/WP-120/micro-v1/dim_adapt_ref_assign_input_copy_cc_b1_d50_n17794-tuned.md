A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 153.03us | 187.03us | 0.815 | [0.796, 0.834] | SLOWER |

Sum of medians (call, common cases): A = 153.03us, B = 187.03us, saved = -34000.6ns (0.818x)
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 0.2%, 0.2%, 0.2%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

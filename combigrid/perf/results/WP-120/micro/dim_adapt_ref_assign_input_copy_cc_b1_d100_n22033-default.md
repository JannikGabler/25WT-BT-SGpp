A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 539.03us | 660.80us | 0.824 | [0.806, 0.843] | SLOWER |

Sum of medians (call, common cases): A = 539.03us, B = 660.80us, saved = -121774.0ns (0.816x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.3%, 0.4%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/pareto_maxima/d20/S7/n300 | call | 90.35us | 92.74us | 0.974 | [0.970, 0.977] | SLOWER |

Sum of medians (call, common cases): A = 90.35us, B = 92.74us, saved = -2388.3ns (0.974x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.6%, 0.1%, 0.1%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/pareto_maxima/d20/S7/n300 | call | 90.99us | 94.42us | 0.965 | [0.959, 0.970] | SLOWER |

Sum of medians (call, common cases): A = 90.99us, B = 94.42us, saved = -3424.2ns (0.964x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.3%, 1.1%, 0.4%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

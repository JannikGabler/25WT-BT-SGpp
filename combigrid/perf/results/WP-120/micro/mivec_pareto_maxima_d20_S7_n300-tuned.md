A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/pareto_maxima/d20/S7/n300 | call | 91.01us | 94.82us | 0.961 | [0.957, 0.964] | SLOWER |

Sum of medians (call, common cases): A = 91.01us, B = 94.82us, saved = -3807.4ns (0.960x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.1%, 0.4%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

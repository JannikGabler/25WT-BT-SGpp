A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d15/S10/n300 | call | 85.51us | 86.66us | 1.004 | [0.971, 1.037] | ~ (noise) |

Sum of medians (call, common cases): A = 85.51us, B = 86.66us, saved = -1144.5ns (0.987x)
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 0.2%, 0.3%, 0.1%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

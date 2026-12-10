A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d20/S6/n100 | call | 11.15us | 10.95us | 1.014 | [0.995, 1.035] | ~ (noise) |

Sum of medians (call, common cases): A = 11.15us, B = 10.95us, saved = 193.9ns (1.018x)
Foreign CPU load per round (other processes, share of all CPUs): 1.1%, 0.2%, 0.2%, 0.6%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

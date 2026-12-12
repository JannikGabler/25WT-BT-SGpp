A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d5/S16/n1000 | call | 1.45ms | 1.47ms | 0.991 | [0.987, 0.996] | SLOWER |

Sum of medians (call, common cases): A = 1.45ms, B = 1.47ms, saved = -12644.9ns (0.991x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.1%, 0.1%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/ct_coeffs/d10/S12/n1000 | call | 15.04ms | 15.17ms | 0.994 | [0.985, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 15.04ms, B = 15.17ms, saved = -130087.5ns (0.991x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.3%, 0.2%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

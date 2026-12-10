A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/ct_coeffs/d10/S12/n1000 | call | 15.08ms | 15.06ms | 1.004 | [0.996, 1.012] | ~ (noise) |

Sum of medians (call, common cases): A = 15.08ms, B = 15.06ms, saved = 24.23us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.1%, 0.2%, 0.2%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

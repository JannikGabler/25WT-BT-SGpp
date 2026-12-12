A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/ct_coeffs/d10/S12/n1000 | call | 15.08ms | 8.93ms | 1.685 | [1.669, 1.701] | faster |

Sum of medians (call, common cases): A = 15.08ms, B = 8.93ms, saved = 6.15ms (1.688x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.3%, 0.3%, 0.0%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 9.46ms | 9.50ms | 0.997 | [0.984, 1.010] | ~ (noise) |

Sum of medians (call, common cases): A = 9.46ms, B = 9.50ms, saved = -32272.4ns (0.997x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.2%, 0.2%, 0.5%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

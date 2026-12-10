A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 9.53ms | 9.54ms | 0.993 | [0.984, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 9.53ms, B = 9.54ms, saved = -4725.9ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.2%, 0.4%, 0.1%
Round durations (s): 1, 0, 1, 0, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

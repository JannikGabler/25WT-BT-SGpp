A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d5/L10 | call | 198.48us | 198.23us | 1.003 | [0.997, 1.010] | ~ (noise) |

Sum of medians (call, common cases): A = 198.48us, B = 198.23us, saved = 245.8ns (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.0%, 0.2%, 0.4%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

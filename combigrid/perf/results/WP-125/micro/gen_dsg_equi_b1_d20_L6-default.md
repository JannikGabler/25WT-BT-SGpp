A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 21.35ms | 21.39ms | 0.995 | [0.980, 1.010] | ~ (noise) |

Sum of medians (call, common cases): A = 21.35ms, B = 21.39ms, saved = -39250.7ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 1.4%, 0.1%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

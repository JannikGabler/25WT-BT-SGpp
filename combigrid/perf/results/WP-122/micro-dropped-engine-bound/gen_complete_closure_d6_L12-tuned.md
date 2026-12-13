A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d6/L12 | call | 376.11us | 376.35us | 0.997 | [0.988, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 376.11us, B = 376.35us, saved = -244.7ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.3%, 0.3%, 0.0%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

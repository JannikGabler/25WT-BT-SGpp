A/B `micro`: A=`WP-124-before` B=`WP-124-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d6/L12 | call | 365.66us | 371.21us | 0.996 | [0.975, 1.018] | ~ (noise) |

Sum of medians (call, common cases): A = 365.66us, B = 371.21us, saved = -5549.9ns (0.985x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.0%, 0.3%, 0.3%, 0.8%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

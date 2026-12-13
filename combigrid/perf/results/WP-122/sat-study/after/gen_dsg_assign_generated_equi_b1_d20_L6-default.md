A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.40ms | 12.52ms | 1.033 | [0.903, 1.181] | ~ (noise) |

Sum of medians (call, common cases): A = 12.40ms, B = 12.52ms, saved = -124980.3ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.2%, 0.1%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

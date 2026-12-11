A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 14.93ms | 14.98ms | 0.999 | [0.993, 1.005] | ~ (noise) |

Sum of medians (call, common cases): A = 14.93ms, B = 14.98ms, saved = -50460.3ns (0.997x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 1.1%, 0.4%, 1.8%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 5s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d6/L12 | call | 366.90us | 365.28us | 1.001 | [0.984, 1.018] | ~ (noise) |

Sum of medians (call, common cases): A = 366.90us, B = 365.28us, saved = 1.62us (1.004x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.1%, 0.2%, 0.2%, 1.5%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

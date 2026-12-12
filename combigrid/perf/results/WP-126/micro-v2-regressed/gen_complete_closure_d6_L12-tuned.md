A/B `micro`: A=`WP-126-before` B=`WP-126-v2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d6/L12 | call | 357.64us | 378.90us | 0.948 | [0.930, 0.966] | SLOWER |

Sum of medians (call, common cases): A = 357.64us, B = 378.90us, saved = -21256.5ns (0.944x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.8%, 0.3%, 0.0%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

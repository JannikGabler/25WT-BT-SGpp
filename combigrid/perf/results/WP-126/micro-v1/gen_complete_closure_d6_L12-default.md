A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d6/L12 | call | 355.13us | 377.28us | 0.925 | [0.885, 0.968] | SLOWER |

Sum of medians (call, common cases): A = 355.13us, B = 377.28us, saved = -22141.8ns (0.941x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.0%, 0.5%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

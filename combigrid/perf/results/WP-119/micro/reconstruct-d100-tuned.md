A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct/cc/b1/d100/n22033 | call | 13.55ms | 19.32ms | 0.705 | [0.687, 0.725] | SLOWER |

Sum of medians (call, common cases): A = 13.55ms, B = 19.32ms, saved = -5771217.9ns (0.701x)
Foreign CPU load per round (other processes, share of all CPUs): 1.1%, 0.1%, 0.1%, 1.9%, 0.5%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

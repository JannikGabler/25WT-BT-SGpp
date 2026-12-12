A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 57.13ms | 57.56ms | 0.991 | [0.985, 0.997] | SLOWER |

Sum of medians (call, common cases): A = 57.13ms, B = 57.56ms, saved = -425365.5ns (0.993x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.2%, 0.1%, 0.8%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

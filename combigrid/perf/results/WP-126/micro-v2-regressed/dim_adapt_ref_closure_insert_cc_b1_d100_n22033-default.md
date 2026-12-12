A/B `micro`: A=`WP-126-before` B=`WP-126-v2`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.57ms | 39.11ms | 0.987 | [0.978, 0.997] | SLOWER |

Sum of medians (call, common cases): A = 38.57ms, B = 39.11ms, saved = -537478.0ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.6%, 0.1%, 0.3%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

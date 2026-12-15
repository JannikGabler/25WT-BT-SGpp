A/B `micro`: A=`WP-127-before` B=`WP-127-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 59.40ms | 59.40ms | 0.997 | [0.978, 1.016] | ~ (noise) |

Sum of medians (call, common cases): A = 59.40ms, B = 59.40ms, saved = 349.0ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.4%, 0.4%, 0.4%, 0.7%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}

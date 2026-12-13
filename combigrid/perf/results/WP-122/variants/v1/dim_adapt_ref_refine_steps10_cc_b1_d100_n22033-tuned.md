A/B `micro`: A=`WP-122-before` B=`WP-122-v1`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 157.55ms | 148.85ms | 1.058 | [1.048, 1.068] | faster |

Sum of medians (call, common cases): A = 157.55ms, B = 148.85ms, saved = 8.70ms (1.058x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 1.6%, 0.3%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 6s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

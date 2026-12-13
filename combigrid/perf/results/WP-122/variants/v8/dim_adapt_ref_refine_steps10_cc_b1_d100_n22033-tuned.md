A/B `micro`: A=`WP-122-before` B=`WP-122-v8`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 158.09ms | 157.53ms | 1.006 | [1.001, 1.012] | faster |

Sum of medians (call, common cases): A = 158.09ms, B = 157.53ms, saved = 555.93us (1.004x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.1%, 0.1%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 7s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

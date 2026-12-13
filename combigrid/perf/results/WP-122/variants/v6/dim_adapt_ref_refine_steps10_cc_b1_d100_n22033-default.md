A/B `micro`: A=`WP-122-before` B=`WP-122-v6`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 158.00ms | 146.51ms | 1.068 | [1.038, 1.099] | faster |

Sum of medians (call, common cases): A = 158.00ms, B = 146.51ms, saved = 11.49ms (1.078x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.1%, 0.2%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 7s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

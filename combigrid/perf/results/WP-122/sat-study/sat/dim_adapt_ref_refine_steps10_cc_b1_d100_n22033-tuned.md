A/B `micro`: A=`WP-122-before` B=`WP-122-sat`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 157.27ms | 146.49ms | 1.072 | [1.065, 1.080] | faster |

Sum of medians (call, common cases): A = 157.27ms, B = 146.49ms, saved = 10.78ms (1.074x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.3%, 0.1%, 0.3%, 0.1%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 6s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

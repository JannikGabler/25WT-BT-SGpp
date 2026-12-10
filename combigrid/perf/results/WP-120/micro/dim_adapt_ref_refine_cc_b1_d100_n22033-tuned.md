A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 58.95ms | 57.50ms | 1.028 | [1.018, 1.038] | faster |

Sum of medians (call, common cases): A = 58.95ms, B = 57.50ms, saved = 1.45ms (1.025x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.0%, 0.3%, 0.6%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

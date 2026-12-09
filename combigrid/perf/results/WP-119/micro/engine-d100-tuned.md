A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 47.95ms | 43.34ms | 1.108 | [1.091, 1.125] | faster |

Sum of medians (call, common cases): A = 47.95ms, B = 43.34ms, saved = 4.61ms (1.106x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.2%, 0.4%, 0.6%, 1.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

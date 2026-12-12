A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 18.27ms | 18.01ms | 1.016 | [1.009, 1.022] | faster |

Sum of medians (call, common cases): A = 18.27ms, B = 18.01ms, saved = 261.02us (1.014x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.0%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

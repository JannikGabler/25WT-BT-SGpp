A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct/cc/b1/d100/n22033 | call | 19.49ms | 9.96ms | 1.957 | [1.950, 1.964] | faster |

Sum of medians (call, common cases): A = 19.49ms, B = 9.96ms, saved = 9.52ms (1.956x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.3%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

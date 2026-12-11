A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 67.42ms | 58.17ms | 1.160 | [1.137, 1.183] | faster |

Sum of medians (call, common cases): A = 67.42ms, B = 58.17ms, saved = 9.25ms (1.159x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.1%, 0.3%, 0.1%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.35ms | 2.34ms | 1.007 | [1.000, 1.014] | ~ (noise) |

Sum of medians (call, common cases): A = 2.35ms, B = 2.34ms, saved = 10.57us (1.005x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.2%, 0.2%, 0.3%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

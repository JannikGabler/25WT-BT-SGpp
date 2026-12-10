A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d10/n4892 | call | 2.02ms | 2.03ms | 0.998 | [0.993, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 2.02ms, B = 2.03ms, saved = -4777.5ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 0.3%, 0.3%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

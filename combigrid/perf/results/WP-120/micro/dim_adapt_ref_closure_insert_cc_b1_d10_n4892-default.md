A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.85ms | 2.88ms | 0.987 | [0.975, 1.000] | ~ (noise) |

Sum of medians (call, common cases): A = 2.85ms, B = 2.88ms, saved = -31355.7ns (0.989x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.1%, 0.2%, 0.1%, 0.8%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

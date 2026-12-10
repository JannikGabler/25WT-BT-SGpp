A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 223.25ms | 162.79ms | 1.372 | [1.359, 1.386] | faster |

Sum of medians (call, common cases): A = 223.25ms, B = 162.79ms, saved = 60.46ms (1.371x)
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 0.7%, 0.4%, 0.2%, 0.2%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 8s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

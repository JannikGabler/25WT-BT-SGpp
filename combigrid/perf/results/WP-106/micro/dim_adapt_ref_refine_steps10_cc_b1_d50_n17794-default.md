A/B `micro`: A=`WP-106-before` B=`WP-106-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.87ms | 81.62ms | 1.002 | [0.997, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 81.87ms, B = 81.62ms, saved = 243.99us (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.1%, 0.3%, 0.0%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

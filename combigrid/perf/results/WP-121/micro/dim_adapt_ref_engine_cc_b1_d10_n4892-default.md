A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.20ms | 7.22ms | 1.015 | [0.982, 1.049] | ~ (noise) |

Sum of medians (call, common cases): A = 7.20ms, B = 7.22ms, saved = -21072.1ns (0.997x)
Foreign CPU load per round (other processes, share of all CPUs): 1.3%, 0.1%, 0.1%, 0.3%, 0.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

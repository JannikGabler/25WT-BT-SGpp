A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 6.76ms | 6.20ms | 1.098 | [1.071, 1.127] | faster |

Sum of medians (call, common cases): A = 6.76ms, B = 6.20ms, saved = 559.14us (1.090x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.1%, 0.7%, 0.4%, 0.9%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

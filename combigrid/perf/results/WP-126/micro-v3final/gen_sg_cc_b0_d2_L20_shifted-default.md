A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 170.09ms | 169.08ms | 1.005 | [1.001, 1.009] | faster |

Sum of medians (call, common cases): A = 170.09ms, B = 169.08ms, saved = 1.01ms (1.006x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.1%, 0.4%, 0.2%
Round durations (s): 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 9s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

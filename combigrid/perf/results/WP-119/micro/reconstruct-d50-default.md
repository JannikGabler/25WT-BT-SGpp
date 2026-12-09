A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct/cc/b1/d50/n17794 | call | 17.00ms | 10.48ms | 1.621 | [1.614, 1.628] | faster |

Sum of medians (call, common cases): A = 17.00ms, B = 10.48ms, saved = 6.51ms (1.621x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.9%, 0.6%, 0.9%, 0.6%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

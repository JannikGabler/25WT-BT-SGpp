A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct_state/cc/b1/d50/n17794 | call | 5.24ms | 5.50ms | 0.953 | [0.946, 0.960] | SLOWER |

Sum of medians (call, common cases): A = 5.24ms, B = 5.50ms, saved = -256210.9ns (0.953x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.2%, 0.2%, 0.2%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

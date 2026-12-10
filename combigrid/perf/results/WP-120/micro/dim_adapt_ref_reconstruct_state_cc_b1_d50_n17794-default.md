A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct_state/cc/b1/d50/n17794 | call | 5.27ms | 5.51ms | 0.955 | [0.949, 0.961] | SLOWER |

Sum of medians (call, common cases): A = 5.27ms, B = 5.51ms, saved = -246362.0ns (0.955x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.0%, 0.3%, 0.2%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

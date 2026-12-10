A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct_state/cc/b1/d100/n22033 | call | 10.55ms | 10.86ms | 0.969 | [0.962, 0.977] | SLOWER |

Sum of medians (call, common cases): A = 10.55ms, B = 10.86ms, saved = -311205.2ns (0.971x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.4%, 0.1%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

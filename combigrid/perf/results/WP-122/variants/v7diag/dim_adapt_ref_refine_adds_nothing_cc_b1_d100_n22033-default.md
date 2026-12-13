A/B `micro`: A=`WP-122-before` B=`WP-122-v7diag`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.65ms | 16.71ms | 0.457 | [0.456, 0.459] | SLOWER |

Sum of medians (call, common cases): A = 7.65ms, B = 16.71ms, saved = -9061280.8ns (0.458x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.3%, 0.1%, 0.4%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

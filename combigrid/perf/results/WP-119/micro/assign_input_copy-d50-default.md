A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 152.82us | 154.33us | 0.988 | [0.966, 1.009] | ~ (noise) |

Sum of medians (call, common cases): A = 152.82us, B = 154.33us, saved = -1502.4ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.0%, 1.3%, 1.3%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

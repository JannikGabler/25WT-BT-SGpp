A/B `micro`: A=`WP-119-before` B=`WP-119-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 8.22us | 7.83us | 1.037 | [1.015, 1.059] | faster |

Sum of medians (call, common cases): A = 8.22us, B = 7.83us, saved = 390.1ns (1.050x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.9%, 0.0%, 1.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 772.86us | 749.68us | 1.036 | [1.016, 1.056] | faster |

Sum of medians (call, common cases): A = 772.86us, B = 749.68us, saved = 23.18us (1.031x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.1%, 0.2%, 0.3%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

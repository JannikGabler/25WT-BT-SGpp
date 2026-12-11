A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/reconstruct/cc/b1/d10/n4892 | call | 801.46us | 783.26us | 1.027 | [1.016, 1.039] | faster |

Sum of medians (call, common cases): A = 801.46us, B = 783.26us, saved = 18.20us (1.023x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.1%, 0.1%, 0.2%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

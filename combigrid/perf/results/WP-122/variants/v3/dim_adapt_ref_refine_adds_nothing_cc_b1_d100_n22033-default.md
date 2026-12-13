A/B `micro`: A=`WP-122-before` B=`WP-122-v3`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.64ms | 5.08ms | 1.501 | [1.495, 1.508] | faster |

Sum of medians (call, common cases): A = 7.64ms, B = 5.08ms, saved = 2.56ms (1.504x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.4%, 0.5%, 0.4%, 0.2%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

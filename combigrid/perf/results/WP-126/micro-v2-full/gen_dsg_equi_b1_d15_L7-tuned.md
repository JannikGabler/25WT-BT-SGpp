A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d15/L7 | call | 11.27ms | 9.98ms | 1.129 | [1.109, 1.150] | faster |

Sum of medians (call, common cases): A = 11.27ms, B = 9.98ms, saved = 1.29ms (1.130x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.3%, 0.4%, 0.4%, 0.8%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

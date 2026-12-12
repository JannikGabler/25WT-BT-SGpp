A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b0/d3/L16 | call | 148.05us | 146.94us | 1.009 | [1.000, 1.018] | faster |

Sum of medians (call, common cases): A = 148.05us, B = 146.94us, saved = 1.11us (1.008x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.0%, 0.3%, 0.1%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

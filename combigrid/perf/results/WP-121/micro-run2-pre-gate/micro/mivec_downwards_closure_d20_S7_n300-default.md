A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d20/S7/n300 | call | 110.83us | 110.77us | 1.001 | [0.986, 1.016] | ~ (noise) |

Sum of medians (call, common cases): A = 110.83us, B = 110.77us, saved = 57.7ns (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.0%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

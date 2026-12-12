A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | call | 68.34ms | 68.24ms | 1.001 | [0.997, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 68.34ms, B = 68.24ms, saved = 103.05us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.1%, 0.4%, 0.3%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 4s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

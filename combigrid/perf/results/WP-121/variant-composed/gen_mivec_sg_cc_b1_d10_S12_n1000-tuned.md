A/B `micro`: A=`WP-121-after` B=`WP-121-composed`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.33ms | 8.65ms | 1.081 | [1.070, 1.092] | faster |

Sum of medians (call, common cases): A = 9.33ms, B = 8.65ms, saved = 677.58us (1.078x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.3%, 0.1%, 0.5%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

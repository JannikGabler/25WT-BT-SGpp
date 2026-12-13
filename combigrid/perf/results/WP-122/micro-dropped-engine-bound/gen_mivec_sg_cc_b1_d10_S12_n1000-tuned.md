A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.22ms | 9.35ms | 0.986 | [0.978, 0.993] | SLOWER |

Sum of medians (call, common cases): A = 9.22ms, B = 9.35ms, saved = -126318.7ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.3%, 0.2%, 0.1%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

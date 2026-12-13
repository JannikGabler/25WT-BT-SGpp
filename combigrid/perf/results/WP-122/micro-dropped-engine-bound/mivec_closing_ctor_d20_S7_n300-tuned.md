A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d20/S7/n300 | call | 173.60us | 174.31us | 0.986 | [0.949, 1.024] | ~ (noise) |

Sum of medians (call, common cases): A = 173.60us, B = 174.31us, saved = -709.1ns (0.996x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.0%, 0.5%, 0.0%, 0.5%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

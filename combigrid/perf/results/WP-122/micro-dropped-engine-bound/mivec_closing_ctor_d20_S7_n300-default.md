A/B `micro`: A=`WP-122-before` B=`WP-122-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d20/S7/n300 | call | 213.49us | 216.55us | 0.988 | [0.974, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 213.49us, B = 216.55us, saved = -3058.1ns (0.986x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.3%, 0.0%, 0.3%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

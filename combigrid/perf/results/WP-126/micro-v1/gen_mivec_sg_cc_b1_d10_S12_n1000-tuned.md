A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.35ms | 9.44ms | 0.991 | [0.967, 1.016] | ~ (noise) |

Sum of medians (call, common cases): A = 9.35ms, B = 9.44ms, saved = -92248.1ns (0.990x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.0%, 0.9%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

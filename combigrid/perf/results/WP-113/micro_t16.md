A/B `micro`: A=`WP-113-before` B=`WP-113-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | call | 42.22ms | 42.41ms | 0.994 | [0.987, 1.002] | ~ (noise) |
| micro/gen/complete_mis_with_coeffs/d6/L12 | call | 2.47ms | 2.58ms | 1.105 | [0.904, 1.351] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 9.16ms | 9.17ms | 0.997 | [0.986, 1.009] | ~ (noise) |
| micro/gen/dsg/equi/b1/d20/L6 | call | 3.88ms | 3.89ms | 0.995 | [0.956, 1.036] | ~ (noise) |

Sum of medians (call, common cases): A = 57.74ms, B = 58.05ms, saved = -308139.3ns (0.995x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.2%
Round durations (s): 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 13s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

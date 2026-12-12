A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 4.22ms | 4.25ms | 0.997 | [0.987, 1.008] | ~ (noise) |

Sum of medians (call, common cases): A = 4.22ms, B = 4.25ms, saved = -24347.0ns (0.994x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.3%, 1.2%, 0.6%, 0.8%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 4.64ms | 4.63ms | 1.005 | [0.993, 1.017] | ~ (noise) |

Sum of medians (call, common cases): A = 4.64ms, B = 4.63ms, saved = 10.58us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 4.0%, 3.8%, 0.1%, 6.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

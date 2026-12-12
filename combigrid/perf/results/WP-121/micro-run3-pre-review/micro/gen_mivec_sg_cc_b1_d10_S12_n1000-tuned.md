A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 11.51ms | 7.61ms | 1.514 | [1.505, 1.524] | faster |

Sum of medians (call, common cases): A = 11.51ms, B = 7.61ms, saved = 3.90ms (1.512x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.2%, 0.4%, 0.7%, 4.1%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

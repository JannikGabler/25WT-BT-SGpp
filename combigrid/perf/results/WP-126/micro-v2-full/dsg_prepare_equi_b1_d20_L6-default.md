A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 122.14ms | 125.44ms | 0.994 | [0.976, 1.013] | ~ (noise) |

Sum of medians (call, common cases): A = 122.14ms, B = 125.44ms, saved = -3300472.0ns (0.974x)
Foreign CPU load per round (other processes, share of all CPUs): 6.9%, 6.5%, 6.5%, 6.4%, 6.7%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 5s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

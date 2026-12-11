A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.80ms | 2.87ms | 0.989 | [0.949, 1.032] | ~ (noise) |

Sum of medians (call, common cases): A = 2.80ms, B = 2.87ms, saved = -70203.1ns (0.976x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 4.3%, 3.0%, 7.1%, 6.5%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
**WARN: other processes used > 2% of the CPUs in some rounds; the comparison may be distorted - find the cause and repeat.**
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

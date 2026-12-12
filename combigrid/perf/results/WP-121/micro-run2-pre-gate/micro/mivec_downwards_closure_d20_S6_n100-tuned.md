A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d20/S6/n100 | call | 11.11us | 11.28us | 0.988 | [0.975, 1.001] | ~ (noise) |

Sum of medians (call, common cases): A = 11.11us, B = 11.28us, saved = -167.6ns (0.985x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.3%, 0.2%, 0.7%, 0.2%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

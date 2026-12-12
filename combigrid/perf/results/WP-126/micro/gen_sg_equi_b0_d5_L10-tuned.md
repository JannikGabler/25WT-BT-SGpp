A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d5/L10 | call | 189.67us | 189.14us | 1.000 | [0.994, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 189.67us, B = 189.14us, saved = 529.6ns (1.003x)
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.5%, 0.3%, 1.1%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

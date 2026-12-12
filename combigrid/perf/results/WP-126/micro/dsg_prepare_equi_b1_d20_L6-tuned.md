A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/prepare/equi/b1/d20/L6 | call | 49.05ms | 48.96ms | 1.002 | [0.993, 1.011] | ~ (noise) |

Sum of medians (call, common cases): A = 49.05ms, B = 48.96ms, saved = 81.14us (1.002x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.2%, 0.3%, 0.5%
Round durations (s): 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 5s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}

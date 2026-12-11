A/B `micro`: A=`WP-125-before` B=`WP-125-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 4.64ms | 4.61ms | 1.003 | [0.993, 1.012] | ~ (noise) |

Sum of medians (call, common cases): A = 4.64ms, B = 4.61ms, saved = 28.40us (1.006x)
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 0.3%, 0.0%, 0.4%, 0.1%
Round durations (s): 0, 1, 0, 1, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
